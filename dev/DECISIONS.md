# Decisions

What was decided, why, and what was rejected. Read the entry before you undo something that looks odd. Dates are of December 2026 unless they say otherwise. **Owner** marks the owner's own word; the others were made while building.

A new decision gets the next number at the end and a line in the index. A replaced one stays, with "Superseded by" in its status, here and in the index.

| | Decision | Status |
| --- | --- | --- |
| D1 | A native FL Studio version beside VST3, without JUCE | Holds |
| D2 | Every sound is synthesized | Holds |
| D3 | Pads begin at C5, not on the General MIDI map | Holds |
| D4 | Every kit opens Dry; Mix is a dry mix | Holds |
| D5 | AGGRO changes the sound, not the loudness | Holds |
| D6 | Live kits vary on every stroke, machine kits stay on the grid | Holds |
| D7 | Fills by strict rules (part 2b) | Superseded by D8 |
| D8 | Fills by what real drummers play (part 2c) | Holds |
| D9 | Cymbals are noise shaped by modes (Bronze) | Holds |
| D10 | Atonal hits are noise in character; tonal ones can be tuned | Holds |
| D11 | Drum kits have no Key, but for Chiptune | Holds |
| D12 | Snare rolls are the exception | Holds |
| D13 | Multitrack kits: eight tracks by what a pad is | Holds |
| D14 | The VST3's kit list ends at 23 | Holds |
| D15 | Voices are garnish | Holds |
| D16 | Made sounds are worked out when their kit comes in | Holds |
| D17 | Stop ends NiilBongo's own player too | Holds |
| D18 | The window follows the sheet | Holds |
| D19 | Installers in every release | Holds |
| D20 | Six files in a release | Superseded by D21 |
| D21 | Eight files: the reel also as two videos | Holds |
| D22 | Agents make the reel, the owner approves it | Holds |
| D23 | The website is where people go | Holds |
| D24 | US English in everything people read | Holds |
| D25 | A repository of its own | Holds |
| D26 | The release job refuses a version that is out in the old repository | Holds |
| D27 | Shared code is carried over by hand | Holds |
| D28 | No brand names in grooves | Holds |
| D29 | Looked into and left alone | Holds |
| D30 | Kits from before 1.0.13 keep TapparSAW's reverb | Holds |
| D31 | The 17 drum kits are made anew in 1.7.0, old songs or not | Holds |
| D32 | Trance: what the owner picked | Holds |
| D33 | Pop Rock: what the owner picked | Holds |
| D34 | Jungle and Breakbeat: what the owner picked | Holds |

### D1. A native FL Studio version beside VST3, without JUCE
From the start, as in TapparSAW. FL gives a native plugin its own notes, tracks and piano roll. Thin wrappers keep the engine free of plugin types.
Status: holds.

### D2. Every sound is synthesized
**Owner,** from the start. Recordings are measured and never shipped; their makers stand in `niilbongo/CREDITS.md`.
Status: holds.

### D3. Pads begin at C5, not on the General MIDI map
19 December, after 1.0, which had them from 36: FL's piano roll draws notes at C5 (MIDI 60). The main menu still offers General MIDI drums, and kits saved by 1.0 keep their notes.
Status: holds.

### D4. Every kit opens Dry; Mix is a dry mix
**Owner,** 22 December, after two wetter rounds were turned down. Room and Big are the space settings. Cinematic kits open in their hall.
Status: holds.

### D5. AGGRO changes the sound, not the loudness
**Owner,** 22 December. Each kit has its own trims (`aggrotrim.py`); one curve for all moved single kits by up to 9 dB. They lie on top of a common curve in `Drums.h`, and are saved with the kit (`AGT1`), in projects and kit files. A kit without them has zeros and plays by the common curve alone; one from before 1.0.13 (`Kit::room` 0) also keeps the older curve, `before`. A match that listens to what plays was tried and turned down: it bends the first hit after a silence, and two renders of one song differ.
Status: holds.

