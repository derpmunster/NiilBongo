# Traps

What went wrong before, or would, by how it shows. Search for your symptom. "Tried" means put to the test on 2026-12-31.

## Projects and saved state

**T1. A new host parameter is called Key and turns Key.** `paramField()`, `paramDefault()`, `paramPtr()`, `paramName()` and `formatParam()` in `Kit.h` take everything from `kTuneParam` on as a tuning and hold the number to the last one. The new one needs a line of its own before that in all five. Compiles without a word (tried). [parameters](playbooks/parameters.md#add-a-host-parameter)

**T2. A new layer field is 0 in every saved kit.** Its row in `kSoundFields[]` is missing: the range is 0 to 0, and `loadKit()` holds the value to it. Compiles without a word (tried).

**T3. Tests of old projects fail after a new chunk was added.** `niilbongo/dev/Older.h`, `Desk.h` and many lines in EngineTest cut a state from its end, by `kKeyChunk` (tried: `as1015()` gave a project with today's marks).

**T4. A new pad field in `kits.py` lands in `rules`.** Its list `FX` ends one short of `PadFx`: `rules` (25) is not in it. Add `"rules"` with its default 2 first.

**T5. A changed groove or hit changes people's songs.** They are saved by number. A changed pad in `kits.py` does not: a project holds its pads as values. [ARCHITECTURE](ARCHITECTURE.md#what-a-project-holds-and-what-it-only-names)

**T6. `old.sh` or `same.sh` says that only some kits were compared.** They look at as many kits as the older version has: 23 up to 1.2.0, all 31 against 1.6.0. Until 2027-01-01 they never looked past kit 22. [measure](playbooks/measure.md#what-they-cannot-see)

## Tools

**T7. Every pad's level moves after a level run.** The head of `kits.py` tells you to write the whole output of `level.cpp` into `levels.txt`. Don't: 613 of 789 unchanged pads measured up to 4 dB differently with a later engine. Only changed pads, [so](playbooks/kits.md#levels).

**T8. A new cinematic hit has no levels, or released ones move by a hair.** `hitlevels.sh <name>` replaces lines that are there and drops new ones (tried). Without a name it measures all again. [sound](playbooks/sound.md#add-a-cinematic-hit)

**T9. The sound check or level check never comes to an end.** `soundcheck.cpp` and `level.cpp` have `FactoryKits.h` built in: compile them again after each `kits.py`.

**T10. A groove got another feel, or lost its variations, when it was renamed.** `grooves.py` reads the name: "Funk", "Swing", "Shuffle", "Bossa" and more add feel; "Fill", "Roll" and "Waltz" mean no variations.

**T11. An older kit's groove changes when a kit is added in `cinema.py`.** Two kits used one short name for a pad. The engine test ("every released groove is the one it was") names the kit; `git diff niilbongo/engine/Grooves.h` shows the strokes that moved to another pad; look for that pad's name among the assignments at the top of `cinema.py` and rename **yours**. The old kit's hash stays as it is. **`TB` stands there twice and must stay so:** the second, Fantasy's Tower Bell, wins, and two released grooves of Cinematic Acoustic play by it since 1.4.0 ([STATUS](STATUS.md#known-faults-not-fixed)). `HO` is twice the same number.

**T12. A new kit plays strange fills, or garbage.** `kCinemaFills[]` has no row for it and is read past its end (tried, the compiler's checks show it, no test). A new drum or percussion kit is taken for a cinematic one, because `ofCinema()` says so of every kit from 24 on but Chiptune; `drummerFill()` gives a kit beyond 22 Metal's fills; and code asks `kit < 12 || kit >= 20` for "drum kit". [kits](playbooks/kits.md#add-a-kit)

**T13. All is well, but nothing was tested.** `dev-test.sh` ends with exit code 0 whatever failed; `dev/w.sh` stops a program after 200 seconds, and its line is missing then (the engine test under Wine needs longer); `dev-build.sh` leaves the old plugin when a build fails. Every section must end with "0 failed".

**T14. Pads are silent in a bench or a test, no error.** A kit was put in by hand: call `Drums::makeReady()`. `switchKit()` and `loadState()` do.

**T15. A build passes with yesterday's code.** An old object or program was linked. The scripts delete them first: keep that in a new one.

## Sound

**T16. A swell or a run-up comes late.** It must start earlier, by its beats or its `lead`: `landSwells()` in grooves, `runUpOf()`. What a run-up depends on belongs into `readFrom()`, or the groove is not read anew.

**T17. Two crashes on the one.** The groove or Flair brings its own (866 did at 1.0.14). Look before you add one.

**T18. A click when something is turned.** A step in the wave. A pad's settings go through `Heard` and `Way`, the master's through `Desk`; a new pad setting that is not in `PadFx` must go into `Heard`.

**T19. After another sample rate an old filter sounds on.** Whatever is kept because its knob rested is forgotten in `prepare()` or `clear()`.

**T20. Strokes of a certain strength are silent.** They fell between two layers. Layers that share the strength must meet: `MEET` in `kits.py`, `velocityFrom()` and `velocityUpTo()` in `Kit.h`.

**T21. A setting of a voice comes from the hit before.** What returns early from `Voice::start()` must set all that it reads.

## Hosts

**T22. All tests pass, FL Studio fails:** silent notes, five octaves off, pads on the channel's own track. The pretend host had the plugin's mistake. What FL does beats the C++ header; teach FakeHost first. [hosts](playbooks/hosts.md#fl-studio)

**T23. A host's kit list replaces a project's kit.** Cubase sends a program after opening: `justOpened()` in the VST3.

**T24. The song's tempo does not arrive in a VST3 host.** What `process()` reads must be asked for in `initialize()`.

**T25. A kit falls apart on a Mac with a comma in its numbers.** `strtof` and `atof` go by the host's language. `readNumber()`.

**T26. The host ends while saving or closing.** A name cut inside a letter (`setName()`, `textOf()`), or a menu that waited while the host closed the window (`popup()`, `message()`, `askOpen()`, `dragFile()` of the panel, never `win->`).

## GitHub

**T27. The run says "failure", all tests passed.** No Apple Silicon machine was free. Start only the failed jobs again.

**T28. Only Microsoft's compiler refuses, or only real Windows crashes.** `near`, `far`, `small` are taken (`dev/names.py`); on the Mac `wide` and `Pattern`. A constant used in a lambda without capture must be `static constexpr`. A test's many kits need `/STACK` (`niilbongo/CMakeLists.txt`).

**T29. The download grows by a megabyte.** A source file brought tables that nothing uses: from 1.0 to 1.5.0 every NiilBongo carried TapparSAW's.
