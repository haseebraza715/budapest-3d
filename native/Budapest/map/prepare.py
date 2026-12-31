"""Pack OSM loops, roof indices, land use, roads, bank profiles and Terrarium heights.
Run after extract.py, with its data directory followed by an output filename.
The viewer has no Python or network dependency.
"""
from pathlib import Path
import math,sys,pickle,struct,collections,re
import numpy as np
import shapely as sh
import mapbox_earcut as ear
from PIL import Image,ImageDraw
root=Path(sys.argv[1])
ps,ls,ns=pickle.load(open(root/'geodata.p','rb'))
out=open(sys.argv[2],'wb')
def put(fmt,*args):out.write(struct.pack('<'+fmt,*args))
print('Building local map', flush=True)
out.write(b'DUNAOSM2')
river=sh.union_all([p for i,p,t in ps if i in (70396,30036)])
# Adjacent ridge samples span the city and continue into the Buda Hills.
ts=np.concatenate([np.concatenate([np.asarray(Image.open(root/f't-{i}-{j}.png'),dtype=np.float32)[:,:,:3] for i in range(2263,2267)],axis=1) for j in range(1430,1435)],axis=0)
dem=ts[:,:,0]*256+ts[:,:,1]+ts[:,:,2]/256-32768
def height(x,z):
    a=(((x/75350+19.0435)/360+.5)*4096-2263)*256-.5
    b=((1-np.arcsinh(np.tan(np.radians(47.49898-z/111180)))/np.pi)*2048-1430)*256-.5
    ix,iz=np.floor(a).astype(int),np.floor(b).astype(int)
    fx,fz=a-ix,b-iz
    return sum(dem[np.clip(iz+j,0,1279),np.clip(ix+i,0,1023)]*(fx if i else 1-fx)*(fz if j else 1-fz) for j in (0,1) for i in (0,1))
sh.prepare(river)
g=np.arange(-10400,10401,25)
elev=height(g[None,:],g[:,None])
out.write(np.round(elev*8).astype('<i2').tobytes())
# Sample both shorelines every 10 m. Distinguish the two branches around Margaret Island.
banks=[]
for z in range(-5000,5010,10):
    xsec=river.intersection(sh.LineString([(-1450,z),(3000,z)]))
    spans=sorted((a.bounds[0],a.bounds[2]) for a in sh.get_parts(xsec) if a.length>32)
    if not spans:spans=[banks[-1][:2]]
    if z>=3500:spans=spans[-1:]
    left,right=spans[0][0],spans[-1][1]
    if z< -1775 and len(spans)>1:wl,wr=spans[0][1],spans[-1][0]
    else:wl=wr=0
    banks.append([left,right,wl,wr])
banks=np.array(banks)
# Suppress small pier indentations, retaining the natural bend.
for k in (0,1):
    banks[:,k]=np.convolve(np.pad(banks[:,k],(3,3),'edge'),[1/16,2/16,3/16,4/16,3/16,2/16,1/16],'valid')
out.write(banks.astype('<f4').tobytes())
# Road and park classifications are a metre per texel, used directly on the relief mesh.
im=Image.new("L",(8192,8192),1);draw=ImageDraw.Draw(im)
def coords(ring):return [(round(x+3072),round(z+3584)) for x,z in ring.coords]
ng=0
for i,p,t in ps:
    if t.get('building'):continue
    if t.get('leisure') in ('park','garden','playground','pitch','golf_course','nature_reserve') or t.get('landuse') in ('grass','meadow','forest','recreation_ground','village_green','cemetery') or t.get('natural') in ('grassland','scrub','wood','heath'):
        draw.polygon(coords(p.exterior),2);ng+=1
        for hole in p.interiors:draw.polygon(coords(hole),1)
    elif t.get('natural')=='water' and p.area<150000:draw.polygon(coords(p.exterior),7)
