#!/usr/bin/env bash
# Build script for Windows and Linux; Git checks this file out with LF endings.
set -e

CC="${CC:-gcc}"
CFLAGS="${CFLAGS:--std=c11 -O2 -Wall -Wextra -pedantic}"

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        OUTPUT="wood.exe"
        ;;
    Linux*)
        OUTPUT="wood"
        ;;
    *)
        echo "Unsupported platform: $(uname -s)" >&2
        exit 1
        ;;
esac

command -v "$CC" >/dev/null 2>&1 || {
    echo "Error: compiler '$CC' not found. Install GCC or set CC to your compiler." >&2
    exit 1
}

rm -f "$OUTPUT" &&
echo "Building $OUTPUT..." &&
"$CC" $CFLAGS -o "$OUTPUT" main.c &&
echo "Build complete: $OUTPUT"
