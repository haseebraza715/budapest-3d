#!/bin/zsh
set -euo pipefail
cd "${0:A:h}"

if (( $# > 1 )) || [[ -n ${1:-} && $1 != --controls ]]; then
    print -u2 'Usage: zsh native.zsh [--controls]'
    exit 2
fi

zsh Budapest/build.sh "$@"
(
    cd Budapest
    for target in tests poses; do
        xcrun clang++ -std=c++20 -O3 -ffp-contract=fast -mmacosx-version-min=14.0 \
            "$target.cpp" -o "../build/$target"
        "../build/$target"
    done
)
if [[ ${1:-} == --controls ]]; then
    # Check the actual score using the app's stereo 48 kHz, 16-bit decoder.
    bytes=$(build/Duna.app/Contents/MacOS/Duna --sound | wc -c)
    if (( bytes != 32 * 48000 * 2 * 2 )); then
        print -u2 "Unexpected PCM length: $bytes bytes"
        exit 1
    fi
    print 'Audio     1,536,000 stereo frames from The Crossing'
    build/Inspect.app/Contents/MacOS/Duna
fi