widths={'primary':10,'primary_link':6,'secondary':9,'secondary_link':6,'tertiary':8,'tertiary_link':6,'residential':6,'living_street':5,'service':4,'unclassified':6,'motorway':12,'motorway_link':7,'trunk':11,'trunk_link':6,'pedestrian':6,'path':2,'footway':2,'cycleway':2,'steps':2,'track':3}
roads=[];rails=[]
for i,p,t in ls:
    if t.get('tunnel') in ('yes','building_passage') or t.get('bridge')=='yes' or t.get('layer','').startswith('-'):continue
    kind=t.get('highway')
    if kind in widths:
        w=widths[kind]
        if t.get('lanes','').isdigit():w=max(w,min(19,int(t['lanes'])*3))
        roads.append((coords(p),w,3 if kind in ('steps','footway','pedestrian','path','cycleway') else (5 if w>=8 else 4)))
    if t.get('railway') in ('rail','tram','light_rail'):rails.append(coords(p))
for c,w,k in roads:
    if k!=3:draw.line(c,3,width=w+4,joint='curve')
for c,w,k in sorted(roads,key=lambda r:r[1]):draw.line(c,k,width=w,joint='curve')
for c in rails:draw.line(c,6,width=2)
d=np.asarray(im).reshape(-1)
cuts=np.r_[0,1+np.flatnonzero(d[1:]!=d[:-1]),len(d)]
idx=np.unique(np.r_[cuts,np.arange(0,len(d),60000)])
runs=np.empty(len(idx)-1,dtype=[('size','<u2'),('v','u1')]);runs['size']=np.diff(idx);runs['v']=d[idx[:-1]]
put('I',len(runs));out.write(runs.tobytes())
print('Map',len(roads),'road ways,',len(rails),'rail ways,',ng,'green areas,',len(runs),'raster runs',flush=True)
# Reserve plots for the hand-modelled buildings and their terraces.
exclude={24323859,25043411,37135081,3199085,243289124,313947864,6907943,17948384,6486918,24727135,46769968}
# x, z, width, depth, orientation. Model positions use the same east/south grid as OSM.
def reserved(x,z):
    for a,b,w,h,y in ((175,-900.5,145,302,-.1114),(-308.9,330.1,213,333,.719),(-653,-373,157,200,.44),(790,-203,120,93,0),(1493,228,75,83,0),(918,1937,114,218,.66),(1385,2728,142,180,.19),(1431,2964,142,180,.19),(1113,1427,105,173,.69),(1160,1377,113,155,.69),(643,1685,132,155,.117),(-323,134,131,68,.288),(-69.59,452.94,59,263,.356)):
        x0,z0=x-a,z-b
        if abs(x0)>250 or abs(z0)>250:continue
        u,v=math.cos(y),math.sin(y)
        if abs(x0*u-z0*v)<w/2 and abs(x0*v+z0*u)<h/2:return True
    return False
def num(s):
    m=re.match(r'^(\d+(?:\.\d+)?)',str(s).strip().replace(',','.'))
    return float(m[1]) if m else 0
def shore(z):
    return banks[int(np.clip(round(z/10)+500,0,1000))]
def dist(x,z):
    l,r,_,_=shore(z);return min(abs(x-l),abs(x-r))
