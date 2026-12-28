#!/bin/bash
# Measures what the desk of every cinematic hit has to be set to, and writes it into engine/FactoryHits.h. Run it after a change to a hit's
# numbers (tools/hits.py), its recipe (engine/Hits.h) or the engine (engine/Hit.h):
#   bash niilbongo/dev/hitlevels.sh                  all of them (about ten minutes). Released hits must keep their lines: they sound as they did
#   bash niilbongo/dev/hitlevels.sh Heartbeat ...    only the hits whose name begins like that; every other line stays as it is
set -e; cd "$(dirname "$0")/.."; python3 tools/hits.py; out=$(mktemp -d)
g++ -std=c++17 -O2 -w dev/hitlevels.cpp -lpthread -o "$out/hitlevels"; "$out/hitlevels" 32 "$@" > "$out/levels.txt"
if [ $# = 0 ]; then cp "$out/levels.txt" tools/hit_levels.txt
else awk -F' [|] ' '{ k = $1 "|" $2 "|" $3 } NR == FNR { line[k] = $0; next } { print (k in line) ? line[k] : $0 }' "$out/levels.txt" tools/hit_levels.txt > "$out/all.txt"; cp "$out/all.txt" tools/hit_levels.txt; fi
rm -r "$out"; python3 tools/hits.py
