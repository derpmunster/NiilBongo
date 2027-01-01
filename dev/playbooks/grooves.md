# Grooves and Flair

Read this to add, change or rename a groove, or to touch `Groove.h`. Commands from the repository's root.

`python3 niilbongo/tools/grooves.py` writes `Grooves.h` in two seconds and ends with "<n> grooves, <n> of them out of the menu". It checks the drummer's rules on the way ("tom checks: 0 speed faults ..."). Never edit `Grooves.h`.

## Numbers: a project saves them

| Number | What |
| --- | --- |
| kit * 16 + place | A main groove, 16 places a kit |
| 4096 + groove * 8 + place | Its variations: Variation, Busy, Intro, Break, Fill ... |
| 16384 + groove * 16 + place | Tight, Loose, Ghost notes, Sparse, Open hats, Ride, Syncopated, Accents |
| 24576 + groove * 8 + place | Variations written anew in 1.1.0 (`variations.py`) |
| 28672 + groove * 8 + place | Snare rolls (`rolls.py`) |
| 32768 + family * 16 + place | The jazz brushes (`brushes.py`) |

**Kit 31, the next one, is the last whose variations fit.** From kit 32 on, `16384 + groove * 16` runs into 24576, and the ranges from 24576 and 28672 into the next. A later drum or percussion kit first needs new ranges, in `grooves.py`, `mainOf()` and the constants beside `kNewVariations` in `Groove.h`. A cinematic kit has main grooves only, and there is room for those.

A number never moves, and none goes away: a groove that leaves the menu gets `hidden`. Guards: `groove_numbers.txt` holds the numbers of 1.0.11, and the hash of each released kit in EngineTest holds number, names, tempo and strokes of all of them.

**The variations are made from the main groove.** Change one stroke in a main groove and up to a dozen others change with it.

## Where to write

| Grooves of | File |
| --- | --- |
| Drum and percussion kits | `G(kit, place, name, bpm, swing, {pad: strokes})` in `grooves.py`. 16 characters a bar: `X x o .` from hard to ghost, `1` to `9`, `-` rest |
| Cinematic kits | `GROOVES` in `cinema.py`, bar by bar, no variations. A groove's sixth value is the length of its bar |
| Chiptune | `chipgrooves.py` |
| Jazz with brushes | `brushes.py` |

In `cinema.py` each kit gives its pads short names, and all share one file: **a name that another kit has already moves that kit's grooves** ([T11](../TRAPS.md#tools)).

What the owner wants of them: a real player's flow for live kits, the grid for machines; one or two snare rolls in four bars at most; voices rare and low; no crash where the groove or Flair brings one; no brand, song or game names. Swells and run-ups are written where their blow lands; the engine starts them earlier.

## Add a groove

1. **Is there a place?** Every drum kit and every cinematic kit has all 16 (Tech DnB, 23, plays DnB's). Free: Latin (12) from place 10, Afro, Middle Eastern and Indian (13 to 15) from 12, Orchestral, Foley, Metal and Bells, Synthetic (16 to 19) from 7. A full kit gets a new groove only as a new kind of variation with a range of numbers of its own, as `rolls.py` did.
2. Write it, run `grooves.py`, and look at the diff: `git diff niilbongo/engine/Grooves.h` has new lines only, but for the count. (Tried: one groove at 12, 10 brought 12 numbers and moved nothing.)
3. The owner hears it.
4. Run the start of the engine test. It names the kit and prints its new hash: put that into `released[]`, only when the diff was right.

## Rename a groove

The name is not saved, so it may change, with care:

- **Words in the name are read:** "Funk", "Shuffle", "Swing", "Laid Back", "Dusty", "Golden", "Bossa", "One Drop", "Ballad" add feel; "Fill", "Roll", "Waltz" mean no variations; "Drill" changes a trap roll; "Samba", "Bossa", "Amapiano", "Highlife", "Soukous" choose a hand drum's lilt. The diff must show names only.
- `LIFT` in `cinema.py`, `niilbongo/tools/reel/reel.txt` and the lists in `niilbongo/tools/audit/` name grooves too.
- No two grooves of a kit with the same name and tempo: they would be one MIDI file, and `zips.sh` stops.
- The kit's new hash in EngineTest. As in `665743a` and `121ff21`.

## Change a released groove

**In the 17 drum kits, until 1.7.0 is out,** a groove may simply change once the owner has heard it: edit `grooves.py`, look at `git diff niilbongo/engine/Grooves.h` (only that kit's lines, no number gone), set the kit's hash, and say in the release notes that older songs play it anew ([D31](../DECISIONS.md)). Everywhere else:

Only with the owner's yes, and **old projects keep the old strokes.** The pattern is `kBefore14` (1.4.0, DnB Brown Paper). It cannot be used again: projects saved since 1.4.0 carry the mark that says "as they are now".

1. A new table beside `kBefore14[]`, written by `grooves.py`, with number and old strokes.
2. A new bit in `PLC1` (16 is the next) and a flag in `Drums` beside `before14`: saved in `saveState()`, read in `loadState()`, handed to `readGroove()`.
3. The flag goes off where a groove is picked: wherever `before14 = false` is set (`KitSwitch.h`, `useGroove()` in `DrumPanel.cpp`).
4. `niilbongo/dev/Older.h`: a project as the last version wrote it. A test that it plays the old strokes and a picked groove the new ones.
5. The kit's hash.

The other way, for a groove written anew: a hidden new number that `writtenAnew()` puts in its place (UK Drill). It hangs on `Drums::leans`, so it works only for projects from before 1.1.0.

## Flair and the hands

`applyFlair()` deals fills, variations, hits and pauses; `timeHand()`, `twoHands()`, `realHats()` and `playRolls()` make drummers of the live kits; `placeHits()` and `landSwells()` come last. All of it runs whenever a groove is read (`Drums::readTouched()`), so what you change there **moves released grooves in people's songs**: switch it by a mark, as `leans` and `Flair::on` do. A drummer's fill keeps the rules in the head of `fills.py`, part 2c, which hold over 2b above them.

**Check:** the engine test, all of it; `old.sh` says 0 differ; `soak.sh`.

## A complete answer or change also covers

- The groove at half and double speed, with Swing and Feel turned, Humanize at 0 and 100, Flair rolled again.
- To the piano roll and as a MIDI file: no note past the last bar line, bars of three or five.
- Another kit under the groove, and the groove under its kit's multitrack version.
- Counts of grooves in guide, release notes and website text; `CREDITS` if a player was measured.
- The owner's ears; the reel, if it plays there.
