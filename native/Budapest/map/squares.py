"""Rebuild public garden triangles from the same OSM source as prepare.py."""
from pathlib import Path
import sys,pickle,random
import shapely as s, numpy as np, mapbox_earcut as ear
ps,ls,pts=pickle.load(open(Path(sys.argv[1])/'geodata.p','rb'))
# Paving and landscape, independent from landmark meshes.
ids={266806383:4,266806385:3,266809377:2,266809378:3,503389078:2,3599140:1,3599139:1,
     418982877:5,14455126:5,23226758:5,24000863:5,553114813:5}
areas={i:p for i,p,t in ps if i in ids}
assert len(ids)==len(areas)
tiles=[];faces=[];groves=[];border=[];plant=[];pool=[]
rng=random.Random(413264)
def emit(poly,style):
    for p in s.get_parts(poly.simplify(.13)):
        if p.area<.28:continue
        runs=[list(r.coords)[:-1] for r in (p.exterior,*p.interiors)]
        xy=np.array([v for r in runs for v in r])
        ind=ear.triangulate_float64(xy,np.cumsum([len(r) for r in runs],dtype=np.uint32))
        for a,b,c in ind.reshape(-1,3):
            faces.append((*xy[a],*xy[b],*xy[c],style))
        if style in [1,2,3,4]:
            for (x,z),(u,w) in zip(runs[0],runs[0][1:]+runs[0][:1]):
                border.append((x,z,u,w,style))
extent=s.union_all(list(areas.values())).buffer(6)
s.prepare(extent)
walks=[];traffic=[]
for i,p,t in ls:
    if not t.get('highway') or not extent.intersects(p) or t.get('layer','').startswith('-') or t.get('tunnel')=='yes':continue
    if t.get('highway') in ('footway','path','cycleway','pedestrian','steps'):walks.append(p.buffer(1.22,quad_segs=3))
    elif t.get('highway') in ('tertiary','secondary','residential','primary','tertiary_link','service'):traffic.append(p.buffer(3.4,quad_segs=3))
roads=s.union_all(traffic)
paths=s.union_all(walks).difference(roads)
for i,k in ids.items():
    shape=areas[i]
    if k==5:
        shape=shape.difference(roads)
        emit(shape.intersection(paths),6)
        shape=shape.difference(paths)
    emit(shape,k)
    if k in (1,3,5):
        inset=shape.buffer(-1.92)
        if inset.is_empty:continue
        x,z,u,w=inset.bounds
        for _ in range(420):
            a,b=rng.uniform(x,u),rng.uniform(z,w)
            if not inset.contains(s.Point(a,b)):continue
            if len(groves)<125 and all((t[0]-a)**2+(t[1]-b)**2>(10.9 if k==1 else 12.4 if k==3 else 8.8)**2 for t in groves):
                groves.append((a,b,rng.uniform(6.9,10.7) if k!=5 else rng.uniform(9.8,17.0)))
        for _ in range(int(shape.area/45)):
            a,b=rng.uniform(x,u),rng.uniform(z,w)
            if inset.contains(s.Point(a,b)):plant.append((a,b,rng.uniform(.62,1.36),int(k==3)))
def write(name,stream):
    return ['static constexpr '+name+'[]={']+['    {'+','.join(f'{q:.3f}f' if type(q)!=int else str(q) for q in t)+'},' for t in stream]+['};']
dest=Path(sys.argv[1])/'PublicGardens.h'
lines=['// © OpenStreetMap contributors, ODbL. Regenerate with map/squares.py. Tree locations are illustrative.']
for n,stream in [('Ground beds',faces),('Kerb edges',border),('Tree trees',groves),('Plant shrubs',plant)]:lines+=write(n,stream)
dest.write_text('\n'.join(lines)+'\n')
print(len(ids),'landscape polygons,',len(faces),'triangles,',len(groves),'trees,',len(plant),'shrubs')
