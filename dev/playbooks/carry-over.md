# Shared code: carry a fix to or from a relative

Read this when you mended something another product also has, or bring in a fix from one. Code is shared **by copy**, and fixes are carried by hand (owner, 2026-12-31).

| Shared with TapparSAW, same paths | On 2026-12-31 |
| --- | --- |
| `ui/Fonts.h`, `ui/FontData.h`, `fetch_sdk.cmake`, `installer/windows/`, `installer/mac/`, `dev/buildval.sh`, `tools/font_113.py` | The same |
| `ui/Platform.h`, `ui/MacGdi.h`, `installer/last.sh`, `installer/README.md`, `dev/w.sh`, `dev/names.py`, `dev/buildvst.sh`, `dev/ci.sh`, `dev/logpics.py` | Small differences |
| `ui/PlatformWin.cpp`, `ui/PlatformMac.mm` | Really diverged, 88 and 117 lines. There `PanelGone` and lines for its Browser; here dropping files out of the window |
| Root `engine/`, nine headers | An old copy, kept on purpose for kits from before 1.0.13. **Never sync it** |

| Others | What is shared |
| --- | --- |
| Jousimies | `niilbongo/engine/choir/` is thirteen files of its 1.2.0, unchanged but for `swingsNow` in `VoicesChoir.h` (GCC could not read the original). Mend them there, copy them here; released choir words (made sounds 117 to 123) may change |
| Vaskikas | Its `Bronze.h` is ours with the parts of `Dsp.h` it needs: the same code, statement for statement, in another namespace, with `Four` for `F4` and three of our cymbals (Clash pair, Endless air, Soft roll; compared 2026-12-31). A fix fits there nearly as it is. Cymbals are released in both: a change of sound needs a switch or the owner's yes there too. The figures of timpani and bass drum behind its hits come from here |
| ÄfÄX | Its stacks are named after the tracks in `niilbongo/engine/Tracks.h`, so numbers and names stay. Its reel tool compiles this engine and still says that it is in TapparSAW's repository |
| TapparSAW | The drums under its reels are loops rendered from our 1.5.0 and kept there as files, so no change here reaches them |

## Steps

1. Does the other product have the fault? Some code differs on purpose.
2. A change to a shared file is a commit of its own that touches nothing else.

```sh
git format-patch -1 <commit> --stdout > /tmp/fix.patch
git -C <TapparSAW checkout> apply --check /tmp/fix.patch      # says what would not fit; then git am -3 /tmp/fix.patch
diff -r installer <TapparSAW checkout>/installer              # what differs today
```

3. In the two `Platform` files a patch often does not fit: port it by hand. NiilBongo waits for menus in `wait()` of `DrumPanel.cpp`, TapparSAW by `PanelGone` in the platform layer: keep each its own.
4. Run the other product's tests. Work in its repository only if your task includes it; otherwise name the fix, the commit and the products in your report to the owner.

What `TAPPARSAW_VIEW` and other names from TapparSAW mean here: the files are shared, so the names stay.

## A complete answer or change also covers

- Each relative by name: has the fault, does not, or not looked at.
- Whether released sounds move there or here.
- The test that guards the fix, carried along; the other product's own tests.
- The commit in both repositories, and the tables above if two files have parted.
