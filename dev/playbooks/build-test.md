# Build and test

Read this to build, to choose the tests for a change, or to read GitHub's build. Real builds are GitHub's (Microsoft's compiler, a universal Mac build). On Linux the plugins are cross-compiled with zig and run under Wine and GNUstep. All commands from the repository's root.

## Without SDK, Wine or screen

| Command | What | Good |
| --- | --- | --- |
| The first one in `CLAUDE.md` | The start of the engine test: every pad sounds, kits save and load, tracks, the hash of each released kit's grooves | "0 failed"; under a minute on a free core |
| `g++ -std=c++17 -O2 -w niilbongo/tests/EngineTest.cpp -lpthread -o /tmp/nbet && /tmp/nbet` | All of it | "0 failed", exit code 0. 510 checks. 7 minutes on GitHub's Windows, 11 on its Mac, 19 to 23 on two busy cores |
| `g++ -std=c++17 -O2 -w niilbongo/tests/StickerTest.cpp -o /tmp/nbst && /tmp/nbst` | Every factory pad's name whole on its sticker | "PASS stickers: every factory name whole", seconds |
| `bash niilbongo/dev/habits.sh` | A hand on every knob, button and text of the window | "0 failed", 2 minutes |
| `bash niilbongo/dev/soak.sh 3000 1 8` | The engine used at random: steps, first seed, runs. A fourth word `checked` adds the compiler's memory checks and is 15 times slower. `soak.sh every`: each groove, pad and knob once | Each seed "0 faults", exit code 0. One run of 200 steps: a minute with compiling |
| `bash niilbongo/dev/same.sh`, `duel.sh`, `old.sh` | [measure.md](measure.md) | "0 differ" |

Don't count failures with `grep -c FAIL`: it ends with exit code 1 when all is well.

## The plugins, under Wine

Once in a workspace, as root (names from Ubuntu may differ; not run on 2026-12-31, the tools were missing there):

```sh
pip install ziglang --break-system-packages
apt install wine xvfb imagemagick gnustep-devel gobjc++
cmake -S . -B build                    # both SDKs into third_party/. Only that: a whole CMake build is for Windows and the Mac
bash dev/buildval.sh                   # Steinberg's validator and what the VST3 stand-in host needs
```

| Command | What |
| --- | --- |
| `bash niilbongo/dev-build.sh fl vst app` | Builds into `/tmp/b`; any of the three words, or none for all. It prints errors and warnings only: silence is good. **An old plugin stays when a build fails**, so look at the files' times |
| `bash niilbongo/dev-test.sh "0 1 2"` | The FL stand-in host in the three looks; pictures `/tmp/b/nb<look>_*.png` |
| `bash niilbongo/dev-test.sh "0 1 2" all` | The same, then stickers, the engine natively and under Wine, the VST3 host, the validator, the app and its devices, what the window opens beside itself, the Mac's window. The native engine test runs twice, so allow twice its time |
| `bash niilbongo/dev/paint.sh` | The window drawn in parts against drawn whole. `SIDES=win` or `SIDES=mac` for one side, `every` for each place once |
| `bash niilbongo/dev/monkey.sh 3000 1 8 flmonkey` | The window (`monkey`), the FL plugin (`flmonkey`) or the VST3 (`vstmonkey`) used at random, with memory checks. A fifth word `two`: notes from another thread. Needs the SDKs, but no Wine |
| `bash niilbongo/dev/realhosts.sh` | The VST3 in Carla and pluginval; fetches both once |
| `bash niilbongo/dev/unrun.sh` | Which code neither the engine test nor the random runs reached; needs clang |

**Read all of `dev-test.sh`'s output.** Its exit code is 0 even when tests failed. Each section must end with its "0 failed", the validator with its result. `dev/w.sh` stops a program after 200 seconds, and then the line is just missing: expect that of the engine under Wine, which needs minutes. GitHub's Windows runs it whole.

The app's tests and Steinberg's validator run **only here**, not on GitHub.

## Which ones

| Change | At least |
| --- | --- |
| A tool's input (kits, grooves, hits) | The quick start of the engine test at once, the whole one before you push |
| `niilbongo/engine/` | The whole engine test, [measure.md](measure.md), `soak.sh` |
| `niilbongo/ui/`, root `ui/` | [window.md](window.md#check) |
| A wrapper | [hosts.md](hosts.md) |
| A release | All of it |

## GitHub

Every push builds and tests Windows and Mac, makes zips, reel and installers, and puts the VST3 into pluginval, unless the last commit's message has `[skip ci]`. In the message `[pictures]` adds pictures of the window and the installers' pages, `[video]` the videos. By hand:

```sh
gh api "repos/derpmunster/NiilBongo/actions/runs?head_sha=$(git rev-parse HEAD)" --jq '.workflow_runs[0].id'
bash dev/ci.sh <run id>                       # waits up to nine minutes, then says how each step stands, with the errors of failed jobs. Run it again if the run isn't over
gh api -X POST repos/derpmunster/NiilBongo/actions/workflows/build.yml/dispatches -f ref=main -f 'inputs[look]=windows'
gh api -X POST repos/derpmunster/NiilBongo/actions/runs/<run id>/rerun-failed-jobs
python3 dev/logpics.py <job id> <folder>      # pictures out of a job's log
```

- **A look** runs one check in place of everything else, in minutes. What it finds never counts as failed, so read its log: `windows` and `mac` the window test; `walls` and `mac-walls` a wall behind every piece of memory; `read` Microsoft's reading of the code; `hosts` and `mac-hosts` the last published version in pluginval, ten seeds.
- Its tests: engine, stickers, the files open, the FL plugin in a stand-in host, the window; on Windows the VST3 in one too.
- A new push to a branch **cancels** the check build of the one before.
- `mac-silicon` and `setup-mac-silicon` may find no free machine. The run then reads "failure" though no test failed. Start the failed jobs again.
- A cloud workspace cannot download artifacts: the installers' pages come through the log, the window's pictures through the draft "NiilBongo window pictures" that `[pictures]` makes. Never publish that one.
- **To change the build:** the head of `.github/workflows/build.yml` says what each job does. A new test needs `add_test` in `niilbongo/CMakeLists.txt` with a name that contains `niilbongo`, or GitHub passes it over (`ctest -R niilbongo`), and a line in `dev-test.sh`. A new `.cpp` of the window or a wrapper goes into that CMake file, `dev-build.sh` and the scripts that compile the window themselves (`grep -rl "ui/DrumPanel" niilbongo`).

**Nothing is installed or tested on the owner's PC.** The installers' tests install and remove for real: they run on GitHub's machines only.

## A complete answer or change also covers

- Which tests ran, with their counts, and which could not run here.
- Both systems and both processors; `mac-silicon` looked at by itself.
- For documentation: `python3 dev/check_docs.py` and `[skip ci]`; for anything else no `[skip ci]` in the last commit of the push, or nothing is built.
