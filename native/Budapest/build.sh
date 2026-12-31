#!/bin/zsh
set -euo pipefail
cd "${0:A:h}"

build_app() {
    local bundle="../build/$1.app" source_file="$2"
    local app="$bundle/Contents"
    mkdir -p "$app/MacOS" "$app/Resources/Materials"
    xcrun clang++ -std=c++20 -O3 -ffp-contract=fast -fobjc-arc -mmacosx-version-min=14.0 \
        -Wall -Wextra -Wno-deprecated-declarations -framework CoreText -framework Foundation \
        -framework AppKit -framework Metal -framework MetalKit -framework ImageIO \
        -framework QuartzCore -framework UniformTypeIdentifiers -framework AVFoundation \
        -framework CoreGraphics "$source_file" -o "$app/MacOS/Duna"
    cp -X Info.plist "$app/"
    cp -X Materials/*.jpg "$app/Resources/Materials/"
    cp -X Skies/*.hdr Crossing.m4a Duna.icns Budapest.bin StreetPlan.bin Region.bin \
        src/Facades.metal src/Danube.metal "$app/Resources/"
    codesign --force --sign - "$bundle"
    codesign --verify --deep --strict --verbose=2 "$bundle"
}

build_app Duna src/Duna.mm
if [[ ${1:-} == --controls ]]; then
    build_app Inspect ../controls-test.mm
fi
