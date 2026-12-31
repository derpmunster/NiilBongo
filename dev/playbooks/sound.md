# Sounds: the engine, models, cymbals, hits, made sounds

Read this before you touch `niilbongo/engine/`, or add a kind of sound. Pads and levels: [kits.md](kits.md). Fields and host parameters: [parameters.md](parameters.md).

**What reaches old songs:** everything here. A model, a cymbal, a hit and a made sound are saved by number, so a change to a released one, or to the code under it, is heard in every project that has it. Either nobody may hear the change ([measure.md](measure.md)), or a mark switches it ([ARCHITECTURE](../ARCHITECTURE.md#saved-state)), or it becomes a new entry at the end.

**The owner hears it before a kit gets it.** Until then `kModelsOffered` and `kNoisesOffered` in `Kit.h` can keep a new model or noise out of the window's knobs.

## Rules for code that makes sound

| Rule | Why | Guard |
| --- | --- | --- |
| No request for memory in `render()`, no strings, no files | The audio thread must not wait | EngineTest and `soak.sh` count them |
| What makes noise, counts samples or adds partials uses `over` and `more` (`Voice::fit()`) | At 96 kHz noise was 3 dB too soft and toms' shells 9 dB too loud | EngineTest's blocks on sample rates |
| What is kept while a knob rests is forgotten in `prepare()` or `clear()` | An old filter sounded on after another sample rate | "after a change of the sample rate ..." |
| What returns early from `Voice::start()` sets all that it reads | It took the hit's before | none |
| A pad's settings go through `Heard` and `Way`, the master's through `Desk` | A step in the wave is a click | EngineTest listens for some |
| What a groove's reading takes from a kit goes into `readFrom()` | Else the groove is not read anew | "another kit under a groove from elsewhere ..." |
| A kit put in by hand needs `makeReady()`, on any thread but the audio's | Hall, hits and made sounds are silent without it | none |
| Loops keep the order of their operations | Other last digits, and `old.sh` finds them | by hand |
| Text to number by `readNumber()`, never `strtof` or `atof` | A Mac's host may have a decimal comma | EngineTest, with such a language where there is one |

Names like `near`, `far`, `small` belong to Windows (`dev/names.py`, run by `dev-build.sh`), `wide` and `Pattern` to the Mac.

## Add a sound model or a noise

1. `Kit.h`: at the end of `enum Model` (or `NoiseMode`), and in `kModelNames`, `kCharNames`, `kSpreadNames` (or `kNoiseModeNames`). A forgotten name is a null pointer, and the compiler is silent.
2. `Voice.h`: `start()` and `render()`. Look at every place that asks for `Chip`, the last one added: what follows Attack, loudness at other rates, Character. `turnAttack()` in `Kit.h` takes every model from Tom on for one that begins at once.
3. `kits.py`: `MODELS` (or `NOISE`), the same place.
4. `DrumPanel.cpp`: `kCharHints`, `kSpreadHints`, the texts of Model or Noise type; names of its own for knobs as `kChipKnobs` has.
5. `Drums.h`: `layerNote()` and `keyShift()` if it rings on a note.
6. EngineTest goes through all models; add a block for what is special.

An older version plays a layer with an unknown model, noise, cymbal or hit silent and says so (`loadKit()`).

## Add a cymbal

One row at the end of `kBronzes[]` in `Bronze.h`; raise `kCymbalsMade` in `Kit.h`, or it does not compile. `kits.py` reads the list and finds it by name. What makes noise a cymbal, and what each number means: the head of `Bronze.h`, `niilbongo/dev/CYMBALS.md`. A pad is levelled by ear (`CYM_LOUD`), not by its peak.

## Add a cinematic hit

Recipes are structs in `Hits.h`, built from the parts in `Hit.h`; their numbers stand in `hits.py`.

1. `hits.py`: `family(...)` after the last one, before the line `HERE = ...`. The order of families is the order of numbers. A new field of a struct must be 0 or "off" for every older hit; all fields on one line of a struct are one declaration, because the script reads them.
2. `python3 niilbongo/tools/hits.py`; raise `kHitsMade` in `Kit.h`, or it does not compile.
3. `DrumPanel.cpp`: a short name at the end of `kHitShort[]` (76 pixels), or it does not compile.
4. **Levels.** `hitlevels.sh` cannot add a hit that is new: it drops its lines. Append them yourself, once (tried):

```sh
g++ -std=c++17 -O2 -w niilbongo/dev/hitlevels.cpp -lpthread -o /tmp/hl
/tmp/hl 32 "Trial Drum" >> niilbongo/tools/hit_levels.txt && python3 niilbongo/tools/hits.py     # every hit whose name begins like that
```

   When the lines are there and its numbers change: `bash niilbongo/dev/hitlevels.sh "Trial Drum"`. **Never without a name:** that measures all hits again and moves released ones by a hair. The same happens when two families begin with the same words.
5. `kits.py`: `hitFamily(...)` in a kit, with the gains; a tonal hit has the role `tone`, a riser `riser` with `group=1` so that Key moves it.
6. A hit that leads up to a blow says so by `beats`; `landSwells()` starts it early.

## Add a made sound

For what is too much work while playing: a voice, a machine. `MadeSounds::make()` works it out when its kit comes in, for every open NiilBongo at once.

1. At the end of the last list (`Choir::kSounds`; a new list goes behind it in `Made.h`), 256 in all (`kMost`). Numbers are for good.
2. A family `'Made'` in `hits.py`, as `tribe()` does: its number, length, `lead` (seconds until its blow). It needs no levels.
3. EngineTest holds length, loudness and brightness of every made sound: add its row to `want`. Compilers may round differently, so the test is not exact.
4. If it is a voice: `isVoice()` in `Groove.h`. Who made the recordings it was measured on goes into `niilbongo/CREDITS.md`.

`RobotNumbers.h` and `TribeNumbers.h` cannot be made again: the pictures they were packed from are not in the repository. The choir's files are Jousimies': mend them there first, then copy; that may change the sounds 117 to 123, which are released.

**Check:** the engine test, all of it; [measure.md](measure.md), with the kits 23 to 30; `soak.sh` with `checked`; the owner's ears.

## A complete answer or change also covers

- Released sounds that share the code: named, and proven the same.
- After work on AGGRO, the master section or a reverb: `aggrotrim.py --check` and `fxlevel.py` ([kits](kits.md#levels)) still find each setting equally loud.
- 44.1, 96 and 192 kHz; Tune, Decay, Tone and every knob from end to end; soft and hard; Character; AGGRO.
- A kit opened in an older version; a kit file and a pad file with the new sound.
- Load: the share of a core and the dearest block; time to make made sounds.
- The window's names and hints, the guide, the pad's picture; sound and credits free of recordings and brands.
