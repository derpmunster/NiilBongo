#!/bin/bash
# The release's two videos (the owner, 2026-12-28: with every release of both synths), made after the reel:
#   STARTS=$PWD/starts.txt bash niilbongo/dev/reel.sh reel ; bash niilbongo/dev/video.sh reel starts.txt video     ->  NiilBongo-<version>-Groove-reel.mp4 (the whole reel, 1920 x 1080) and -Short.mp4 (1080 x 1920, under a minute)
# The window in them is the real one, built for Windows here and run in Wine (niilbongo/tools/reel/film.cpp), so a new look or kit is in the next video by itself; the frame around it is video.py beside it.
# What the short plays stands in reel.txt: "# short: 2, 11". Needs wine, Xvfb, ffmpeg, python3 with numpy, Pillow and ziglang. Five minutes on four cores.
set -euo pipefail
[ $# = 3 ] || { sed -n 2,5p "$0"; exit 1; }
ROOT=$(cd "$(dirname "$0")/../.." && pwd); mkdir -p "$3"; REEL=$(cd "$1" && pwd); STARTS=$(realpath "$2"); OUT=$(cd "$3" && pwd); cd "$ROOT"
V=$(sed -n 's/.*CFBundleShortVersionString<\/key><string>\([0-9.]*\)<.*/\1/p' niilbongo/vst3/Info.plist.in)
T=$(mktemp -d); X=; trap '[ -z "$X" ] || kill "$X"; rm -rf "$T"' EXIT; jobs=()
for f in niilbongo/tools/reel/film.cpp niilbongo/ui/DrumPanel.cpp ui/PlatformWin.cpp engine/Imprints.cpp engine/Bodies.cpp engine/AudioFile.cpp; do
    python3 -m ziglang c++ -target x86_64-windows-gnu -std=c++17 -O2 -w '-DPRODUCT_NAME="NiilBongo"' -I. -c "$f" -o "$T/$(basename "$f").o" & jobs+=($!)
done
for j in "${jobs[@]}"; do wait "$j"; done
python3 -m ziglang c++ -target x86_64-windows-gnu "$T"/*.o -lgdi32 -luser32 -lgdiplus -lole32 -lcomdlg32 -lshell32 -lwinmm -ladvapi32 -luuid -o "$T/film.exe"
export DISPLAY=:19; Xvfb :19 -screen 0 3000x1800x24 > /dev/null 2>&1 & X=$!; sleep 2; kill -0 "$X" # a screen of its own: others are too small, and an old one's socket stays behind when it is gone
env -i PATH=/usr/bin:/bin HOME="$HOME" DISPLAY=:19 WINEDEBUG=-all timeout 180 wineboot -i > /dev/null 2>&1 || true # Wine's own folder, once and not by three films at the same time
for how in tall wide; do python3 niilbongo/tools/reel/video.py "$REEL/NiilBongo-$V-Groove-reel.mp3" "$STARTS" "$T/film.exe" "$OUT" "$V" $how; done
