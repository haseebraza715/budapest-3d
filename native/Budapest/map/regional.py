"""Convert a Budapest OSM extract into the native viewer's metre-based overview.
The citywide street grid and the inner 3-D model share one local projection.
Usage: python regional.py data/Budapest.osm.pbf data/Region.bin
"""
import sys, math, struct, osmium as osm
from collections import Counter
from pathlib import Path
import shapely as sh
import numpy as np
src, dst=map(Path,sys.argv[1:3])
fac=osm.geom.WKBFactory()
layers=[[] for _ in range(12)]
bbox=(-13200,-15500,22500,20700)
minx,minz,maxx,maxz=bbox
def coords(xy):
    return (xy[:,:2]-[19.0435,47.49898])*[75350.,-111180.]
def keep(a,ix,step=0,ref=0):
    if len(a)<2: return
    if ix in (0,1,2,7,8,9):
        if len(a)<4:return
        # Rounding very small rings and close switchbacks can collapse an edge.
        # Use the same precision grid before simplifying shared district lines.
        p=sh.Polygon(a)
        if not p.is_valid:p=p.buffer(0)
        p=sh.set_precision(p,1)
        if step:p=sh.simplify(p,step,preserve_topology=True)
        for shape in sh.get_parts(p):
            if shape.geom_type!='Polygon' or shape.area<.8:continue
            xy=np.asarray(shape.exterior.coords,dtype='<i2')
            if len(xy)>=4:layers[ix].append((ref,xy))
        return
    if step and len(a)>3:
        a=sh.get_coordinates(sh.simplify(sh.LineString(a),step,preserve_topology=False))
    a=np.rint(np.clip(a,-32767,32767)).astype('<i2')
    if len(a)<2 or len(a)>180000:return
    layers[ix].append((ref,a))
proc=osm.FileProcessor(str(src)).with_areas().with_filter(osm.filter.KeyFilter('boundary','highway','railway','natural','water','landuse','leisure','building','waterway'))
names={'motorway','trunk','primary','primary_link','motorway_link','trunk_link'}
normal={'secondary','tertiary','secondary_link','tertiary_link'}
smaller={'residential','living_street','unclassified','pedestrian'}
district={}
n=0
for o in proc:
    t=o.tags
    if o.is_way():
        if t.get('tunnel') in ('yes','building_passage') or len(o.nodes)<2:continue
        k=t.get('highway','')
        ix=6 if k in names else 5 if k in normal else 4 if k in smaller else 3 if t.get('railway') in ('rail','tram') else 0
        if not ix:continue
        try:
            a=coords(sh.get_coordinates(sh.from_wkb(fac.create_linestring(o))))
            if not (minx-1400<a[0,0]<maxx+1400 and minz-1000<a[0,1]<maxz+1000):continue
            keep(a,ix,1.25)
        except (RuntimeError,ValueError):pass
    elif o.is_area():
        b=t.get('building')
        d=t.get('boundary')=='administrative' and t.get('admin_level')=='9' and 'kerület' in t.get('name','')
        city=o.orig_id()==1244004 and not o.from_way()
        wet=t.get('natural')=='water' or t.get('water')=='river' or t.get('waterway')=='riverbank'
        green=t.get('landuse') in ('forest','grass','meadow','village_green','cemetery','recreation_ground','allotments') or t.get('leisure') in ('park','garden','nature_reserve','golf_course','pitch') or t.get('natural') in ('grassland','wood','scrub','heath')
        if not (d or city or wet or green or b):continue
        try:
            for ring in o.outer_rings():
                if not city and not d and not wet:
                    x,z=(ring[0].lon-19.0435)*75350,(47.49898-ring[0].lat)*111180
                    if not (minx<x<maxx and minz<z<maxz): continue
                if b and not(d or city or wet or green):
                    # Preserve the full central plan. At conurbation scale, use
                    # one dot per surveyed outlying footprint for settlement density.
                    if len(ring)<4:continue
                    if abs(x)>4300 or abs(z)>4800:
                        a=coords(np.asarray([(v.lon,v.lat) for v in ring]))
                        middle=sh.Polygon(a).centroid
                        if not middle.is_empty:layers[11].append((round(middle.x),round(middle.y)))
                        continue
                a=coords(np.array([(v.lon,v.lat) for v in ring]))
                if len(a)<4:continue
                if city or d:
                    ref=0 if city else int(t['ref'])
                    if ref:district[ref]=sh.Polygon(a)
                    keep(a,9 if city else 8,0,ref)
                    print('Boundary',ref,o.orig_id(),len(a),a.min(axis=0).round(),a.max(axis=0).round(),flush=True)
                elif wet:
                    keep(a,1,1.0)
                    for hole in o.inner_rings(ring):
                        keep(coords(np.array([(v.lon,v.lat) for v in hole])),2,1.0)
                elif green:keep(a,0,2.0)
                elif b:keep(a,7,.92)
        except (RuntimeError,ValueError,KeyError): pass
print('Districts',sorted(district),flush=True)
dots=np.array(layers[11],dtype='<i2')
layers[11]=[(0,dots[i:i+30000]) for i in range(0,len(dots),30000)]
print('Paths, points',[(len(l),sum(len(a) for ref,a in l)) for l in layers],flush=True)
print('Outer footprints',len(dots),flush=True)
with dst.open('wb') as out:
    out.write(b'DUNAOSM3')
    for ix,l in enumerate(layers):
        out.write(struct.pack('<I',len(l)))
        for ref,a in l:
            out.write(struct.pack('<II',ref,len(a)))
            out.write(a.tobytes())
