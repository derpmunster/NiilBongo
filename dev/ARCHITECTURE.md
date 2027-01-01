# Architecture

The parts, how a hit becomes sound, and what the parts promise each other. Read it before you change code you do not know. Steps are in the [playbooks](playbooks/), reasons in [DECISIONS](DECISIONS.md). Paths begin at the root, unless a row says otherwise.

## Parts

| Path | What |
| --- | --- |
| `niilbongo/engine/Kit.h` | **The** data model: `Sound` (a layer), `PadFx`, `Pad`, `Kit`, their tables of fields, host parameters, saved chunks |
| `niilbongo/engine/Drums.h` | `Drums`: queue of hits, voices, groove clock, effects, buses, master; `saveState()`, `loadState()`, `renderPad()` |
| `niilbongo/engine/Voice.h` | One layer's sound, all models. `Dsp.h` shared math, `Chip.h` the game chip |
| `niilbongo/engine/Bronze.h`, `Hit.h`, `Hits.h` | Cymbals with their list `kBronzes[]`; the parts of cinematic hits; their recipes |
| `niilbongo/engine/Made.h` | Sounds worked out once when their kit comes in. Made by `Machines.h`, `Robots.h`, `Tribe.h`, `Hides.h`, `Throat.h`, `Choir.h`, `Making.h`, `choir/` |
| `niilbongo/engine/Groove.h`, `BrushPlay.h` | Reads a groove from its text; Flair, drummers' hands, rolls; the brushes |
| `niilbongo/engine/Factory.h`, `KitSwitch.h`, `Tracks.h`, `KitFile.h` | Reads a factory kit; brings a kit in, and the two orders of kits; eight mixer tracks; the user's files |
| `niilbongo/engine/Reverb.h`, `Hall.h`, root `engine/Effects.h` | `Kit::room` 1, 2 and 0: today's room, the cinematic kits' hall, the reverb up to 1.0.12. Today's sound needs the root's `engine/` too: `Reverb.h` its `Effects.h`, `Dsp.h` and `Hit.h` its `Simd.h` |
| `niilbongo/ui/DrumPanel.cpp` | The whole window. `Stickers.h` the pads' shapes and type sizes |
| Root `ui/` | The window system: `PlatformWin.cpp` (GDI+), `PlatformMac.mm` with `MacGdi.h` (AppKit under the same calls), the typeface. Shared with TapparSAW |
| `niilbongo/fl/`, `vst3/`, `app/` | Thin wrappers: FL's SDK, Steinberg's SDK, the Windows app |
| `niilbongo/tests/` | EngineTest, StickerTest, and pretend hosts: `FakeHost.cpp` (FL), `Vst3Host.cpp`, `MacHost.mm`, `AppDevices.cpp` |
| `niilbongo/tools/` | What makes kits, grooves, hits and the reel. `audit/` measures |
| `niilbongo/dev/`, `dev/`, `installer/` | Build scripts, comparisons, random runs; notes and Linux tools; the installers |

`niilbongo/engine/` (namespace `nb`) is header only and knows no plugin type, so tests and tools build without an SDK.

## What a project holds, and what it only names

This decides whose songs a change reaches.

| Held as values: a project keeps its own | Named by number: your change reaches old projects |
| --- | --- |
| Every field of all 64 pads and their layers, the master section, four FX states, trims | Grooves (text in `Grooves.h`), hits (`FactoryHits.h`), cymbals (`kBronzes[]`), made sounds, what each model and noise does |

So a changed pad in `kits.py` is heard only when the kit is picked again; a changed recipe in `Hits.h` is heard everywhere.

## From a note to the output

1. The wrapper calls `tapNote()`, the window `tap()`: into a queue of 256 without a lock, played at the start of the next `render()`.
2. The groove's clock adds its strokes, led by the song or by its own Play button.
3. `trigger()` picks the layers by velocity (`inRange()`) and starts up to 32 voices. When all are taken the quietest gives way; a cinematic hit counts as loud until it has been heard (`Voice::owed`, on pads with `rules` 2, and always for made hits).
4. In blocks of up to 64 samples: voices of a pad, the pad's chain (punch, grit, filter, EQ), level and pan, then its output pair, and its sends to reverb and echo.
5. The main pair gets reverb and echo, then `Strip` (compressor, glue, tape, AGGRO) and the limiter. The 16 other pairs get dry pads, delayed as long as the limiter takes, so all stay in time.
6. A setting that changes under a sound goes over within 5 ms: `Way` for a pad, the same for the master.

