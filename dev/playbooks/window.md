# The window

Read this to change controls, layout, colors, texts, menus or the user's files. `niilbongo/ui/DrumPanel.cpp` is the whole window for all versions, 1040 x 708 units at 100 %, up to 300 %. The root's `ui/Platform*` under it are shared with TapparSAW ([carry-over.md](carry-over.md)).

## The look: the sheet

The owner's choice (2026-12-22). A new control follows these rules, or they change for every page.

- **One idea:** the pads are stickers from one printed sheet; a kind of drum has its shape and inks (`Stickers.h`, `familyOf()`). Hockey is structure only: scoreboard, rink lines. **No club's or group's mark, slogan or logo**, anywhere.
- **Colors** only from the roles of `Skin` and the four inks. The accent is a value someone set or what is chosen; `lamp` is a live signal. Three looks: Classic 0, Light 1, Dark 2. Words 4.5 to 1 on every ground.
- **Type:** five sizes in `type::`. `fit()` cuts with an ellipsis; `type::width` times `type::kSpare` is what a line needs.
- **Layout:** header, the pad's display, groups under a hairline with a title and one quiet note, the groove's row, a hint of two lines.
- Simple beats clever: no control for its own sake.

## A new control

1. `layout()` places buttons (`btn[]`) and knobs (`grid()`); `shown()` says on which page.
2. What it turns: `Target`. A host parameter goes out by `beginEdit()`, `edit()`, `endEdit()`; anything else ends with `host.stateChanged()`, after the change.
3. Its words for the line at the bottom: `kSoundHints`, `kPadHints`, `kMasterHints`, `kTouchHints`, `kTuneHints` or the list in the hint's function; US English, two lines at most, and what it does when it does nothing here.
4. A model may give knobs names of their own (`kChipKnobs`, `kHitOwnKnobs`, `kMadeKnobs`).
5. Undo needs no call: the window makes a step of every change to the kit once it has stood still, but none while a knob is held or a typing box is open. It sees only what `image()` collects, so new saved data of a kit goes in there. `between()` names the step.
6. What a reopened window should know belongs into `Left`.

## Typing a value

- Ctrl and a click, or "Type a value" in the right-click menu: `typeValue()`, `startTyping()`, `endTyping()`. Switches and fields with steps (`field(c).steps`: models, Key, lists) refuse it.
- The box is the system's and has the keys until it closes; then the host gets them back (`giveBack()`; FakeHost checks it). Enter or a click in the window takes the text, Escape or the loss of the keys drops it.
- `readTyped()` reads what `valueText()` writes: a new unit needs both. What it cannot read beeps.
- `typeCtl` is a place in `ctls`, which `layout()` fills anew and not in the order seen: velocity and curves come last. Find a control by `of` and `field`.

## Rules, each from a fault

| Rule | Why |
| --- | --- |
| Menus, messages, dialogs, drags by `popup()`, `message()`, `askOpen()`, `dragFile()`, never `win->` | They wait, and the host may close the window meanwhile. `wait()` drops what was going on then |
| Every event of the system goes through `event()` | It catches what is thrown; a mistake in the window must not end the host |
| What moves by itself is noted in the tick, never while drawing; who draws something else sets `kUnknown` | Else a knob keeps an old look |
| Draw only inside the box you check with `inDamage()`; ask by `hurt()` | The window draws only what changed |
| Text into a name by `setName()`, path to text by `textOf()` | Names have 23 and 31 bytes; half a letter ended the host on Windows |
| Saving into the library by `settle()`, writing by `writeFile()` | Never a user's file replaced without asking, never half a file |
| The computer's keys go back to the host after typing | The space bar is the host's |
| The wheel adds up parts of a step | Touchpads send small ones |
| Change something under `Drums::edit`, call the host after it | It may save at that moment |

Objective-C classes need a name for each plugin: `TAPPARSAW_VIEW` keeps its name because the file is shared.

## Check

| After a change to | Run | Expect |
| --- | --- | --- |
| anything here | `bash niilbongo/dev/habits.sh` (no screen, 2 minutes) | "0 failed" |
| menus, files, Undo | `bash niilbongo/dev/monkey.sh 3000 1 8` | exit code 0. A fault prints its seed and its last steps |
| drawing | `bash niilbongo/dev/paint.sh`, and `paint.sh every` | "all the same" |
| controls | `bash niilbongo/dev-test.sh "0 1 2"`, then with `all` | "0 failed" in each section; look at `/tmp/b/nb*.png` |
| shapes, names | StickerTest | "PASS" |
| what the system opens | A look at real Windows and Mac: `windows`, `mac` ([build-test.md](build-test.md#github)) | read the log |

A picture after a list of actions: `bash niilbongo/dev/shots.sh 0 kit 13 shot afro` writes `/tmp/b/v_afro.png`; the head of `Shots.cpp` has all words.

The tests click by `padAt`, `tabAt` and `knobAt`: move them with the controls, never loosen a check. The videos cut the wordmark, the pads, FX and AGGRO out of the window by `MARK`, `PADS` and `KNOBS` in `niilbongo/tools/reel/video.py`: when one moves, so must these. `guidepics.py` clicks on places too.

Wine is not Windows: button numbers, the clipboard, a screen of 1024 x 768, freed memory. GNUstep is not a Mac: typing, dragging, trackpads.

## A complete answer or change also covers

- FL, VST3 and app (no outputs there); three looks; 100, 150 and 300 %; Windows and Mac.
- Drag, wheel, double click, Ctrl and a click to type, right click, Undo and Redo.
- An empty pad, a user's kit, a cinematic hit, a cymbal, a chip; a control that does nothing there says so.
- The song moving it; two windows open; the window closed and opened.
- The guide's text and pictures; release notes; a shared file for TapparSAW.
