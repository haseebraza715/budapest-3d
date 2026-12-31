#!/bin/sh
# Regenerate the walk without changing the shipped viewer or the main city build.
set -eu
cd "$(dirname "$0")"
out="$PWD/build"
python3 ../pack/partition.py "$out/include"
python3 prepare.py
for source in export.cpp ../pack/compact.cpp ../pack/streets.cpp; do
    tool=$(basename "$source" .cpp)
    "${CXX:-clang++}" -std=c++20 -O2 -ffp-contract=fast -I"$out/include" -I../pack "$source" -lz -o "$out/$tool"
    (cd ../Budapest && "$out/$tool" "$out")
done
python3 preview.py