### D6. Live kits vary on every stroke, machine kits stay on the grid
**Owner,** 22 December: techno and the monotonic grooves stay standardized. Feel by kit: `KIT_FEEL` in `grooves.py`.
Status: holds.

### D7. Fills by strict rules (part 2b)
21 December. Written after the first fills were "way too fast".
Status: Superseded by D8.

### D8. Fills by what real drummers play (part 2c)
22 December, from measured fills. Supersedes D7. Rules and numbers: `niilbongo/tools/fills.py`, and Flair's in `Groove.h` follow the same.
Status: holds.

### D9. Cymbals are noise shaped by modes (Bronze)
22 and 23 December. Cymbals of modes alone sounded like "a metallic, machine-like drone" to the owner. The old Cymbal model stays for old projects.
Status: holds.

### D10. Atonal hits are noise in character; tonal ones can be tuned
**Owner,** 23 December: tonal sounds get at least half an octave.
Status: holds.

### D11. Drum kits have no Key, but for Chiptune
**Owner,** 26 December: "Most drum kits should still be atonal". Chiptune, 27 December, was asked to be tunable. A pad can be set to Key by hand.
Status: holds.

### D12. Snare rolls are the exception
**Owner,** 25 December: one or two bursts in four bars, as the climax. EngineTest checks it.
Status: holds.

### D13. Multitrack kits: eight tracks by what a pad is
26 December, agreed with ÄfÄX's stacks. Numbers and names stay, because mixers are made for them.
Status: holds.

### D14. The VST3's kit list ends at 23
25 December. A host saves a place in the list as a fraction. Newer kits come by the window; in FL also by its presets, and in FL and the app by program changes, not in the VST3. `kHostKits` also sets the order in `hostKitAt()`, by which FL's presets and the program changes count: another number would move them too.
Status: holds.

### D15. Voices are garnish
**Owner,** 30 December: rare and low. Tribal Voices has no synthetic sounds and no stutter, and voices in every groove; Cyberpunk Voices may chop and stutter, with subtlety.
Status: holds.

### D16. Made sounds are worked out when their kit comes in
30 December. Too much work while playing, and recordings are out (D2). The same sounds serve every open NiilBongo.
Status: holds.

### D17. Stop ends NiilBongo's own player too
**Owner,** 28 December, for all products.
Status: holds.

### D18. The window follows the sheet
**Owner,** 22 December, direction A over "pads on ice": one idea, colors from roles, five type sizes ([window](playbooks/window.md)).
Status: holds.

### D19. Installers in every release
**Owner,** 22 December. A build that cannot make and test both makes no release.
Status: holds.

### D20. Six files in a release
22 December: two installers, two zips, the reel and its timings.
Status: Superseded by D21.

### D21. Eight files: the reel also as two videos
**Owner,** 28 December. Supersedes D20.
Status: holds.

### D22. Agents make the reel, the owner approves it
**Owner,** 31 December, for NiilBongo and TapparSAW. A script and GitHub make it; nothing is released before the yes. A general note that the owner provides the reels does not hold here.
Status: holds.

### D23. The website is where people go
**Owner,** 29 December: materials for users link to eetusalin.fi, not to GitHub; direct downloads are fine. **31 December:** READMEs too, with GitHub links only for building and source code. The reels' MP4s stay on GitHub's releases because of the site's size limit.
Status: holds.

### D24. US English in everything people read
**Owner,** 26 December. IDs and saved keys never change for it.
Status: holds.

### D25. A repository of its own
**Owner,** 31 December, after 1.6.0, with the whole history. The old branch, tags and releases stay in TapparSAW's repository as an archive.
Status: holds.

### D26. The release job refuses a version that is out in the old repository
**Owner,** 31 December (`e435fa6`). After the move this repository knew nothing of 1.6.0 and could have made it a second time.
Status: holds.

### D27. Shared code is carried over by hand
**Owner,** 31 December: each repository has a short Relatives section. No common library, no sync script.
Status: holds.

### D28. No brand names in grooves
**Owner,** 31 December: 324 and 335 of GM Acoustic got new names; numbers and strokes stayed.
Status: holds.

