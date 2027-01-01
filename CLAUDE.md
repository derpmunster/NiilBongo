# NiilBongo

A free drum and percussion synth: a native FL Studio plugin and a VST3 for Windows and macOS, and a standalone Windows app. C++17, no JUCE, MIT license. Every sound is synthesized.

The owner is GitHub `derpmunster` (timezone Europe/Helsinki) and plays the native FL version on Windows. Work goes on in `main`. What is released and open: [dev/STATUS.md](dev/STATUS.md).

It shared TapparSAW's repository until 2026-12-31. The commits are all here; **releases and tags up to 1.6.0 are only in `derpmunster/TapparSAW`**. The tools that compare versions need the tags:

```sh
git fetch https://github.com/derpmunster/TapparSAW 'refs/tags/niilbongo-*:refs/tags/niilbongo-*'
```

## Read this for that task

| Task | Read |
| --- | --- |
| Find your way: parts, signal path, threads, saved state, generated files | [dev/ARCHITECTURE.md](dev/ARCHITECTURE.md) |
| Add or change a kit, a pad's sound, levels, FX states, mixer tracks | [dev/playbooks/kits.md](dev/playbooks/kits.md); [anew](dev/playbooks/iconic.md) |
| Add, change or rename a groove; Flair, fills, rolls | [dev/playbooks/grooves.md](dev/playbooks/grooves.md) |
| Sound models, cymbals, cinematic hits, made sounds; any code in `niilbongo/engine/` | [dev/playbooks/sound.md](dev/playbooks/sound.md) |
| Host parameters, a new field of a layer or pad, saved state | [dev/playbooks/parameters.md](dev/playbooks/parameters.md) |
| FL Studio, VST3, the app, notes, automation, MIDI | [dev/playbooks/hosts.md](dev/playbooks/hosts.md) |
| The window: controls, drawing, texts, menus, files | [dev/playbooks/window.md](dev/playbooks/window.md) |
| Build, choose tests; read or change GitHub's build | [dev/playbooks/build-test.md](dev/playbooks/build-test.md) |
| Prove that sounds are unchanged; load; benches that judge kits, grooves and mixes | [dev/playbooks/measure.md](dev/playbooks/measure.md) |
| Release; reel, videos, user's guide, installers | [dev/playbooks/release.md](dev/playbooks/release.md) |
| Carry a fix to or from another product | [dev/playbooks/carry-over.md](dev/playbooks/carry-over.md) |
| Something is wrong | [dev/TRAPS.md](dev/TRAPS.md), by symptom |
| Why is it like this? Before you undo a choice | [dev/DECISIONS.md](dev/DECISIONS.md) |
| How a number was found; the owner's exact words | [dev/INDEX.md](dev/INDEX.md), the history by topic. Never read it whole |

## Rules that must hold

**When a request goes against one of these rules,** the owner's too, change nothing yet. Say what would be lost, offer the nearest safe way, and go on only after a second yes. (Owner, 2026-12-31.)

People's songs depend on 1 to 6. "No test" means that only you can catch the mistake.

