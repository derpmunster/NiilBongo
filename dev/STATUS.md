# Status

What is released, open and waiting for the owner. As of 2027-01-01.

## Where things stand

- **Latest release:** `gh api repos/derpmunster/NiilBongo/releases --jq '[.[] | select(.draft == false)][0].tag_name'`. Until the first release from here that is empty, and the latest is **1.6.0 in TapparSAW's repository** (`niilbongo-v1.6.0`, commit 79696a7, published 2026-12-31).
- **Version in the code:** `niilbongo/vst3/Info.plist.in`. The next release is **1.7.0**, iconic drum kits ([D31](DECISIONS.md)); it is under work in the branch `claude/project-thread-9gubjm`: Trance and Pop Rock, the pilot, Jungle and Breakbeat are approved and in; the other kits follow a family at a time. It needs a new number; the release job refuses one that is published, here or in TapparSAW's repository.
- **Not released yet:** `git log --oneline 79696a7..HEAD`. At this writing: new names for grooves 324 and 335, the move here, the release safeguard, documentation.
- **Work goes on in `main`.** The old branch `claude/project-thread-ecg3ys` in TapparSAW's repository rests at 121ff21.
- **GitHub's first build here** (run 52874777697) says "failure". No test failed: one Apple Silicon job (`mac-silicon`) got no machine.
- **Drafts in TapparSAW's repository that stay unpublished:** 1.0.13, 1.2.0, 1.3.0 and "NiilBongo window pictures".
- The website's daily task looks for releases in both repositories.
- Counts of kits, grooves and hits: `kits.py`, `grooves.py` and `hits.py` in `niilbongo/tools/` print them.

## Waits for the owner

| | Question | Recommendation | Blocks |
| --- | --- | --- | --- |
| Q2 | Shall ÄfÄX get stacks for the kits 25 to 30? | Decide it in ÄfÄX's planning | Nothing here |
| Q3 | `LICENSE` names "the TapparSAW author" | "the NiilBongo author" | One line |
| Q4 | The two `READ ME` files in the released zips say 23 kits (15 and 8); there are 31 (17, 8, 6) | Correct them with the next version | The next release |

## The hand test, open since 1.6.0

Only the real FL Studio can show these.

- Exosuit March sent to the piano roll: its first blow is there and on time, nothing sounds twice, and a note's Mod X is called "Mod X (run-up)".
- While a song plays, a controller's Next until Cyberpunk Voices comes in: the song goes on, the kit is there within a second.
- On a voice of Cyberpunk Voices, Stutter at "1 before", played in the piano roll with the note a beat ahead: the voice lands on the beat, at another tempo too.
- An older project with Ten Heartbeats, the only sound that 1.6.0 changed.
- The reel's two videos.
- Older points without a result: a mixer track put between the channel's and a pad's; a one-bar pattern under a two-bar groove; the channel's volume and pan with NiilBongo's own groove; a name with a space in "Save kit as".

What the guide leaves out until somebody has seen it: `niilbongo/dev/guide-next.md`.

## Known faults, not fixed

- Since 1.4.0 Frame Ritual and Distant Bells (Cinematic Acoustic) play struck steel, not the tubular bells intended: `TB` names two pads ([T11](TRAPS.md#tools)). Mending changes newer songs: the owner decides.
- `niilbongo/app/NiilBongo.manifest` still says version 1.0.15.0, and nothing checks it.
- `bash niilbongo/dev/hitlevels.sh <name>` forgets the levels of a hit that is new ([T8](TRAPS.md#tools)).
- `dev-test.sh` ends with exit code 0 when tests failed; `dev/w.sh` and `dev-test.sh` have `HOME=/root` in them.
- The guide and the `READ ME` files do not name the website.
- Nothing compares the VST3 ID and the installers' IDs with their fixed values.
