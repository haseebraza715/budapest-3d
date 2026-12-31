#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
compile() {
    "${CXX:-clang++}" -std=c++20 -Wall -Wextra -ffp-contract=fast -I../Budapest/src "$@"
}
compile -O2 export.cpp -o build/export
build/export build
case "${1:-}" in
    "") ;;
    --check|--preview)
        compile -O3 transport/bake.cpp -pthread -o build/bake
        python3 bake.py
        if [ "$1" = --preview ]; then
            compile -O2 ../pack/compact.cpp -lz -o build/compact
        fi
        python3 walk.py "$@"
        ;;
    *) echo "Usage: sh build.sh [--check | --preview DIR]" >&2; exit 2 ;;
esac
