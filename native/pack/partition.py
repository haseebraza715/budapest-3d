"""Generate the browser's scene partition and detail settings in build/include."""

import argparse
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / "Budapest" / "src"
OUTPUT = HERE / "build" / "include"


def patch(source, changes):
    """Fail on a changed anchor instead of silently baking the wrong detail level."""
    for before, after in changes.items():
        if before not in source:
            raise ValueError(f"Missing native fragment {before!r}. Update partition.py.")
        source = source.replace(before, after)
    return source


def partition(scene):
    body = scene[scene.index("inline void buildCity"):scene.index("inline void liveCity")]
    body = patch(body, {
        "inline void buildCity(Mesh& m){": "template<class Fn>void partition(Mesh& m, Fn end){",
        ";urban::": ";\n    urban::",
        ";riverfrontDetails": ";\n    riverfrontDetails",
        ";quayLife": ";\n    quayLife",
    })
    # export.cpp uses the section order to set landmark visibility distances.
    boundaries = (
        "urban::", "placed(", "remap(", "campusBuilding(", "quayGardens",
        "castleOrchard", "riverfrontDetails", "quayLife", "squares(",
        "civicGrounds(", "m.append(local,royal", "for(int i=0;",
    )
    lines = []
    for line in body.splitlines():
        if line.strip().startswith(boundaries):
            line += f'end("{line.strip()[:24]}");'
        lines.append(line)
    body = patch("\n".join(lines), {
        "urban::tracks(m);": "foliage::lowTreeDetail=false;urban::tracks(m);",
        "placed(m,gell,buildGellert);":
            "foliage::lowTreeDetail=true;placed(m,gell,buildGellert);foliage::lowTreeDetail=false;",
        "hillGardens(m);": "foliage::lowTreeDetail=false;hillGardens(m);",
        "promenade(m);": "foliage::lowTreeDetail=false;promenade(m);",
    })
    # The browser moves the cable cars but leaves their track in a static cell.
    return body[:body.rindex("}")] + '    cable.add(m,funicularPart(true));end("Incline");\n}\n'


def city(source):
    # Coarsen distant terrain and roofs. Keep the branches along the quay.
    return patch(source, {
        "d<466?15:(d<1340?24:48)": "d<466?36:(d<1340?65:135)",
        "j<=42": "j<=16",
        "j/42.f": "j/16.f",
        "3950?100:20": "3950?100:40",
        "setback<820": "setback<480",
        "setback<465": "setback<245",
        "setback<275": "setback<185",
        "setback<240": "setback<170",
        "std::vector<V> loop(np)": "if(setback>2600){top+=.54f*slopeH;slopeH=0;} std::vector<V> loop(np)",
        "avenueTree(m,{x,height(x,z)-.65f,z},h,seed,close);":
            """foliage::lowTreeDetail = !(z>-1350 && z<1320 && std::min(fabsf(x-shore(-1,z)),fabsf(x-shore(1,z))) < 66);
            avenueTree(m,{x,height(x,z)-.65f,z},h,seed,close);
            foliage::lowTreeDetail=true;""",
        "RNG r{97634};": "RNG r{97634}; foliage::lowTreeDetail=false;",
        "// Keep the island": "foliage::lowTreeDetail=true;\n        // Keep the island",
    })


def foliage(source):
    return patch(source, {
        "inline void grow": "inline bool lowTreeDetail=true;\ninline void grow",
        "if(!(h>0))return;": """if(!(h>0))return;
    bool remote=detail==Detail::distant;
    if (lowTreeDetail || remote)detail=detail==Detail::close?Detail::street:Detail::distant;""",
        "for(int j=0;j<3;++j){\n            V out=radial(phase": """if(remote){
            // Offset the sunlit shoulder from the broad lower spray.
            V offset=opening*(radius*(upright?.09f:.23f));
            spray(crown-offset-up*.044f,2.16f*radius,.99f*(1-skirt),2,.38f);
            spray(crown+offset+up*.092f,1.86f*radius,.82f*(1-skirt),2,.55f);
            return;
        }
        for(int j=0;j<3;++j){
            V out=radial(phase""",
        "1.69f*radius,.82f*(1-skirt),3": "1.82f*radius,.88f*(1-skirt),2",
        "1.62f*radius,.75f*(1-skirt),3": "1.72f*radius,.79f*(1-skirt),2",
        ",c,normal,0}": ",c,normal,-0.001f}",
    })


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", nargs="?", type=Path, default=OUTPUT)
    output = parser.parse_args().output.resolve()
    if output == SRC or SRC in output.parents:
        parser.error("Choose an output directory outside Budapest/src.")
    output.mkdir(parents=True, exist_ok=True)
    # Quoted includes resolve relative to the including header, so mirror the
    # native include tree here to apply both substitutions throughout the scene.
    transforms = {"City.h": city, "Foliage.h": foliage}
    for path in SRC.glob("*.h"):
        text = path.read_text()
        if path.name in transforms:
            text = transforms[path.name](text)
        (output / path.name).write_text(text)

    (output / "partition.h").write_text(partition((SRC / "Scene.h").read_text()))
    # Pull just the C++ material classifier from the Objective-C++ texture code.
    materials = (SRC / "Materials.h").read_text()
    start = materials.index("inline unsigned surfaceClass")
    end = materials.index("\n}", start) + 2
    (output / "surface.h").write_text(materials[start:end] + "\n")


if __name__ == "__main__":
    main()
