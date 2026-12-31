# The wrappers: FL Studio, VST3, the app

Read this before you touch `niilbongo/fl/`, `vst3/`, `app/`, or how notes and automation reach the engine. The pretend hosts in `niilbongo/tests/` speak as the real ones do. **When a real host surprises you, teach it to them first:** every fault that reached people in FL Studio had passed because FakeHost made the plugin's mistake.

## For all three

- Notes go in by `tapNote()`, which also takes a pan, a fine pitch and how much of a run-up is over; ends by `releaseNote()`. A groove goes by `transport()` with the song, or by its own Play.
- What the host moves goes through `setByHost()`, what a hand turns through `set()`. Undo leaves alone what the song moves.
- A whole kit comes in by `switchKit()` or `loadState()`. On a thread that must not wait, by `LateKit::ask()`, and `due()` on the window's thread.
- **No host is called while `Drums::edit` is held:** it may save at that moment and need the lock. Two laws in `flmonkey.cpp` and `vstmonkey.cpp` watch it.
- The host's Stop ends the groove on Play too (owner, 2026-12-28). A soft `flush(true)` lets the sound die within a tenth of a second; while a file is made it is cut at once.
- The plugin must go on without notes: a groove on Play, a click on a pad. Hence `FPF_CantSmartDisable` in FL and an endless tail in the VST3.

## FL Studio

`niilbongo/fl/NiilBongo_FL.cpp`. The owner plays this one, FL Studio 2026.2 when it was last tried.

| The number | What it is |
| --- | --- |
| `InitLevels.Pitch` | The note itself, 100 a semitone, from C0 (MIDI 0) |
| `FinalLevels.Pitch` | From C5, and it moves with the channel's pitch |
| `InitLevels.Vol` | A level on FL's curve, not the velocity: 1 at 100, 2.05 at 128. `velocityOf()` turns it back |
| `TNoteParams.Vol`, to the piano roll | A float from 0 to 1, whatever the C++ header says (int). As an int every note came in silent |
| `InitLevels.FCut` | A note's Mod X, -1 to 1: how far inside its run-up a made sound begins |
| Knob values | 0 to 65,536 (`kScale`). Never answer FL's question 50 (finer numbers) without reading 2^30 |

- **A pad's mixer track** counts from the channel's own: `GetInsBuffer(o)`, only inside `Gen_Render`. `GetMixBuffer` gives the channel's own back. `tellTracks()` tells FL which tracks are in use, `hasTrack()` whether there is one.
- FL does not turn a plugin's sound by the channel's knobs: `Knobs`, `listen()` and `turnKnobs()` follow them. A knob at rest changes no sample.
- `Voice_Kill` is called outside our lock: FL calls it back.
- Kits are FL's presets, in the hosts' order. A program change goes to the NiilBongo last opened, focused or played (`gActive`).
- The state's last 8 bytes are `NOT1` and bits; what all wrappers share goes before them.
- FL gives its presets, Undo and projects through the same `SaveRestoreState`.

**Check:** `bash niilbongo/dev-test.sh "0 1 2"`; `bash niilbongo/dev/monkey.sh 3000 1 8 flmonkey two`; on a Mac `MacHost.mm` (GitHub). What only the real program shows goes on the hand test's list in [STATUS](../STATUS.md#the-hand-test-open-since-160).

## VST3

`niilbongo/vst3/NiilBongo_VST3.cpp`.

- `kUID` never changes. **From FX on a parameter's ID is one higher than its number**, because the kit list has 401: always through `vid()` and `pid()`.
- The kit list holds 23 kits for good. A host may send a program after it opened a project (Cubase does): `justOpened()` keeps the project's kit. The state's last 8 bytes, `LST1`, say what the list shows.
- What `process()` reads of the song must be asked for in `initialize()` (`processContextRequirements`). Vst3Host leaves out what was not asked for.
- Automation is read point by point (`Line`), a moving knob every 64 samples; a kit comes first, then the FX state, then the knobs. A loop may turn round inside a block.
- 17 stereo outputs; a pad plays on its own once the host has switched that one on. An own window menu and edits need `beginEdit()` and `endEdit()`.
- The same change may come from two threads at once, by `process()` and `setParamNormalized()`.

**Check:** `bash niilbongo/dev-test.sh "0" all` (stand-in host and Steinberg's validator), `bash niilbongo/dev/realhosts.sh`, `bash niilbongo/dev/monkey.sh 3000 1 8 vstmonkey two`.

## The app

`niilbongo/app/Standalone.cpp`, Windows only. It keeps its kit in `%APPDATA%\NiilBongo` and saves every ten seconds when something changed. It tries every two seconds for an output or a keyboard that went away. Its one output takes all pads. The computer's keys play pads.

**Check:** AppSmoke and AppDevices, both in `dev-test.sh "0" all` and nowhere else.

## A complete answer or change also covers

- The same case in all three wrappers, or why it is only one's.
- Playing, stopped, exporting, the song looping; blocks of odd length; another sample rate.
- Projects from before (`lowNotes`, `oldStrengths`, `deafToKnobs`, `LST1`), saved again.
- Several NiilBongos in one project; the window closed.
- The behavior taught to the pretend host with a test, and a line for the owner's hand test.
