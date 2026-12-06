#!/bin/sh
set -e

SRC="$1"
OUT="${SRC%.*}" # Strips the .cpp extension
shift           # Removes $1 so "$@" only holds extra program arguments

g++ -Wall -std=c++20 "$SRC" -o "$OUT"
"./$OUT" "$@"
