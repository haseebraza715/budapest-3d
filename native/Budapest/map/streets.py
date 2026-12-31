"""Build the per-segment road attributes, rail grooves and crossings used by Duna.
Usage: python streets.py data data/Budapest.bin data/StreetPlan.bin
Requires the same OpenStreetMap extract and geometry as prepare.py. All lengths are metres.
"""
from pathlib import Path
import sys, struct, pickle, math, re, csv, collections, zipfile
import shapely as sh, numpy as np
from xml.sax.saxutils import escape
source,city,dest=map(Path,sys.argv[1:4])
ps,ways,points=pickle.load(open(source/'geodata.p','rb'))
d=city.read_bytes()
assert d[:8]==b'DUNAOSM2'
start=8+833*833*2
banks=np.frombuffer(d,dtype='<f4',offset=start,count=4004).reshape(1001,4)
ptr=start+16016
def get():
    global ptr
    i,=struct.unpack_from('<I',d,ptr);ptr+=4
    return i
runs=get();ptr+=3*runs
for _ in range(get()):
    r,n,f=struct.unpack_from('<III',d,ptr+24)
    ptr+=36+2*r+8*n+2*f
trees=get();ptr+=12*trees
n=get();segment=np.frombuffer(d,dtype='<f4',offset=ptr).reshape(n,5)
def key(a,b):return struct.pack('<4f',*a,*b)
byPair={key(q[:2],q[2:4]):i for i,q in enumerate(segment)}
def bank(col,z):
    x=min(999.999,max(0,500+z/10));i=int(x)
    return float(banks[i,col])*(1-(x-i))+float(banks[i+1,col])*(x-i)
def setback(x,z):return max(bank(0,z)-x,x-bank(1,z))
def number(s):
    a=re.match(r'^(\d+(?:\.\d+)?)(?:\s*m)?$',str(s).replace(',','.'))
    return float(a[1]) if a else 0.
def lines(l):
    xy=list(l.coords);return zip(xy,xy[1:])
def visible(t):return t.get('tunnel') not in ('yes','building_passage') and t.get('bridge')!='yes' and not t.get('layer','').startswith('-')
transport={'motorway','primary','secondary','tertiary','trunk'}
roads=transport|{k+'_link' for k in transport}|{'service','residential','living_street','unclassified'}
quays=['Slachta Margit','Angelo Rotta','Sztehlo Gábor','Friedrich Born','Raoul Wallenberg','Valdemar és Nina Langlet','Henryk Sławik','Carl Lutz','Id. Antall József','Jane Haining','Salkaházi Sára']
sources={k+' rakpart':int(i>=7) for i,k in enumerate(quays)}
raw=np.full((2,1001),np.nan)
tags={}; phases={};descriptions=collections.Counter();rail=[];extra=[]
def params(t):
    kind=t['highway']; oneway=t.get('oneway') in ('yes','1','true','-1') or t.get('junction')=='roundabout'
    lanes=min(6,int(number(t.get('lanes'))))
    small=kind in ('living_street','service'); major=kind in transport
    count=lanes or (1 if small or oneway else 2)
    w=number(t.get('width:carriageway',t.get('width')))
    cycle=['lane' in t.get('cycleway:'+side,t.get('cycleway','') if not oneway or side=='right' else '') for side in ('left','right')]
    default=(3.12 if major else 2.92)*count+.38+sum(cycle)*1.35
    if small and count==1:default=3.85
    w=w if (max(2.,count*2.25)<=w<=22) else default
    painted=count if (major or lanes>=2 or (kind=='unclassified' and w>6)) else 1
    return w,painted+8*oneway+16*int(cycle[0])+32*int(cycle[1])+64*int(t.get('surface') in ('sett','cobblestone','paving_stones','unhewn_cobblestone'))+128*int(t.get('oneway')=='-1')
for oid,l,t in ways:
    if not visible(t):continue
    if t.get('railway')=='tram':
        for a,b in lines(l):
            x,z=(a[0]+b[0])/2,(a[1]+b[1])/2
            if not (-2950<z<3450 and -1200<x<2660) or math.dist(a,b)<.13:continue
            if setback(x,z)<20:continue
            # The riverside tram 2 track pair has its own 3D spline and overhead in the engine.
            if x>bank(1,z) and setback(x,z)<82 and -1660<z<1630:continue
            if x>bank(1,z) and 93<x<367 and -1115<z<-604:continue
            rail.append((*a,*b))
    if t.get('highway') not in roads:continue
    desc=t.get('name');col=sources.get(desc)
    phase=0.
    for a,b in lines(l):
        p=key(a,b);length=math.dist(a,b);x,z=(a[0]+b[0])/2,(a[1]+b[1])/2
        if col!=None and t.get('highway')=='secondary' and abs(b[1]-a[1])>.05:
            for j in range(max(-500,math.ceil(min(a[1],b[1])/10)),min(500,math.floor(max(a[1],b[1])/10))+1):
                v=j*10;wx=a[0]+(b[0]-a[0])*((v-a[1])/(b[1]-a[1]))
                dx=(wx-bank(col,v))*(2*col-1)/math.hypot(1,(bank(col,v+18)-bank(col,v-18))/36)
                if 2<dx<32 and (np.isnan(raw[col,j+500]) or dx<raw[col,j+500]):raw[col,j+500]=dx
        if p in byPair:
            tags[p]=t;phases[p]=phase
        elif length>.25 and abs(z-260)<3600 and -2280<x<3720 and col==None:
            # A bridgehead often cuts across the landmark exclusion zone in the
            # original map. Keep upper streets separate from the lower rakpart.
            kind=t['highway']
            major=kind in transport or kind.endswith('_link')
            dist=setback(x,z)
            bridgehead=any((x-X)**2+(z-Z)**2 < 170**2 for X,Z in (
                (-290,-1737),(254,-1620),(-179,56),(203,-54),(271,975),
                (659,777),(702,1594),(1017,1354),(1334,2359),(1657,2129)))
            nearby=bridgehead and kind in ('unclassified','residential','living_street')
            if (major or nearby) and dist>24 and min(setback(*a),setback(*b))>19:
                extra.append((*a,*b,0));tags[p]=t;phases[p]=phase
        phase+=length
