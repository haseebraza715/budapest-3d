"""Generate the two square meshes from the same OSM extract as StreetPlan.
Run in this directory with python make.py.
Inputs: data/geodata.p, square.in. Output data/Squares.h.
"""
import pickle,math,random
from pathlib import Path
import shapely as sh
from shapely.ops import triangulate
ps,ls,pts=pickle.load(open('data/geodata.p','rb'))
rng=random.Random(710)
park=next(p for i,p,t in ps if i==25054042)
extent=sh.union_all([sh.box(980,1258,1078,1340),sh.box(653,1549,767,1706)])
roads=[]
foot=[]
for i,p,t in ls:
 if not p.intersects(extent) or t.get('layer','').startswith('-') or t.get('tunnel')=='yes':continue
 kind=t.get('highway')
 if kind in ('steps','footway','pedestrian','path') and t.get('footway')!='crossing' and t.get('bridge')!='yes':
  foot.append((i,p))
 if t.get('railway')=='tram':roads.append(p.buffer(2.1))
 elif kind in ('tertiary','secondary','primary','residential','living_street','unclassified','service','secondary_link','primary_link'):
  n=int(t.get('lanes','1' if t.get('oneway')=='yes' or kind=='service' else '2'))
  roads.append(p.buffer(max(n*1.62+.85,2.65)))
blocked=sh.union_all(roads)
garden=park.difference(blocked)
walks=sh.union_all([p.buffer(1.02 if i>1500000000 else 1.54,quad_segs=3) for i,p in foot])
# Do not overlay lower-quay steps or ramp alignments at the upper datum.
paths=walks.intersection(extent).difference(blocked).difference(sh.box(726,1530,780,1613)).difference(sh.box(750,1613,780,1668)).simplify(.11)
plaza=sh.Polygon([(1029,1273),(1050,1257),(1077,1283),(1040,1311),(1025,1321),(1020,1314),(1043,1292)]).difference(blocked).difference(garden)
plots=[]
for i,p,t in ps:
 if i==25054042:plots.append((i,garden.buffer(-.79).difference(walks.buffer(.16)),0))
 if i in {543902034,543902040,543902045,633931068,1166245590} or 1166245581<=i<=1166245588:
  plots.append((i,p.difference(blocked),1 if i<1166245581 or i==1166245590 else 2 if i<1166245585 else 0))
def polygons(p):
 for g in sh.get_parts(p):
  if g.geom_type=='Polygon' and g.area>.05:yield g
def pair(p):return '{%.2ff,%.2ff}'%tuple(p)
surfaces=[];borders=[];plants=[];trees=[];lamps=[];benches=[]
def surface(p,kind,depth=0):
 for g in polygons(p):
  for tri in triangulate(g):
   if g.covers(tri):surfaces.append('{%s,%d}'%(','.join(pair(v) for v in list(tri.exterior.coords)[:3]),kind))
   elif depth<4:surface(g.intersection(tri),kind,depth+1)
surface(garden,0);surface(plaza,0);surface(paths,1)
for i,p,k in plots:
 for g in polygons(p.simplify(.14)):
  if g.area<1:continue
  surface(g,2+k)
  for ring in [g.exterior,*g.interiors]:
   for a,b in zip(ring.coords,list(ring.coords)[1:]):
    if math.dist(a,b)>.07:borders.append('{'+pair(a)+','+pair(b)+'}')
  if k:
   for _ in range(int(g.area*1.5)):
    x0,z0,x1,z1=g.bounds
    for attempt in range(100):
     a=rng.uniform(x0,x1);b=rng.uniform(z0,z1)
     if g.contains(sh.Point(a,b)):
      plants.append('{'+pair([a,b])+','+str(k)+'}');break
  if i==25054042:
   for _ in range(240):
    x0,z0,x1,z1=g.bounds
    pt=sh.Point(rng.uniform(x0,x1),rng.uniform(z0,z1))
    if g.contains(pt) and g.boundary.distance(pt)>1.03 and pt.distance(sh.Point(1023.2,1290.5))>4 and all(q.distance(pt)>6.75 for q in trees):trees.append(pt)
for i,x,z,t in pts:
 p=sh.Point(x,z)
 if not extent.contains(p) or blocked.distance(p)<.6:continue
 if t.get('highway')=='street_lamp':lamps.append(pair([x,z]))
 if t.get('natural')=='tree' and x>661 and all(q.distance(p)>5 for q in trees):trees.append(p)
for x,z in [(1050,1279),(1058,1283),(1065,1277),(1038,1306),(704,1639),(699,1633),(682,1610),(687,1616),(694,1622),(699,1628),(704,1635),(710,1644),(704,1554),(719,1565),(733,1599),(737,1605),(740,1613),(747,1621),(751,1630),(754,1636),(1044,1281),(1049,1288),(1054,1294)]:
 p=sh.Point(x,z)
 if blocked.distance(p)>1.46 and walks.distance(p)>.5 and all(q.distance(p)>5 for q in trees):trees.append(p)
for i,l in foot:
 if i not in (365878946,1580755443,1580755445,1580755450,913820606,28273695,340756527,1580755446):continue
 for j in range(3,int(l.length)-1,7):
  a=l.interpolate(j);b=l.interpolate(j+1)
  dx=b.x-a.x;dz=b.y-a.y
  for side in (-1,1):
   d=1.57 if i>1500000000 else 2.12
   p=sh.Point(a.x-dz*d*side,a.y+dx*d*side)
   if not extent.contains(p) or blocked.distance(p)<1.65 or walks.distance(p)<.23 or min(q.distance(p) for q in trees)<1.65:continue
   if p.x>950 and (not garden.contains(p) or p.distance(sh.Point(1023.2,1290.5))<3.8):continue
   if p.x<950 and (p.x<666 or p.y>1660):continue
   benches.append('{'+pair([p.x,p.y])+','+pair([dx*side,dz*side])+'}');break
for pt in [(1023.2,1290.5),(730.6,1681.9),(1047.1,1299.7),(1031.7,1337.3),(1032.5,1323.1),(1012,1318),(739,1619),(713,1616),(699,1598),(710,1629),(681,1598)]:print(pt,round(blocked.distance(sh.Point(*pt)),2))
print('tree sites',[(round(t.x),round(t.y)) for t in trees])
s=Path('square.in').read_text()
for key,data in [('TRI',surfaces),('EDGE',borders),('TREE',[pair(t.coords[0]) for t in trees]),('PLANT',plants),('LAMP',lamps),('BENCH',benches)]:
 print(key,len(data));s=s.replace('@'+key,' ,\n        '.join(data))
Path('data/Squares.h').write_text(s)
