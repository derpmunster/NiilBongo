# Fields, host parameters, saved state

Read this before you add or change anything a project saves or a host automates. A mistake here damages songs that people have already made.

| | Kept as | May grow |
| --- | --- | --- |
| Fields of a layer (`Sound`), a pad (`PadFx`), the master | Real values, in lists with their count | Layer and pad: at the end. Master: never, the host's numbers follow it |
| Host parameters | By position; automation as a fraction of their range | At the very end |
| Lists inside a field (model, noise, cymbal, hit) | The number itself | At the end |
| Lists behind a host parameter; Char and Spread of a Chip | A fraction of the list | **Never.** Not by one |

**A released parameter keeps its range, kind and default.** Automation holds the fraction, so another range moves it. Defaults fill what is left out: in the factory kits (`kits.py` writes only what differs from its own lists, which must agree with `Kit.h`) and in kits saved before a field existed. No test guards this. `kNumMaster`, `kPads`, `kPadParams` and `kTouch` can never change: everything behind them would move.

## Add a field to a layer

As `stutter` in `baa0933`.

1. `Kit.h`, `struct Sound`: the last member, **with the default that means "as before"**; raise `kCount`; its index as a constant.
2. Its row at the end of `kSoundFields[]`. Without it the value is 0 in every saved kit, and nothing warns you.
3. `kits.py`: its name at the end of `SOUND`, its default at the end of `SOUND_DEF`.
4. What it does: `Voice.h`, or `Hit.h` for hits.
5. `DrumPanel.cpp`: a text at the end of `kSoundHints` and a control, or no control and an empty text.
6. If a groove's reading depends on it: `readFrom()` in `Drums.h`.
7. EngineTest: that it works, that its default changes nothing, that it is saved. `habits.sh`.

**A field of a pad** (`PadFx`) goes the same way: `kPadFields[]`, `kPadHints`, and in `kits.py` the lists `FX` and `FX_DEF`. These end at `character`: put `"rules"` with default 2 in first, or your field writes into `rules`. If old projects shall behave otherwise, do as `rules` does: `loadKit()` sets it when the saved list was shorter.

## Add a host parameter

Tried on 2026-12-31. As Key in 1.1.0.

1. `Kit.h`: its place after the last one, and `kNumParams` one more:

```cpp
constexpr int kNewParam = kTuneParam + kTunes, kNumParams = kNewParam + 1;
```

2. **A line of its own in `paramField()`, `paramDefault()`, `paramPtr()`, `paramName()` and `formatParam()`, before the one that asks `p >= kTuneParam`.** Without it the new parameter is called Key and turns Key, and everything compiles. It needs a `SoundField` and a member of `Kit`.
3. Save it in a chunk of its own, below. The master's list is no place for it.
4. FL and the VST3 take it from `kNumParams`. In the VST3 its ID is its number plus one, by itself (`vid()`).
5. If moving it changes a groove, `readTouched()` and the question at the top of `render()` as for Humanize; and `glides()` in the VST3, so that automation does not write the groove anew every 64 samples.
6. `DrumPanel.cpp`: a control. The Touch page counts from `kTouchParam` (`OfTouch`), and its text comes from `kTouchHints` or `kTuneHints`, which holds the last one for all beyond.
7. Tests that know the end of the list: EngineTest "they are host parameters, after the Touch knobs", Vst3Host "the five tuning knobs (1.0.13) come after them" (it asks that Key's ID is `kNumParams`), FakeHost's loop from `kTuneParam`.

## How a setting of the master reaches the sound

1. `Bus` in `Drums.h` is what reverb, echo and master read of the kit: a member there, filled in `busOf()`. Reverb and echo take it from there.
2. Compressor, glue, tape, AGGRO and volume go on through `Desk`: a float at its end, and its value at the end of `want` in the render. When anything in `want` changes, the old and new settings cross over in 5 ms.
3. `Strip::process()` uses it. Pads on their own outputs never come here: they stay dry.

## Add saved data

`loadState()` reads chunks at fixed distances. So a new one goes **behind `KEY2`**, and the wrapper's last 8 bytes stay the last. Never change, resize or move an older one.

1. `Kit.h`: `put...()` and `get...()` with a tag of four letters, as `putKey()`. `get...()` checks size, tag and range, and leaves the default when there is none: old projects have none.
2. `Drums.h`: write it at the end of `saveState()`; in `loadState()` read it at `KEY2`'s place plus `kKeyChunk`.
3. If it belongs to a kit: also `saveKitAll()` and `loadKitAll()` in `KitFile.h`, and `image()` in `DrumPanel.cpp`. **Undo sees only what `image()` collects:** without it a change of your value is no step.
4. **`Older.h`, `Desk.h` (`parts`) and the lines of EngineTest and FakeHost that cut a state** count from its end by `kKeyChunk`: they must cut your chunk too. Until then `as1014()`, `as1015()` and `as130()` make projects with today's marks (tried).
5. A mark rather than a value ("this project plays the new way") is cheaper as a bit in `PLC1`: 16 is free. Older versions pass over it.

**Check:** the engine test (states cut short, junk), `soak.sh` (saves and opens at random); `old.sh` says 0; FakeHost and Vst3Host by `dev-test.sh`; `bash niilbongo/dev/monkey.sh 3000 1 8 vstmonkey`.

## A complete answer or change also covers

- A project of 1.6.0 in the new version, and a new one in 1.6.0; a kit file and a pad file both ways; kits as text.
- FL, VST3, app; automation while playing; Undo beside automation; typing the value.
- The kit changed: does the value stay with the project or come with the kit?
- Multitrack kits, FX states (each keeps its own master and sends).
- Guide, release notes, [ARCHITECTURE](../ARCHITECTURE.md) for a chunk or a mark.
