#!/bin/sh
# Build the full city from the sibling native scene. No files under web/ change.
set -eu
cd "$(dirname "$0")"
out="$PWD/build"
python3 partition.py
for tool in export compact streets; do
    "${CXX:-clang++}" -std=c++20 -O2 -ffp-contract=fast -I"$out/include" "$tool.cpp" -lz -o "$out/$tool"
    (cd ../Budapest && "$out/$tool" "$out")
done
python3 validate.py