## Threads

| Thread | May |
| --- | --- |
| The host's audio thread | `render()`: no allocation. It takes `Drums::edit` and waits at most 0.3 ms for it, then gives silence; 2 s while the host makes a file (`offline`) |
| The window's | Everything else; it holds `edit` for microseconds |
| Up to eight, short-lived | `makeSounds()` works out made sounds, before their kit comes in |
| Any | `tap()`, `tapNote()`, single values by `set()` and `setByHost()` |

A kit whose made sounds are missing, asked for on a thread that must not wait, comes in later from the window's thread (`LateKit`).

## Kits, two orders

A kit's number is its place in `kits.py`. The window shows them by `kitAt()` (drums, percussion, cinematic); hosts count by `hostKitAt()`: the 23 kits of 1.0.15 in their old order, then the rest by number. The VST3's list ends after those 23.

## Host parameters

By position: 16 of the master, 6 for each of 64 pads, Aggro (400), FX (401), six Touch knobs (402), five tunings (408), Key (413). FL uses these numbers. **In VST3 the kit list has ID 401, so from FX on the ID is one higher** (`vid()`, `pid()`): Key is 414.

## Saved state

`saveState()` writes: the kit ("NBGO", each list with its count, so lists may grow at the end); then at fixed places `GRV1` groove, `AGR1` AGGRO, `GRC1` speed, swing and feel, `FLR1` Flair, `FXS1`, `TCH1`, `TUN1`, `AGT1`, `RVB1` room, `PLC1`, `END1`, `KEY2`. The wrapper adds its own last 8 bytes: `NOT1` in FL, `LST1` in VST3. A kit file holds the kit, `FXS1` to `RVB1` and `KEY2`.

The user's files are in `Documents/NiilBongo`: `Kits/*.niilbongo`; `Sounds/*.niilpad`, a kit whose first pad is the sound; `Shared/*.niilkits`, a category in one file. As text a kit begins with `NIILBONGO:`, a pad with `NIILPAD:`. Look, size and the app's choices are settings of the system (`platform::setting()`).

Marks by which an old project plays as it did:

| Mark | What hangs on it |
| --- | --- |
| `RVB1` (`Kit::room`, `Kit::even`) | Without it the reverb, low end and limiter of 1.0.12, and the old sound at 96 kHz |
| `PadFx::rules` 0, 1, 2 | 0: Tune moves only the notes. Under 2: a big hit may be thrown out before it is heard |
| `Sound::begins` | -1: the layer's Attack was never turned, and it sounds as before 1.0.15 |
| `PLC1` bits 1, 2, 4, 8 | `places`: hits beside their pad; `leans`: drummers' hands; `multi`: eight tracks; without the 8, grooves as before 1.4.0 (`before14`) |
| `END1` (`Drums::ends`) | Without it a note's end ends every hit of its pad |
| `Flair::on` 1 instead of 2 | Flair's rules up to 1.0.14 |
| `NOT1` bits 1, 2, 4 in FL | Notes five octaves down play too; velocities read right; the channel's knobs are followed |

## Generated files: never edit by hand

| File | Written by | From |
| --- | --- | --- |
| `niilbongo/engine/FactoryKits.h` | `python3 niilbongo/tools/kits.py` | `levels.txt`, `soundcheck.txt`, `tomtrims.txt`, `fxtrims.txt`, `aggrotrims.txt`, and `hits.py` |
| `niilbongo/engine/Grooves.h` | `python3 niilbongo/tools/grooves.py` | `cinema.py`, `chipgrooves.py`, `brushes.py`, `rolls.py`, `variations.py`, `fills.py`, and the pads of `kits.py` |
| `niilbongo/engine/FactoryHits.h` | `python3 niilbongo/tools/hits.py` | `hit_levels.txt`, the structs in `Hits.h` |
| `RobotNumbers.h`, `TribeNumbers.h` | `voicecode.py` | Pictures that are not in the repository: **they cannot be made again here** |
| `ui/FontData.h`, `niilbongo/ui/Wordmark.h`, `niilbongo/installer/*.png` | `tools/font_113.py`, `wordmark_nb.py`, `niilbongo/installer/pictures.py` | Fonts |
| `docs/NiilBongo Users Guide.pdf` | Export of the online guide | [release](playbooks/release.md#the-users-guide) |

The first three take two seconds together and write the committed files again byte for byte (tried 2026-12-31). A diff you did not expect means an input has changed.
