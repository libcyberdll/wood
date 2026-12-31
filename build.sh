#!/usr/bin/env bash
set -e

CC="${CC:-gcc}"
CFLAGS="${CFLAGS:--std=c11 -O2 -Wall -Wextra -pedantic}"

echo "Building wood.exe..."
$CC $CFLAGS -o wood.exe main.c
echo "Build complete: wood.exe"
