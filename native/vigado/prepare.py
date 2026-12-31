"""Fit the promenade into private copies of the shared browser headers."""
from pathlib import Path

include = Path(__file__).resolve().parent / "build" / "include"


def replace(header, before, after):
    path = include / header
    text = path.read_text()
    if text.count(before) != 1:
        raise SystemExit(f"Update prepare.py for the new {header} near {before!r}")
    path.write_text(text.replace(before, after))


# The replacement promenade seats the bronze on its own ornamental rail.
replace("Promenade.h", "    princessRail(m,p);", "")
replace("Promenade.h", "    riverwalk::princess(upper);", "")
replace("Promenade.h", "    upper.box({194,4.786f,410},{6.30f,.144f,11.8f},0xc2b7a5);", "")

# Keep the mapped footprint for tree exclusion but skip the generic building.
replace("City.h", "planting.building(loop);", """planting.building(loop);
        if(id==523254902u){src.off+=2*nf;continue;}""")

# Approach the two custom track centrelines gradually outside the modelled strip.
replace("Geo.h", "    p.y+=.24f;", """    if(p.z>190 && p.z<485){
        V t=korzo::local(p);
        t.x=std::lerp(t.x,-5.f+1.67f*side,1.f-blend((fabsf(t.z)-80.f)/35.f));
        p=korzo::world(t);
    }
    p.y+=.24f;""")

# Replace generic planting in the square. Use plane trees along the grilles.
replace("Foliage.h", "    if(!(h>0))return;", """    if(!(h>0))return;
    V nearSquare=korzo::local(base);
    if(nearSquare.x>-1 && nearSquare.x<60 && nearSquare.z>-76 && nearSquare.z<82)return;""")
replace("Foliage.h", "    Form f=forms[kind];", """    if(base.x>7.2f && base.x<7.95f && fabsf(base.z)<81.f && fabsf(base.y)<.1f)
        kind=(seed>>4)%2;
    Form f=forms[kind];""")