assert all(k in tags for k in byPair)
allSeg=np.vstack((segment,np.array(extra,dtype='<f4').reshape(-1,5)))
# Match adjoining bends and leave open junction mouths. Coordinate identity here
# is in the renderer's float grid, rather than a second nearest-neighbour match.
ends=collections.defaultdict(list);records=[];geometry=[]
for i,(x,z,X,Z,_) in enumerate(allSeg):
    a=(float(x),float(z));b=(float(X),float(Z));k=key(a,b);t=tags[k];width,flags=params(t)
    length=math.dist(a,b);dx=(b[0]-a[0])/length;dz=(b[1]-a[1])/length
    ends[a].append((i,dx,dz,width));ends[b].append((i,-dx,-dz,width))
    records.append([width,phases[k]%7.5,0,0,0,0,flags])
    geometry.append(sh.LineString((a,b)))
    for prop in ('lanes','width','oneway','surface','cycleway','turn:lanes'):
        descriptions[prop]+=int(prop in t)
for a,joins in ends.items():
    for i,x,z,w in joins:
        end=int(a!=tuple(allSeg[i,:2]))
        if len(joins)>2:
            records[i][2+end]=min(10,max(q[3] for q in joins if q[0]!=i)*.53+.6)
        elif len(joins)==2:
            _,dx,dz,other=joins[int(joins[0][0]==i)]
            if x*dx+z*dz<-.32:
                records[i][4+end]=(x*dz-z*dx)/(1.-(x*dx+z*dz))
            else:records[i][2+end]=other*.4
# Extend junction clearances through very short split segments. Otherwise
# the next kerb or centre dash can cross the mouth of a side street.
for a,joins in ends.items():
    if len(joins)<3:continue
    for i,dx,dz,w in joins:
        node=a
        for _ in range(12):
            line=geometry[i]
            end=int(node!=line.coords[0])
            gap=records[i][2+end]-line.length
            if gap<=0:break
            node=line.coords[1-end]
            if len(ends[node])!=2:break
            i=next(j for j,*_ in ends[node] if j!=i)
            slot=2+int(node!=geometry[i].coords[0])
            if records[i][slot]>=gap:break
            records[i][slot]=gap
index=sh.STRtree(geometry);crossings=[];seen=set()
for oid,line,t in ways:
    if t.get('footway')!='crossing' or not visible(t) or t.get('crossing:markings')=='no' or t.get('crossing') in ('unmarked','informal'):continue
    for i in index.query(line,predicate='intersects'):
        road=geometry[i];point=line.intersection(road)
        if point.geom_type!='Point':continue
        a,b=road.coords;length=road.length;dx,dz=(b[0]-a[0])/length,(b[1]-a[1])/length
        loc=(round(point.x/1.8),round(point.y/1.8))
        if loc in seen:continue
        along=line.project(point);p=line.interpolate(max(0,along-1));q=line.interpolate(min(along+1,line.length))
        if p.distance(q)<.05 or abs((q.x-p.x)*dz-(q.y-p.y)*dx)/p.distance(q)<.48:continue
        seen.add(loc)
        flags=records[i][-1]
        crossings.append((point.x,point.y,dx,dz,records[i][0],float(t.get('crossing')=='traffic_signals'),float(bool(flags&8)),float(bool(flags&128))))
# Fit the measured axes to the usable part of the existing embankment.
# Reserve 7.7 metres for benches and pedestrians, plus room for the far wall.
smooth=np.full(raw.shape,11.5)
for i,row in enumerate(raw):
    loc=np.where(np.isfinite(row))[0]
    curve=np.interp(np.arange(1001),loc,row[loc])
    curve=np.convolve(np.pad(curve,2,'edge'),[1/9,2/9,3/9,2/9,1/9],'valid')
    limit=np.full(1001,17.4)
    if i==1:
        # Leave clearance below the tram viaduct, with a short transition on each side.
        limit=np.interp(np.arange(1001),[300,340,645,685],[17.4,12.38,12.38,17.4])
    smooth[i]=np.minimum(np.maximum(curve,11.18),limit)
    smooth[i]=np.convolve(np.pad(smooth[i],1,'edge'),[.25,.5,.25],'valid')
errors=np.abs(raw-smooth);prev=np.abs(raw-11.5)
print('Street table:',n,'matches +',len(extra),'extra main street links,',len(crossings),'crossings,',len(rail),'tram segments.',flush=True)
print('Tags',dict(descriptions),'junctions',sum(len(q)>2 for q in ends.values()))
print('Quays',np.isfinite(raw).sum(),'sampled axes. Median |lateral offset| (m)',round(float(np.nanmedian(prev)),2),'->',round(float(np.nanmedian(errors)),2),'p90',round(float(np.nanpercentile(errors,90)),2))
with dest.open('wb') as f:
    f.write(b'DUNAROA1');f.write(struct.pack('<4I',n,len(extra),len(crossings),len(rail)))
    f.write(smooth.astype('<f4').tobytes())
    for rec in records:f.write(struct.pack('<6fI',*rec))
    for seq in (extra,crossings,rail):f.write(np.array(seq,dtype='<f4').tobytes())
