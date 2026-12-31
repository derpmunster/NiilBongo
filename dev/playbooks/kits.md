# Kits, pads and levels

Read this to add a kit, change a pad's sound, or set levels. For new models, cymbals or hits read [sound.md](sound.md) first; for grooves [grooves.md](grooves.md). Commands from the repository's root.

**The owner hears it first.** Sounds, then grooves, go to the owner as files, one family or bank at a time, and nothing goes into a kit before the yes. One pad as a WAV, without reverb, echo and limiter: `g++ -std=c++17 -O2 -w niilbongo/tools/hit.cpp -lpthread -o /tmp/hit && /tmp/hit <kit> <pad> out.wav [velocity]` (both count from 0). A sound that is in no kit: `niilbongo/tools/try.cpp`, its head says how.

## What is where

- `niilbongo/tools/kits.py` holds every kit in `KITS`; **a kit's number is its place there**. Each pad is a name (23 letters at most), a role, up to four layers, and its own settings. It writes `FactoryKits.h`. The comments in it count kits from 1, everything else from 0.
- The role decides the target level, the reverb send and the tuning group: `kick snare clap tom hat ohat cym ride perc tone hit fx riser`.
- Bank A of a drum kit follows the General MIDI drum map; Tech DnB has the pads of DnB, whose grooves it plays.
- B15 and B16 (30 and 31) are a drum or percussion kit's riser and effect: `G()` in `grooves.py` refuses strokes there (`OK_PAD`).

## Change a released pad

Needs the owner's yes. A project keeps its own pads, so only kits picked from now on change ([why](../ARCHITECTURE.md#what-a-project-holds-and-what-it-only-names)); the release notes say "pick the kit again to hear it". Never change a pad's place. Its name matters too: grooves (`cinema.py`), tracks (`Tracks.h`), stickers and old projects' tuning groups go by it. After the change: the levels, below.

## Levels

Only the pads you changed get new numbers.

```sh
python3 niilbongo/tools/kits.py
g++ -std=c++17 -O2 -w -I. niilbongo/tools/level.cpp -lpthread -o /tmp/nblevel        # again after every kits.py
echo "0 2" > /tmp/pads.txt                                                           # one line for each changed pad: kit pad
/tmp/nblevel /tmp/pads.txt | grep -v '^#' > /tmp/new.txt
awk 'NR == FNR { n[$1 " " $2] = $0; next } ($1 " " $2) in n { print n[$1 " " $2]; delete n[$1 " " $2]; next } { print } END { for (k in n) print n[k] }' /tmp/new.txt niilbongo/tools/levels.txt > /tmp/levels.txt && cp /tmp/levels.txt niilbongo/tools/levels.txt
python3 niilbongo/tools/kits.py && git diff --stat                                    # levels.txt: your pads and nothing else
```

Cinematic kits have no lines there: their levels are the gains in `kits.py`, on top of each hit's own ([sound](sound.md#add-a-cinematic-hit)).

Then, for a drum or percussion kit, in this order. Each is a file you write only with `--write`; without it the tool just says what it would do.

| Tool | What | Careful |
| --- | --- | --- |
| `soundcheck.py` | Pads an ear finds too loud | Adds to `soundcheck.txt` for **every** pad over its cap, not only yours. Run `kits.py`, compile and measure again before a second `--write` |
| `tomlevel.py` | A drum kit's toms against its snare | Adds to `tomtrims.txt` in the same way |
| `fxlevel.py` | The four FX states equally loud | Adds to `fxtrims.txt`, all kits; twice is enough |
| `aggrotrim.py --kit "<name>"` | As loud at every AGGRO setting as at 50 | With `--write` it sets this kit's lines. Without `--kit` it measures and rewrites all kits |

Their commands stand at the head of each file, for `fxlevel.py` in `fxlevel.cpp`. After each one run `kits.py`, and look at `git diff`: lines of kits you did not touch go back.

**FX states** of a kit are tables in `kits.py`: `BIG`, `MIX_ROOM`, `MIX_BUS`, `SPACE` by kit, `ROOM_SEND`, `BIG_SEND`, `MIX_SEND` by role, `CINEMA` for the cinematic ones. A project holds them as values. After a change: `fxlevel.py`, then `aggrotrim.py`.

## Add a kit

As in `40b78b1` and `baa0933` (Cyberpunk Voices, Tribal Voices). Tried on 2026-12-31 with a cinematic kit up to the grooves.

1. `kits.py`: append to `KITS` at the very end. A cinematic kit (kind 3) also needs its name in `CINEMA`; a drum or percussion kit needs a row in `BIG`, `MIX_ROOM` and `MIX_BUS`, and `PAN`, `CYM_LOUD`, `LEVEL`, `SPACE` as its sounds ask. Missing: a `KeyError`.
2. `grooves.py`: a number at the end of `KIT_FEEL`. Its 16 grooves: `GROOVES` in `cinema.py` for a cinematic kit, else as [grooves.md](grooves.md) says.
3. **A cinematic kit:** a row at the end of `kCinemaFills[]` in `Groove.h`, at the kit's number minus 24. Nothing warns you: Flair reads past the end of the list.
4. **A drum or percussion kit:** `ofCinema()` in `Groove.h` takes every kit from 24 on for cinematic, but Chiptune: leave yours out as well. A percussion kit must also be left out of `kit < 12 || kit >= 20`, which means "drum kit" in `Groove.h`, in `grooves.py` (many places) and in the tests.
5. `Tracks.h`: a plan for its eight tracks, unless its drum pads sort by name. ÄfÄX's stacks follow it.
6. If it has voices: `isVoice()` in `Groove.h`, or Flair moves and repeats them.
7. Levels, above; `aggrotrim.py --kit "<name>" --write` for every kind; `kits.py` last.
8. `EngineTest.cpp`: "31 factory kits with their pads"; the kit's hash at the end of `released[]`. The failing test does not print it for a kit that is not in the list: put a 0 there first. A block of its own, as "1.5.0: Cinematic Hybrid".
9. The window finds the kit by itself, and so do FL's presets. The VST3's list stays 23 long.
10. Pictures: `niilbongo/dev/guidepics.py` reaches the last kits by counting back from the first (`back()`): one more kit moves every count.

**Check:** the start of the engine test, then all of it; StickerTest for the names; Flair with fills under the compiler's checks: `bash niilbongo/dev/soak.sh 3000 1 8 checked`; `same.sh` says 0; the owner's ears.

Pads of a kit you may append at free places: add them to the kit's plan in `Tracks.h` too (EngineTest checks that every pad has one track).

## A complete answer or change also covers

- Old projects with the kit; a kit saved by the user; a multitrack kit; the kit changed while a song plays.
- Dry, Room, Mix, Big; AGGRO at 0, 50 and 100; the limiter on the hardest strokes; load.
- The grooves of the kit, and Flair on them; Key and Tuning for pads that ring on a note.
- Counts: guide, release notes, website text, both `READ ME` files in `niilbongo/dist/`; the reel; `CREDITS.md` for measured recordings.
- ÄfÄX, whose stacks and demo loops use these kits.