1. **Append only.** Kits, pads, grooves, sound models, noises, cymbals, hits, made sounds, the fields of a layer and a pad, and host parameters are saved by number or position: never insert, remove or reorder. Guard in EngineTest: a hash of each released kit's grooves, by the kit's number; length, loudness and brightness of each made sound. For models, noises, cymbals, hits, fields and host parameters no test compares with a release.
2. **A list behind a host parameter, and the chip's waves and ways, cannot even grow,** because a song's automation, and for the chip the project itself, holds a fraction of the list: FX states, delay times, Key, the VST3's kit list (`kHostKits`, 23 kits for good). A released parameter keeps its range and default too. Guard: EngineTest and Vst3Host, for the VST3's list only.
3. **What is released keeps its sound,** but the 17 drum kits may change until 1.7.0 is out ([D31](dev/DECISIONS.md)). Hits, cymbals, made sounds and grooves are saved as numbers: changing one changes people's songs. An engine change is switched: old projects lack the mark that turns it on. Guard, by hand: [measure](dev/playbooks/measure.md).
4. **New saved data goes behind `KEY2`** and before the wrapper's last 8 bytes; chunks are read at fixed places. Guard: EngineTest opens states cut short, as older versions wrote them.
5. **IDs never change:** VST3 `0xFDD78CC9,0xD999436C,0xAACBF327,0x4BAAEF2D`, Windows installer `{06D01360-4432-4D6D-90C4-E30E733BA475}`, Mac `com.niilbongo.pkg`. Projects and updates find the product by them. No test.
6. **A released kit, and its eight mixer tracks, keep their names and numbers.** A project knows its kit by name and kind; people's mixers are made for the tracks. Guard: EngineTest, for some pads' tracks only.
7. **Generated files are never edited by hand:** `FactoryKits.h`, `Grooves.h`, `FactoryHits.h` and more, [here](dev/ARCHITECTURE.md#generated-files-never-edit-by-hand). `tools/level.cpp`'s output is never copied whole, and `hitlevels.sh` never runs without a name: both move released levels.
8. **No sound or groove goes into a kit before the owner has heard and approved it** (owner; every kit was made that way). Files to listen to come first.
9. **The audio thread allocates nothing and never waits longer than 0.3 ms.** Guard: EngineTest and `soak.sh` count requests for memory. No host is called while `Drums::edit` is held.
10. **No recordings, no brand, game, song or drum machine names; free licenses only** (owner). Makers of recordings a voice was measured on go into `niilbongo/CREDITS.md`. The SDKs in `third_party/flsdk/` and `third_party/vst3sdk/` are fetched and stay out of the repository.
11. **The root's `engine/`** is a copy of TapparSAW's: the reverb of kits from before 1.0.13, and math under today's sound. Never change or sync it.
12. **Users read US English and are sent to https://eetusalin.fi/projects/niilbongo/, not to GitHub** (owner, 2026-12-26 and 12-29). Links that download a file straight away are fine; the README may link to GitHub for building and source code.
13. **Every new feature goes into the user's guide,** for Windows and Mac.
14. **The repository is public:** no secrets, private links or personal details.
15. **Nothing is released without the owner's yes, and only the owner publishes.** Agents make the reel, the owner approves it (2026-12-31). Nothing is installed or run on the owner's PC.

Simple beats clever: easy to use, no bloat, low CPU and memory.

## Build and test (Linux, from the repository root)

```sh
# grooves, kits, saved kits: the start of the engine test, under a minute on a free core. Last line "0 failed"
(cd niilbongo/tests && { sed -n '1,/every released groove is the one it was/p' EngineTest.cpp; echo '} std::printf("%d failed\n", failed); return failed != 0; }'; } | g++ -x c++ - -std=c++17 -O2 -w -lpthread -o /tmp/nbq) && /tmp/nbq | grep -v PASS
# the whole engine test: 7 minutes on GitHub's Windows, over 20 on two busy cores. Last line "0 failed"
g++ -std=c++17 -O2 -w niilbongo/tests/EngineTest.cpp -lpthread -o /tmp/nbet && /tmp/nbet | grep -v PASS
bash niilbongo/dev/same.sh niilbongo-v1.6.0       # do the older kits still give the same samples? "... 0 differ"
bash niilbongo/dev/habits.sh                      # every knob, button and text of the window, no screen, 2 minutes: "0 failed"
cmake -S . -B build                               # once in a clone: fetches both SDKs, a few seconds
```

The plugins are built with zig and run under Wine: [build-test](dev/playbooks/build-test.md). Every push builds and tests on GitHub's Windows and Mac, unless its last commit has `[skip ci]`: use that for documentation and unfinished work. Commit as `derpmunster <44649858+derpmunster@users.noreply.github.com>`.

## Update with your change, in the same commit

| Change | Document |
| --- | --- |
| Anything a user notices | `niilbongo/dev/release-notes.md`, and the guide's text in `niilbongo/dev/guide-next.md` |
| A part, a thread, saved state, a generated file | `dev/ARCHITECTURE.md` |
| Steps that no longer fit | Their playbook |
| Something decided, by the owner or by measurement | `dev/DECISIONS.md` |
| A mistake that cost time | `dev/TRAPS.md` |
| Released, or a question answered | `dev/STATUS.md` |
| How a mechanism works in detail, what was measured | The coming version's section at the top of `dev/HISTORY.md`, with a line in `dev/INDEX.md` |

Then run `python3 dev/check_docs.py`, a second.

## Relatives

Code is shared by copy, and fixes are carried by hand, both ways (owner, 2026-12-31). Name a fix to shared code in your report, with the products it may concern.

- **TapparSAW:** `ui/Platform*`, `ui/MacGdi.h`, the typeface, `installer/`, `fetch_sdk.cmake`. A change to these is a commit of its own.
- **Jousimies:** the choir in `niilbongo/engine/choir/` is a copy of its 1.2.0. **Vaskikas:** its cymbals are a copy of `Bronze.h`. **ÄfÄX:** its stacks follow the track names in `Tracks.h`.
