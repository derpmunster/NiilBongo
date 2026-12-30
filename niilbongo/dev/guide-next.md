# For the user's guide, with the next version

What the online guide does not say yet. It has 1.5.0's list ("New in 1.5.0"), and `docs/NiilBongo Users Guide.pdf` is its export.
Everything here is the same on Windows and on the Mac.

## Left out until somebody has seen it in the real program

- **Smart disable can stay on** (FL Studio). NiilBongo's own groove and a click on a pad sound with it too.
- **The number of a mixer track counts tracks**, so it doesn't follow a track that moves. When you add, delete or move mixer tracks between the channel's own track and a pad's, look at the pads' tracks again. (For the end of "In FL Studio" in "Pads on their own mixer tracks or outputs". To see as well: whether FL Studio 2026.2 keeps the tracks of the VST3 version in place.)
- **A MIDI program change picks a kit in more VST3 hosts.** Some of them send none until a plugin says what its programs are for.

## In the guide, but tried only in the tests here

- The pads' names in a VST3 host's piano roll. REAPER and Waveform are said to show them.
- The app finds a MIDI keyboard again that slept with the computer.

## Ready for the version after 1.5.0 (written 2026-12-30, to be checked against the window when it goes in)

Waits for the owner's word on the two voices kits. Every line is the same in FL Studio, in the VST3 and in the Windows app unless it says otherwise.

- **Cyberpunk Voices, a new cinematic kit.** Six machine hits (Piston Slam, Mech Step, Mag Lock, Rail Shot, Blade Draw, Overload), Pulse Boom and Glitch Burst, and eight robotic voices (Robot Shout, Machine Cry, Implant, Android Gasp, Respirator, Legion, Choir Core, Cyborg Moan), in three or four sizes, two hordes sent through a machine that answer them, and 16 grooves from 56 to 172 BPM. It is made in D. Blade Draw, Pulse Boom and all the voices but Respirator follow Key together; the other hits are noise and stay as they are.
- **Tribal Voices, a new cinematic kit.** Tribal toms, shaman drums, a giant drum, logs and sticks, feathers and rustic horns; hordes, and four short cries (Ha and Hey by one man, Ho and Hey by a whole tribe); four gasps, four gaspy moans, one short battle grunt by a tribe, seven short words sung by a low Elvish choir (Rahk, Korr, Rokk, Torrak, Murrok, Raskor, Louhkan), eight battle cries and eight bellows. One hit is one breath or one cry. 16 grooves from 56 to 144 BPM, in which the choir sings a word where a phrase ends, now and then. The horns and the choir are in D and follow Key; everything else stays as it is.
- **Stutter, a knob for the sounds of both voices kits.** It chops a sound up in time with the song. To the left the sound gets stuck first, for half a beat, 1 or 2 beats, and then comes out right on the beat. To the right it plays, and then breaks up for half a beat, 1 or 2 beats. In the middle it is off. You find it on **Quick**, where other hits have Swell, and on **Sound**. Ten pads of Cyberpunk Voices have it already: nine whose names end with Stutter, and Android Gasp Broken. A note with a stutter before the sound starts the stutter: put it as many beats early as the knob says. In NiilBongo's own grooves that is done for you.
- **The voices kits take a moment the first time.** NiilBongo works their sounds out when the kit comes in; no recording is stored. That takes a second or two on a slow computer, less on others, and only the first time after a start; the line at the bottom of the window says "One moment: making the sounds of Cyberpunk Voices." The kit before it plays on until they are ready, also when a controller's Next button brings the kit in.
- **A run-up before the blow.** A machine runs up to its blow: a motor before a step, a charge before a shot. In a groove the run-up begins early, so that the blow lands on the beat. A pad you play and a note in the piano roll start with the run-up, so the blow comes a little after the note: move the note forward, or turn the pad's **Tightness** to the right and the sound starts at its blow.
- **To piano roll (FL Studio).** When a groove's first beat has such a blow, its note stands at the start of the pattern and leaves out what would have come before it. FL shows that as the note's **Mod X (run-up)**: in the middle the whole run-up plays, all the way to the right none of it. You can set it for any note of these sounds.
- **Their knobs.** Tune, Decay and Drive as on any hit. **Impact** is the blow, **Weight** the low end, **Tail** what follows: short to the left, and to the right it rings on in a room. A shorter Decay keeps the blow. **Players** lets up to eight sound together, **Tightness** says how closely they start.
- **For the list of what is new:** the box you type a name or a value in has the window's own colors, and the words stand in its middle. FL Studio's own entries in a knob's right-click menu read right in every language FL Studio runs in.
- **Looks and window size.** To "Until you pick one, the window follows your display's scaling": add "On a 4K screen it is a quarter larger than that."

## Truer words for what the guide of 1.5.0 says (tried sentence by sentence, 2026-12-30)

Every promise of its 50 pages was tried or counted, on all kits, pads and grooves. These sentences were not true, or not of every kit. The first five go with a change in the program, so they wait for the next version too.

- **FX states.** "Mix: the kit as it would sit in a finished song, and dry": add "In the cinematic kits Room and Mix are smaller sizes of their hall, a small one close to the hits and a larger one still behind them, without glue and tape." To "Big: a larger space with longer echoes": "Orchestral, Jazz and Metal have no echo in it."
- **Export every pad as a WAV file.** Nothing to change: since the next version each file is as long as when the pad is dragged out. (Two long risers and two tower bells were cut at 12 to 18 seconds.)
- **Split velocity evenly, and Vel range.** Add: "Two layers get 0 to 63 and 64 to 127. Ranges that you set side by side like that meet, so no stroke falls between them."
- **Automation.** After "What rings already follows Level, Pan, Cutoff and Reverb while they move": "Cutoff is heard once the pad has a filter: pick low, band or high pass on the Pad page first."
- **Kits, the tambourine.** Nothing to change. (In 13 drum kits a few strokes between its shake and its hit were silent. A project that has such a kit keeps it as it was; pick the kit again for the cured one.)
- **Mix, the electronic kits.** "The thirteen electronic kits get no room and no echo at all, but for the few pads named after their echo. The other kits get a trace of a small room, and Orchestral and Metal and Bells a little more of it": fourteen kits (thirteen drum kits and Synthetic), and only Orchestral has more.
- **Kits.** "Bank B holds the extras: more kicks and snares, percussion, and in its last two pads the risers and effects, which no groove plays": "and two last pads that no groove plays, in many kits a riser and an effect".
- **Grooves.** "Seven to sixteen for every kit, nearly all with variations of their own": "seven to twenty for every kit" (Jazz has twenty), and "the grooves of Chiptune and of the cinematic kits stand alone, without variations". "Every groove with a feel also has a Tight version, and every groove has a Loose one": "every groove that has variations".
- **Messages.** The window says "This file is not a NiilBongo kit, category or sound." of a file, and "The clipboard does not hold a NiilBongo kit. Copy the whole text that starts with NIILBONGO: and try again." of a text. The guide quotes "This file is not a NiilBongo kit."
- **Swell** (cinematic hits). "so it is still there with the knob all the way up": add "Only the ticks of the clock and the listeners' drums are too short for it."
