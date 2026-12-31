# Budapest map data

The native build uses the three packed maps and two generated headers already in this tree. Python and the original source data are optional. Coordinates are metres east and south of 47.49898° N, 19.04350° E.

| Output | Generator | Native use |
| --- | --- | --- |
| `Budapest.bin` | [prepare.py](prepare.py) | [Geo.h](../src/Geo.h) reads terrain, banks, land cover, 14,855 building footprints, tree sites and 12,583 road segments. |
| `Region.bin` | [regional.py](regional.py) | [Map.h](../src/Map.h) displays the wider street plan, city boundary and 23 districts. |
| `StreetPlan.bin` | [streets.py](streets.py) | [Streets.h](../src/Streets.h) adds lane markings, 5,903 road segments, 1,025 crossings and 2,902 tram segments. |
| `PublicGardens.h` | [squares.py](squares.py) | Forecourt planting and paving |
| `Squares.h` | [make.py](make.py) and [square.in](square.in) | Fővám and Gellért squares |

The 3D model covers a smaller area than the overview. The generator reserves space for custom landmarks, selects extra buildings by OSM ID and estimates missing heights. Shorelines, plantings and road widths are approximate. The packed district polygons leave a gap near Margaret Island.

## Check the supplied maps

Run all commands from this directory. The reference environment used Python 3.9.6. Once the dependencies are installed, validation runs offline.

```sh
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
python validate.py --release
```

## Optional rebuild

Put the original PBF and 20 Terrarium tiles in `data/` using the names in [inputs.sha256](inputs.sha256). These raw files are excluded. Run `shasum -a 256 -c inputs.sha256` to check a saved snapshot.

If you only have access to current data, these Bash or Zsh commands fetch a fresh set. The upstream files change. Newer extracts may need updated object IDs or geometry filters and can produce different outputs.

```sh
mkdir -p data
curl -fL https://download.bbbike.org/osm/bbbike/Budapest/Budapest.osm.pbf -o data/Budapest.osm.pbf
for x in {2263..2266}; do
  for y in {1430..1434}; do
    curl -fL "https://s3.amazonaws.com/elevation-tiles-prod/terrarium/12/$x/$y.png" -o "data/t-$x-$y.png"
  done
done
```

Generate `geodata.p` locally with [extract.py](extract.py). Only load this trusted intermediate because the scripts use Python pickle. Run the steps in order, stopping on any error.

```sh
python extract.py data
python prepare.py data data/Budapest.bin
python regional.py data/Budapest.osm.pbf data/Region.bin
python streets.py data data/Budapest.bin data/StreetPlan.bin
python squares.py data
python make.py
python validate.py data
```

The outputs stay in `data/`. For a snapshot comparison, run `python validate.py data --release` and compare both headers with `cmp data/Squares.h ../src/Squares.h` and `cmp data/PublicGardens.h ../src/PublicGardens.h`. To adopt a rebuild, replace the three maps in the parent directory and both headers in `../src/` together. Street attributes depend on the exact order of the base road segments.

## Optional landmark survey

After extraction, project the current C++ meshes and compare their upper walls and roofs with mapped footprints. The percentage is intersection area divided by union area. The labels refer to ELTE north and south, Buda Castle, Hotel Gellért and Parliament (`square`). [placement.tsv](placement.tsv) records historical anchor measurements from an earlier model.

```sh
c++ -std=c++20 -O2 -I../src shapes.cpp -o data/trace
data/trace data/model
python measure.py data
```

## Sources and credits

- Map data © [OpenStreetMap contributors](https://www.openstreetmap.org/copyright). The OSM-derived database is available under the [Open Database License 1.0](https://opendatacommons.org/licenses/odbl/1-0/). The [BBBike Budapest extract](https://download.bbbike.org/osm/bbbike/Budapest/) used here is dated 5 December 2026.
- Mapzen [Terrain Tiles on AWS](https://registry.opendata.aws/terrain-tiles/), accessed 13 December 2026. Europe terrain data produced using Copernicus data and information funded by the European Union – EU-DEM layers. See [terrain source credits and terms](https://github.com/tilezen/joerd/blob/master/docs/attribution.md).