### D29. Looked into and left alone
24 to 30 December. FL's `FHD_SetThreadSafe`: at 2 to 4 % of a core not needed. A faster `tanh`: other last digits. A shelf of finished cymbals: would help dense cinematic blocks, not needed at usual buffers. Engines kept for the same cymbal: tried, helped only sparse grooves. With AGGRO at full a few deep dives and lasers sound up to 5 dB different at 96 kHz. An exported sound ends after 40 seconds.
Status: holds.

### D30. Kits from before 1.0.13 keep TapparSAW's reverb
22 December (`b5bd192`). The owner wanted more air in the reverb; TapparSAW's loses its highs in a third of the time the middle rings, at any Tone. NiilBongo got its own (`Reverb.h`), and older projects keep the old one by `Kit::room` 0, so that they play as they did. That is why the root's `engine/` stays.
Status: holds.

### D31. The 17 drum kits are made anew in 1.7.0, old songs or not
**Owner**, 2027-01-01. Each drum kit shall be iconic for its genre and ready for a song as it opens, in Dry. For that, old songs need not sound the same in these 17 kits (numbers 0 to 11, 20 to 23 and 27): pads, cymbals and grooves may be replaced, pads moved. The owner heard what is lost. What still holds: projects of older versions open without errors; plugin IDs, host parameters, numbers and names of kits stay; the percussion and cinematic kits sound exactly as before, so what they share with a drum kit gets a new one beside it. Nothing goes in before the owner approves it. A project holds its pads, so an older song keeps its old sounds until the kit is picked again; its grooves are read by number, so a changed groove plays anew at once. Rejected: a mark that keeps the old strokes, as `kBefore14`; the owner does not need it here.
The owner's marks: redo House, Trance, Pop Rock, Electro, Jazz, DnB; improve Synthwave, GM Acoustic, Metal, Trap, Techno, Breakbeat, Jungle, Lo-fi, Hip-Hop; keep Chiptune and Tech DnB, which gets one more snare with a longer decay.
Status: holds until 1.7.0 is out; then these kits are frozen like everything else.

### D32. Trance: what the owner picked
**Owner**, 2027-01-01, by ear, from pages with two to four versions each. Kick: near the new one, with a very subtle part (40 %) of the old one's punch. Snare: of middle length, tuned lower than the old one, its hiss held flat and then stopping like a gate; a short, snappy one on Snare 2, which was a second clap. Clap: the bright one, two semitones up. Hats: an even mix of the old and the airy ones, with no ringing metal in them. Six grooves play the snare now: Main, Uplifting, Anthem, Half Break and Desert Storm with the clap, Psy the short one. Rejected: a snare as long as the clap's tail, harder and tighter kicks, hats of the metal model.
Status: holds.

### D33. Pop Rock: what the owner picked
**Owner**, 2027-01-02, by ear, from two pages. Kick: the deep, long one, its beater now heard; the tight one is Kick Tight. Snare: the fat one at 196 Hz; the bright one is Snare 2, the one in a large room Snare Room. Hats: the full ones, with weight below 2 kHz and the stick on the edge. Toms: as before, the stick 9.5 dB louder. Side stick: three times as long, wood and drum. Claps: people's palms, a group and a few. Cymbals, tambourine, shaker, cowbell, stick click and all grooves stay.
Status: holds.

### D34. Jungle and Breakbeat: what the owner picked
**Owner**, 2027-01-02, by ear, from two pages. Jungle: the short kick; the snare "crunchy but more natural sounding, like a very dry short jazz snare", its drier, lower sister on Snare 2, tuned up and driven on Snare Crack; hats with "grit but with a bit more air/higher tune", three semitones up; a short, gritty hand clap. Breakbeat: kick "Mix of Today and Tight", snare "Mix of today and piccolo" without "a snap to the snare that is not fitting" (so no layer of short noise in it), hats half old, half new, natural hand claps. Other pads and all grooves stay. Acoustic snares are natural here: the synthetic one is Tech DnB's.
Status: holds.
