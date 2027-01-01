# Measure: the same sound, the load

Read this after a change to `niilbongo/engine/`, or to answer "is it heavier", "does it still sound the same". The tags must be there first: the `git fetch` line in [CLAUDE.md](../../CLAUDE.md).

## After a change that nobody may hear

```sh
bash niilbongo/dev/duel.sh niilbongo-v1.6.0          # every kit's main grooves on both engines, and the load of each
bash niilbongo/dev/duel.sh niilbongo-v1.6.0 arm      # the same samples on newer Macs' processors? Needs zig and qemu-aarch64-static
bash niilbongo/dev/same.sh niilbongo-v1.6.0          # every pad of the kits 0 to 22, three grooves each, FX states
bash niilbongo/dev/old.sh niilbongo-v1.6.0           # projects written by that version, opened and played by both
```

Each ends with a line "... 0 differ" and prints what differs. On two busy cores `duel.sh`, `same.sh` and `old.sh` took one, one and three and a half minutes (2026-12-31: 426 grooves, 1,785 and 11,322 sounds, 0 differ from 1.6.0). All build into a temporary folder and change nothing. Compare with `HEAD` too while you work: `duel.sh` without a tag does that.

`old.sh` should say 0 against any published version; for one up to 1.0.13 it leaves the grooves out. **Only a tag from before 1.0.13, as `niilbongo-v1.0.11`, tests the old reverb:** later versions write projects with today's. `same.sh` compares the factory's kits, so against older versions it also shows what was changed in the kits on purpose (against 1.0.15 the kits 11, 20, 21 and 22).

### What they cannot see

| Tool | Looks at | Not at |
| --- | --- | --- |
| `old.sh` | Six projects of each kit 0 to 22: as made, FX and AGGRO, master, pads, layers and host knobs turned at random; pads at 48 and some at 96 kHz; a long session; the project's groove | The kits 23 to 30, Flair, Stutter, Players and the curves, turned Character and Tuning groups, notes' pan |
| `same.sh` | Factory kits 0 to 22 as both versions make them, 48 kHz | The kits 23 to 30, today's drummers' hands |
| `duel.sh` | About one second of each main groove of every kit that has some, FX and AGGRO mixed | Pads no groove plays early, Tech DnB (no grooves of its own) |
| All three | The engine | The wrappers, the window, FL's bits after `NOT1` |

So for a cinematic kit, Chiptune, Tech DnB or a made sound, let `old.sh` look at them too, in a copy that you throw away:

```sh
git worktree add /tmp/nball HEAD && cd /tmp/nball       # with your change committed
sed -i 's/kKits = 23, kKinds/kKits = kNumFactoryKits, kKinds/' niilbongo/dev/old.cpp
bash niilbongo/dev/old.sh niilbongo-v1.6.0              # a tag that has all of today's kits
cd - && git worktree remove --force /tmp/nball
```

And listen to the engine test: it holds the length, loudness and brightness of every made sound, and the level of every hit.

A difference in the last digits only: the order of operations in a loop has changed. Put it back, or use `plus()`, `less()` and `minus()` of `Dsp.h`, which round as the processors of newer Macs do.

## When a sound shall change

It is switched by a mark that old projects lack ([ARCHITECTURE](../ARCHITECTURE.md#saved-state)). Then `old.sh` says 0, and `same.sh` and `duel.sh` show exactly the sounds you meant. A fault that every ear would call one may be cured for everyone: say so in the release notes, and list what moves.

## Benches that judge, not compare

No pass or fail: numbers to read, before and after. The head of each file has its command.

| Question | In `niilbongo/tools/audit/` |
| --- | --- |
| Everything at once, 40 minutes | `bash niilbongo/dev/audit.sh <folder>` runs the grooves, kits, mix and layering ones |
| Do grooves play like drummers of the style? | `groovedump.cpp` with `grooveaudit.py`; `genrerules.py`; `balance.cpp` for left and right |
| Is a kit even, do pads mask each other? | `kitaudit.cpp` with `kitaudit.py`; `note.py` for note against noise |
| How does it sit in a mix, how wet is it? | `mixaudit.cpp` with `mixreport.py`; `space.cpp`, `tilt.cpp`, `layering.cpp` |
| Cymbals, brushes | `cymbals.cpp`, `splash.py`, `crashweight.cpp`; `brushes.cpp` |

A hit against a recording: `niilbongo/dev/measure.py`. Which pad is on which track of a multitrack kit: `niilbongo/tools/tracks.cpp`.

## Load

- `duel.sh` ends with the share of a core for both versions, from one run. Compare only such pairs, on a quiet machine; a longer look: `duel.sh <tag> 4` (seconds a groove), then sample rate and block.
- A kit's grooves took 0.8 to 2.2 % of a core at 1.0.15; the kits with voices take about 3 %. What crackles is the dearest single block: two cymbals at one moment, or the first beat of a groove of big hits, 80 % of a block of 64 samples at worst (1.6.0).
- What made it light, for whoever changes a loop: what a knob comes to is worked out only when it moves; reverb, echo and pads rest once they are silent; values go four at a time (`F4`).
- `FlushDenormals` stands at the top of `render()`: fading tails had made some kits three times slower.

## A complete answer or change also covers

- What was compared: tag, kits, machine; and what that cannot show.
- Every difference by name, with a reason; the kits 23 to 30.
- Load as an average and as the worst block; silence too.
- Newer Macs (`duel.sh ... arm`) after work on loops; 44.1, 96 and 192 kHz after work on noise, filters or decays (`Voice::fit()`).
