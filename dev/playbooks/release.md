# Release, and what goes with it

Read this to prepare a version, or to update the guide or the reel. **A version is built as a release only when the owner asks for it, and only the owner publishes.** The build makes a draft that nobody else sees.

## Steps

1. **Settle what is in it:** `git log 79696a7..HEAD --oneline` (or the last tag), and [STATUS](../STATUS.md).
2. **The version number**, by hand, in ten lines. `niilbongo/vst3/Info.plist.in` (two) is the master copy; then `niilbongo/vst3/NiilBongo_VST3.cpp` (`DEF_CLASS2`), `niilbongo/app/NiilBongo.rc` (four, two with commas), `niilbongo/ui/DrumPanel.cpp` (the main menu), `niilbongo/app/NiilBongo.manifest` (forgotten since 1.0.15), and `FOR` in `niilbongo/dev/reel.sh` with the reel. `python3 dev/check_docs.py` compares all but the manifest and the two lines with commas; `zips.sh` stops at the window, the VST3 and one line of the `.rc` only.
3. **The reel**, new for every version, [below](#the-reel-and-its-videos).
4. **Texts:** `niilbongo/dev/release-notes.md`: news in place of the line `@NEWS@`, and the version after "New since" (`@V@` becomes the new one). Both `READ ME` files in `niilbongo/dist/` (their count of kits is wrong since 1.1.0). `CREDITS.md`. The [guide](#the-users-guide) and its PDF.
5. **Test here**, all of [build-test.md](build-test.md), reading the whole log, and push once without `[skip ci]`. Old projects: [measure.md](measure.md).
6. **The owner hears the reel, as its two videos,** and says yes. Nothing is released before that.
7. **Build the draft** when the owner has asked for it:

```sh
gh api -X POST repos/derpmunster/NiilBongo/actions/workflows/build.yml/dispatches -f ref=main -f 'inputs[release]=true'
bash dev/ci.sh <run id>                                   # waits nine minutes at most: run it again
gh api repos/derpmunster/NiilBongo/releases --jq '.[] | select(.tag_name=="niilbongo-v<version>") | .assets[] | [.id, .name] | @tsv'
gh api repos/derpmunster/NiilBongo/releases/assets/<id> -H 'Accept: application/octet-stream' > <name>
```

   No draft comes out when zips, reel, video, an installer or pluginval fails, when a file is missing, while `@NEWS@` stands, or when that version is published, here or in TapparSAW's repository. A second build of a draft replaces its files and notes.
8. **Look at `mac-silicon` and `setup-mac-silicon` yourself:** the draft does not wait for them. If a machine was missing, start the failed jobs again. The website's updater took only releases whose run ended well (note of 2026-12-24).
9. **Check the draft:** eight files, whole; the plugins out of the zip in the pretend hosts here; pictures of both videos.
10. **The owner tests in FL Studio** with a private list (the owner has it), whose first section is new for each version: the points in [STATUS](../STATUS.md#the-hand-test-open-since-160) and what is new. No VST3 steps. A draft sent back is built again under the same number.
11. **The owner publishes.** Then: STATUS; what is released now is frozen, so its hash stands in EngineTest; the first release from here makes the line for TapparSAW's repository in `installer/last.sh` needless.

A fault after publishing: a new number. A published version is never built again.

## The eight files

`NiilBongo-<version>-Windows-Setup.exe`, `-Mac.pkg`, `-Windows.zip`, `-Mac.zip`, `-Groove-reel.mp3`, `-Groove-reel-timings.txt`, `-Groove-reel.mp4` and `-Short.mp4`. The zips hold the same plugin files as the installers, the MIDI grooves, guide, licenses and a `READ ME`.

**People are sent to https://eetusalin.fi/projects/niilbongo/, never to GitHub** (owner, 2026-12-29): in the guide, release notes, zips, installers, window and videos. Direct downloads are fine; the videos stay on GitHub's releases because of the site's size limit.

## The reel and its videos

Agents make it by script, the owner approves it (owner, 2026-12-31).

1. `niilbongo/tools/reel/reel.txt`: a new list. Its head explains every line and flag and the owner's rules; its lines with `> ` say what is new, so they must be true of this version. `# short:` names the examples of the upright video by their number, under a minute with 3 seconds of end card.
2. `FOR` in `niilbongo/dev/reel.sh`: a release build stops while it is an older version's, others only warn.
3. `bash niilbongo/dev/reel.sh <folder>` makes the MP3 and the timings (g++, numpy, ffmpeg). The videos:

```sh
STARTS=$PWD/starts.txt bash niilbongo/dev/reel.sh reel
bash niilbongo/dev/video.sh reel starts.txt video         # Wine, Xvfb, ffmpeg, zig, numpy, Pillow. Or a push with [video] in its message
```

Owner's rules: no Orchestral; dry final mixes; Room, Big and AGGRO only at the end where they are shown; the FX states and AGGRO apart; percussion never louder than drums; one groove from each cinematic kit; at most one crash in an electronic example; nothing that another example resembles.

## The user's guide

Its source is a private online document (the owner has it); `docs/NiilBongo Users Guide.pdf` is exported from it as A4 and ships in both zips and installers. Never change the PDF by other means. Without access to the document, write the text into `niilbongo/dev/guide-next.md` and say so in your report.

- The newest version's news stands second. When the next one comes it moves under "Earlier versions", the last section, as heading 3.
- `guide-next.md` keeps what waits, also what nobody has seen in the real program yet; empty it into the guide.
- Pictures: `python3 niilbongo/dev/guidepics.py <folder>`, after `bash niilbongo/dev-build.sh fl` (its head names another script). Fourteen: the window (The window at a glance), the stickers (Pads and banks), AGGRO, the Sound, Touch and Flair pages, the three looks, Chiptune, the six cinematic kits. Each is a figure with a caption; AGGRO 600 px wide, the three pages 556, the others as wide as the column. The installers' pages come out of a job's log: `dev/logpics.py`.
- Every promise is tried against the program; counts too.

## The installers

[installer/README.md](../../installer/README.md) says what each script does; NiilBongo's own part is `niilbongo/installer/`. Their scripts are shared with TapparSAW. **Never run their tests on the owner's PC:** they install and remove for real. They update from the last published version, which `installer/last.sh` fetches. Nothing is signed.

## A complete answer or change also covers

- The owner's three yeses: to build, to the reel, and the publishing itself.
- A project of the last release opened in the new one, and an update over the last installer.
- Promises in README, release notes, guide and website text checked against the code; counts that agree.
- `mac-silicon`, `setup-mac-silicon`; the website; ÄfÄX, when kits are new.
