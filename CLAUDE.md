# NiilBongo

A free drum and percussion synth: a native FL Studio plugin and a VST3 for Windows and macOS, and a standalone Windows app. C++17, no JUCE. The owner (GitHub `derpmunster`, timezone Europe/Helsinki) uses FL Studio on Windows with the native FL version.

**Read the first sections of `dev/HANDOFF.md` before you start**: how to build, test and release here, what the coming version has so far, and what is open. Work goes on in `main`.

This repository was split from TapparSAW's on 2026-12-31, after 1.6.0, with its whole history: commit numbers in the notes are valid here. Releases up to 1.6.0 are in TapparSAW's repository, as is the old branch `claude/project-thread-ecg3ys`. Nothing new goes there.

## Where things are
- `niilbongo/` the synth: `engine/` (namespace `nb`, no plugin types), `ui/` its window, `fl/`, `vst3/` and `app/` thin wrappers, `tests/`, `dev/` build scripts and benches, `tools/` what makes the kits, grooves and reel, `installer/` its name, IDs and pictures.
- `ui/` the platform layer under the window (`Platform*`, `MacGdi.h`) and the typeface. `installer/` the installer scripts. `fetch_sdk.cmake`. All three began as TapparSAW's.
- `engine/` nine headers of TapparSAW's: `Effects.h`, the reverb of kits from before 1.0.13, and what it includes. Older projects need it: never change how it sounds.
- `dev/` the handoff and the tools for building and testing on Linux.
- `docs/NiilBongo Users Guide.pdf` is exported from the online guide, see the handoff.

## Rules that must hold
- Its IDs never change: the VST3 ID `0xFDD78CC9,0xD999436C,0xAACBF327,0x4BAAEF2D`, and the installers' IDs, by which Windows and macOS know an installed version: Windows `{06D01360-4432-4D6D-90C4-E30E733BA475}`, Mac `com.niilbongo.pkg`.
- Kit, groove and pad numbers, models, the fields of a layer and a pad, and host parameters are only ever appended to, and an existing model or groove keeps its sound: old projects must play as they did.
- It ships no recordings: every sound is synthesized. No brand or drum machine names anywhere in it. Code that ships must have a free license.
- **Fixes to shared code are carried over by hand.** `ui/Platform*`, `ui/MacGdi.h`, `ui/Fonts.h`, `installer/` and `fetch_sdk.cmake` have counterparts in TapparSAW. Keep a change there in a commit of its own, and tell the owner that the other repository may need it too. The paths are the same, so `git format-patch` and `git am -3` carry it over. `TAPPARSAW_VIEW` keeps its name for that reason.
- `third_party/flsdk/` and `third_party/vst3sdk/` are fetched and stay out of the repository.
- Every new feature goes into the user's guide, for both Windows and Mac. Text for users is in US English.
- **The website is where people go** (the owner's rule since 2026-12-29): the guide, release notes, readmes in the zips, installers, the window and the reels send people to https://eetusalin.fi/projects/niilbongo/, not to GitHub. Links that download a file straight away are fine.
- Simple beats clever: professional, easy to use, no bloat. Keep CPU and memory low.
- The repository is public: keep secrets and personal details out of it.
- A release is eight files made by GitHub: the installers `NiilBongo-<version>-Windows-Setup.exe` and `NiilBongo-<version>-Mac.pkg`, `NiilBongo-<version>-Windows.zip` and `-Mac.zip` with the same files, the version's groove reel with its timings, and the reel as a video with an upright short of it. The build makes a draft with the tag `niilbongo-v<version>`; the owner publishes it.
- Commit as `derpmunster <44649858+derpmunster@users.noreply.github.com>`. Every push builds and tests Windows and Mac; add `[skip ci]` for notes, docs and unfinished work.

## Quick checks
```
g++ -std=c++17 -O2 -w niilbongo/tests/EngineTest.cpp -lpthread -o /tmp/nbet && /tmp/nbet | grep -c FAIL     # the engine, from the repository root
bash niilbongo/dev-build.sh fl vst app            # Windows builds on Linux, into /tmp/b (tools: see the handoff)
bash niilbongo/dev-test.sh "0 1 2" all            # everything that can be tested on Linux
bash niilbongo/dev/old.sh niilbongo-v1.6.0        # do older projects still sound the same? (needs the old tags: see the handoff)
```
