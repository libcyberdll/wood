#!/usr/bin/env bash
set -e

CC="${CC:-cc}"
CFLAGS="${CFLAGS:--std=c11 -O2 -Wall -Wextra -pedantic}"

case "$(uname -s)" in
    MINGW*|MSYS*|CYGWIN*)
        OUTPUT="wood.exe"
        ;;
    *)
        OUTPUT="wood"
        ;;
esac

echo "Building $OUTPUT..."
$CC $CFLAGS -o "$OUTPUT" main.c
echo "Build complete: $OUTPUT"
