"""Extract map features within the Budapest study area, in local east/south metres."""
import osmium as os
import shapely as sh
from shapely.affinity import affine_transform
import sys,pickle
from pathlib import Path
root=Path(sys.argv[1])
x0,y0=19.0435,47.49898
sx,sy=75350.,-111180.
def xy(lon,lat):return (lon-x0)*sx,(lat-y0)*sy
def inside(x,z):return abs(x)<4250 and -4200<z<5380
def world(poly):return affine_transform(poly,(sx,0,0,sy,-x0*sx,-y0*sy))
factory=os.geom.WKBFactory()
polys=[];lines=[];points=[]
obj=os.FileProcessor(str(root/'Budapest.osm.pbf')).with_areas()
print(obj.header.get('osmosis_replication_timestamp'),flush=True)
obj=obj.with_filter(os.filter.KeyFilter("building","highway","natural","landuse","leisure","name","waterway","water","railway","man_made","amenity","bridge"))
for o in obj:
    try:
        if o.is_node():
            if not o.location.valid():continue
            x,z=xy(o.location.lon,o.location.lat)
            if not inside(x,z):continue
            if o.tags.get("natural")=='tree' or o.tags.get("name") or o.tags.get("highway") in ('street_lamp','bus_stop'):
                points.append((o.id,x,z,dict(o.tags)))
        elif o.is_way():
            if len(o.nodes)<2:continue
            if not o.tags.get("highway") and not o.tags.get('railway') and not o.tags.get('waterway') and not o.tags.get('bridge'):continue
            n=o.nodes[0];x,z=xy(n.lon,n.lat)
            if inside(x,z):
                line=world(sh.from_wkb(factory.create_linestring(o)))
                lines.append((o.id,line,dict(o.tags)))
        elif o.is_area():
            t=o.tags
            wet=t.get('natural')=='water' or t.get('water')=='river' or t.get('waterway')=='riverbank'
            if not(wet or t.get('building') or t.get('leisure') or t.get('landuse') or t.get('natural') or t.get('man_made')=='bridge'):continue
            ring=next(iter(o.outer_rings()))
            if not wet and not inside(*xy(ring[0].lon,ring[0].lat)):continue
            geom=world(sh.from_wkb(factory.create_multipolygon(o)))
            for pp in geom.geoms:
                if pp.is_empty or not pp.intersects(sh.box(-4250,-4200,4250,5380)):continue
                polys.append((o.orig_id(),pp,dict(t)))
    except (RuntimeError,ValueError,StopIteration):pass
print(len(polys),len(lines),len(points))
pickle.dump((polys,lines,points),open(root/'geodata.p','wb'))