# Checked against the 2026-12-05 extract, custom architectural meshes and
# buffered road / tram centrelines. Keep this set separate from reserved():
# that predicate also keys the ordered StreetPlan and tree streams.
infill={
    24350553, 24726642, 95845586, 106079271, 106080696, 119568809, 119568822, 128498148, 128498149,
    128498150, 128498174, 129130081, 129243104, 130001091, 130001541, 130101948, 130101964,
    130101979, 130102005, 131269316, 131920560, 133322817, 160100033, 164478296, 165376504,
    167580845, 184420133, 184421724, 184421733, 184421736, 184421742, 184421743, 187638176,
    215134648, 217684580, 223530625, 223530626, 226145980, 235898233, 235898496, 237095611,
    238641857, 248923668, 249321288, 249321304, 249321316, 249321330, 249321331, 249380818,
    249380824, 249443576, 249443580, 249443585, 249490727, 249490728, 249490732, 249490785,
    249491293, 249491294, 249491297, 249491302, 249493193, 249493500, 249493535, 249493553,
    249496503, 249496511, 249496586, 249497547, 249497548, 249497552, 249497553, 249497554,
    250074527, 250074783, 250074784, 250074785, 250101798, 250107027, 250108769, 250158312,
    250158315, 250159324, 250159326, 250159327, 250159328, 250160057, 250162368, 250165676,
    250165682, 250165708, 250165709, 250165710, 250181374, 250185075, 250185078, 250185079,
    250185080, 250255442, 250255444, 250255446, 250255453, 250255455, 250255456, 250255457,
    250255458, 250255460, 250255461, 250255462, 250255464, 250255529, 250256587, 250256595,
    250264438, 250482340, 250484155, 250484160, 250484162, 250484737, 250484761, 250484762,
    250894072, 250911844, 250911853, 250911856, 250911929, 250911931, 250911936, 250911940,
    250914512, 251981700, 251981701, 251984321, 251986003, 3380179, 252001901, 252001907, 252003021,
    252006864, 252006865, 252006866, 252006867, 252006868, 252006869, 252006870, 252006872,
    252006882, 252006885, 252006887, 252010329, 252010333, 252010606, 252010611, 252012581,
    252012586, 252077001, 252077011, 252077012, 252077013, 252077015, 252077016, 252077018,
    252077021, 252077023, 252077024, 252077026, 252077029, 252077030, 252077037, 252077041,
    252077050, 252077053, 252077173, 252077554, 252077555, 252118401, 252118403, 252118410,
    252121849, 252140869, 252140870, 252140872, 252140873, 252140877, 252140881, 252140892,
    252396015, 252396466, 252400937, 252400943, 252400954, 253237316, 254091895, 254091902,
    254092015, 254092281, 254153395, 255421721, 256049099, 256049108, 256049111, 256049124,
    256049134, 256049137, 256636688, 258044007, 258999008, 258999354, 258999355, 259000772,
    259000775, 259001470, 259010916, 259010917, 259022654, 259022661, 259151980, 259151989,
    259151993, 259152002, 259153141, 259153146, 259154244, 259291487, 259291489, 259291492,
    259291494, 259308453, 259308457, 259308460, 259555820, 259555835, 260888796, 260888848,
    260888852, 260888854, 260888857, 261033778, 261033788, 261034996, 261035018, 261035921,
    261043791, 261043792, 261043794, 261301387, 261301420, 261301445, 261325187, 261325190,
    261352614, 261373290, 261414518, 261477253, 261478769, 261478770, 261480026, 261480027,
    261480039, 261801436, 261801613, 261801615, 261802238, 270997608, 270997616, 270997620,
    270997624, 292657413, 293178616, 294499585, 314968155, 370161720, 370161723, 370161725,
    370326166, 370331345, 371573410, 371901361, 371901363, 372008364, 372444702, 377673515,
    382641996, 386869501, 386870521, 386870695, 386870801, 402102647, 402105860, 405183040,
    405332946, 417023562, 420003920, 420003924, 420003925, 421475551, 422928459, 422928460,
    422928462, 422928470, 422928472, 423656183, 423656185, 423656192, 430616022, 432402347,
    432402355, 432402356, 432402363, 432402368, 432402369, 436250304, 436250308, 436250311,
    436250312, 436250313, 436250319, 436250326, 436278490, 436278494, 436278495, 436278496,
    436278514, 436278516, 436278522, 436278523, 442582119, 442582121, 442582123, 442582127,
    442582133, 442582136, 442582140, 448925175, 448925176, 448925177, 448925179, 448925180,
    450421699, 450421706, 450421713, 450421716, 450421721, 450421723, 450421726, 450421730,
    450421731, 450421735, 450421737, 450421740, 450421747, 450421751, 463947973, 463947978,
    465903130, 465903131, 465903132, 465903138, 465903139, 467256402, 468097117, 475263752,
    479848398, 479848399, 481083090, 481083092, 481203966, 481203967, 481203972, 488061979,
    488908469, 488908470, 491763227, 491763239, 491763240, 506036244, 508157554, 508157556,
    508157559, 508157560, 508157561, 508157562, 509578632, 529725649, 546932430, 546932431,
    548625394, 549634238, 549634239, 576328452, 608037822, 608037824, 615597419, 619858653,
    619858654, 630295170, 642954462, 655421124, 655761139, 689357313, 689357314, 689357315,
    689357316, 694504386, 694504389, 695871602, 698361909, 708495663, 711868085, 711868086,
    711868087, 718143980, 756480647, 757527163, 757928158, 762493551, 762859351, 784630569,
    784630570, 795121937, 807888227, 837048366, 904308516, 904841290, 955652580, 1115793352,
    1156554762, 1177872353, 1188462708, 1226037983, 1227902988, 1231636258, 1234865418, 1235026836,
    17359003, 1346241678, 1385319414, 1498964886, 1502423243, 1504829277
}
# Narrow, single-lane Öntőház utca touches four rear walls. Trim only their
# road-facing strip to clear the locally rendered 3.30 metre carriageway.
back_lane={250074523,250074524,250074525,250074528}
clearance=sh.union_all([p.buffer(1.86) for i,p,t in ls if i in (25440373,1339441176)])
bs=[]
for i,p,t in ps:
    b=t.get('building')
    if not b or b in ('no','ruins','roof','construction','carport','shed','garage','garages','ship','bridge','bridge_support','kiosk','hut','greenhouse','service') or t.get('location')=='underground' or i in exclude:continue
    x,z=p.centroid.coords[0];r=dist(x,z)
    if i not in infill and i not in back_lane:
        if abs(z-420)>3800 or x < -2900 or x>4150 or r>3010 or p.area<(62 if r<800 else 190 if r<1750 else 375) or reserved(x,z):continue
        if t.get('building:levels')=='0':continue
        if -20<x<410 and 1130<z<1550:continue
        if -192<x<126 and z< -1750 and not(p.area>380):continue
        if r<19 or sh.contains_xy(river,x,z):continue
        if (x-705)**2+(z+197)**2<49**2:continue
        if -225<x<44 and 175<z<615 and abs((x+281)*.805-(z-333)*.593-155)<109:continue
        if (x-1456)**2+(z-2494)**2<44**2:continue
        if (x+596)**2+(z+390)**2<60**2:continue
    if i in back_lane:
        p=p.difference(clearance)
        if not isinstance(p,sh.Polygon):raise ValueError(f'Unexpected road split {i}')
    core=r<1550 and abs(z-200)<2850
    # Retain facade jogs, party walls and internal courts. Near the river
    # 8 cm avoids preserving centimetre-scale surveying noise.
    tolerance=(.08 if r<800 else .16) if core else (.57 if r<570 else 1.36 if r<1200 else 2.4)
    p=p.simplify(tolerance,preserve_topology=True)
    if p.is_empty or not p.is_valid:continue
    min_court=9 if core else (50 if r<900 else 150)
    rings=[p.exterior]+[q for q in p.interiors if sh.Polygon(q).area>min_court]
    points=np.array([v for ring in rings for v in list(ring.coords)[:-1]],np.float32)
    ends=np.cumsum([len(ring.coords)-1 for ring in rings],dtype='uint32')
    faces=ear.triangulate_float32(points,ends)
    if len(points)>5000 or len(points)<3 or not len(faces):continue
    seed=((i*2654435761)&0xffffffff);levels=num(t.get('building:levels'))
    h=num(t.get('height'));measured=h>0 or levels>0
    kind=seed%3+1
    if b in ('school','university','college','kindergarten','public','hospital'):kind=9
    if b in ('industrial','warehouse','hangar','commercial'):kind=8
    if b in ('office','hotel') and (x>2100 or z>2120 or levels>7):kind=10
    if not h:
        if not levels:
            if x< -500 or (z>1900 and x<750):levels=2+seed%3
            elif z>2000 or x>2400 or z< -1830:levels=3+seed%4
            else:levels=4+seed%3
            if p.area<210:levels=max(1,levels-2)
            if b in ('house','detached','terrace','residential') and x< -800:levels=1+seed%2
            if b in ('industrial','warehouse'):levels=2
            if b in ('church','cathedral','synagogue'):levels=8
        # Ybl’s former pump house is a low gallery pavilion. Two levels approximate its mass.
        if i==250256587 and not measured:levels=2
        h=levels*(3.86 if kind<4 else 3.52)+1.9
        # A guessed home gets exactly the floors it shows: a 5 m street floor, then one
        # window row each. No guessed home stands taller than six floors.
        if not measured and kind<4 and i!=250256587 and b not in ('church','cathedral','synagogue','industrial','warehouse'):
            h=5+(min(6,levels)-1)*(4.04 if kind==1 else 3.72)
    flat=t.get('roof:shape')=='flat' or kind in (8,10) or (kind==9 and z>1800) or (seed%9==0)
    roof=0 if flat else min(6.8,max(2.5,num(t.get('roof:height')) or .175*min(32,math.sqrt(p.area))))
    if core:
        # OSM height includes the roof. Preserve a tagged roof shape even
        # when the seeded style would have made the building flat.
        if t.get('roof:shape')=='flat':roof=0
        elif num(t.get('roof:height')):roof=min(24,num(t['roof:height']))
        elif t.get('roof:shape') and not roof:
            roof=min(6.8,max(2.5,.175*min(32,math.sqrt(p.area))))
        if num(t.get('height')):
            roof=min(roof,max(0,h-3.5))
            h-=roof
    bs.append((int(z//220)*100+int(x//220),seed,kind,min(130,max(3.5,h)),roof,x,z,ends,points,faces,measured))
bs.sort(key=lambda b:b[0])
put('I',len(bs))
for _,seed,kind,h,roof,x,z,ends,points,faces,_ in bs:
    put('IIffffIII',seed,kind,h,roof,x,z,len(ends),len(points),len(faces))
    out.write(ends.astype('<u2').tobytes());out.write(points.astype('<f4').tobytes());out.write(faces.astype('<u2').tobytes())
trees=[]
for i,x,z,t in ns:
    if t.get('natural')!='tree' or abs(z-400)>3280 or x>3380 or x< -2100:continue
    r=dist(x,z)
    if r<23 or r>1700 or reserved(x,z):continue
    if i%(2 if r<550 else 7)!=0:continue
    if x<470 and x> -10 and 1070<z<1690:continue
    trees.append((x,z,max(4,min(23,num(t.get('height')) or 7+i%10))))
put('I',len(trees));out.write(np.array(trees,dtype='<f4').tobytes())
# Sub-metre edge detail for road ribbons in the foreground.
detail=[]
for i,p,t in ls:
    k=t.get('highway')
    if k not in widths or k in ('steps','track','cycleway','path','footway') or t.get('tunnel') in ('yes','building_passage') or t.get('bridge')=='yes' or t.get('layer','').startswith('-'):continue
    x,z=p.centroid.coords[0]
    if dist(x,z)>870 or abs(z-260)>3300:continue
    w=widths[k]
    if t.get('lanes','').isdigit():w=max(w,min(19,int(t['lanes'])*3))
    for a,b in zip(p.coords,list(p.coords)[1:]):
        x,z=.5*(a[0]+b[0]),.5*(a[1]+b[1])
        if dist(x,z)<31 or sh.contains_xy(river,x,z) or reserved(x,z):continue
        if math.dist(a,b)<.1 or k=='pedestrian':continue
        detail.append((*a,*b,w))
put('I',len(detail))
out.write(np.array(detail,dtype='<f4').tobytes())
print('Detailed road segments',len(detail))
out.close()
print('Buildings',len(bs),'including',sum(b[-1] for b in bs),'with height or levels,',sum(len(b[7]) for b in bs),'loops,',sum(len(b[8]) for b in bs),'points,',len(trees),'OSM trees')
