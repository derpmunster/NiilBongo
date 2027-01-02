# Make a drum kit anew

Read this to work on one of the 17 drum kits for 1.7.0, as Trance was done. Levels, FX states and pads in general: [kits.md](kits.md). Delete this page's permission with 1.7.0's release: then the kits are frozen.

The owner's decision: [D31](../DECISIONS.md). One kit at a time, kick, snare, clap and hats first, and nothing into the code before the owner has picked it.

1. **Measure** the kit's sounds against five or more freely licensed recordings of each sound of the genre: pitch and its fall, length, and the balance of the bands from 40 Hz to 16 kHz over time. Look for twins in the other drum kits. A sample the owner sends is a direction only: it never gets into the repository or on a page.
2. **Fit** the layers of today's models to what the good ones share, two or three versions that differ clearly in character. If no model gets there, propose a new one.
3. **A private listening page:** old and new, alone and in a groove, dry and then with bass and chords, equally loud (loudness measured under 16 kHz, or hiss skews it). Look in `Grooves.h` that the groove plays the sound that is judged, alone on its beat, and that the files differ. One pick and a note for each sound. Two or three rounds are normal; close each with what the owner said, in the owner's words.
4. **Into the code:** the pads in `kits.py`. What the owner heard is a level too: put it into `HEARD`, which goes over `levels.txt`, and don't run `level.cpp` on those pads. A pad's volume ends at 12 dB: what needs more gets it in the layers' Level (the engine test catches it).
5. **Its grooves:** does the new snare get played? Changing a groove is allowed in these kits ([grooves](grooves.md#change-a-released-groove)).
6. **Check:** `fxlevel` (the four states within 0.5 dB), `aggrotrim.py --kit`, `same.sh` and `old.sh` (only this kit may differ), `soak.sh every`, `duel.sh` for the load, all of the engine test. The kit's groove hash, and the kit's number in the block "what a project from before has dealt", change in EngineTest.
7. **Credits:** makers of the recordings measured go into `niilbongo/CREDITS.md`. The ÄfÄX stacks for the kit need a listen: list them for the owner.
