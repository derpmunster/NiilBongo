// 1.6.0 (Eetu: "low register elvish choir voices from Jousimies"): short words of a language that nobody speaks, sung low by a choir of men. The singers
// are those of Jousimies 1.2.0, the author's other synth: the files in choir/ are its own, unchanged but for one line (a fix belongs there first), and this file asks
// them for one word. Folds, lungs, tongues and lips are worked out, no recording is in there.
#pragma once
#pragma push_macro("small")
#pragma push_macro("near")
#pragma push_macro("far")
#undef small
#undef near
#undef far
#include "choir/VoicesChoir.h"
#pragma pop_macro("far")
#pragma pop_macro("near")
#pragma pop_macro("small")
#include <cmath>
#include <memory>
#include <vector>
#include "Making.h"

namespace nb::making {

class Choir {
public:
    static constexpr int kSounds = 7;
    static Two make(int sound) {
        namespace J = jousimies::dsp; struct Word { int chant; float length, effort; int crowd; float notes[3]; }; // chant: its number in choir/Chants.h; notes: MIDI, sung at once, 0 for none
        static constexpr Word words[kSounds] = {{85, .5f, .66f, 16, {38, 50}}, {86, .5f, .62f, 16, {36, 48}}, {91, .5f, .66f, 16, {38, 50}}, {49, .55f, .64f, 16, {38, 50}}, {54, .55f, .62f, 16, {36, 48}}, {57, .55f, .64f, 16, {38, 45, 50}}, {71, .9f, .6f, 16, {38, 50}}}; // Rahk, Korr, Rökk, Torrak, Murrok, Raskor, Louhkan
        const Word& w = words[sound]; J::VoicesParams p; p.asChoir = p.chants = true; p.quality = 2; p.singers = 6; p.section = w.crowd; p.voiceType = 1; p.chantLength = w.length; p.effort = w.effort; p.human = .42f; p.stage = .8f; p.breath = .2f; p.vibratoCents = 0; p.shades = 1; p.notes = 0;
        std::vector<std::unique_ptr<J::ChoirNote>> men; std::vector<float> keys; for (float key : w.notes) if (key > 0) { const int i = (int)men.size(); men.push_back(std::make_unique<J::ChoirNote>()); keys.push_back(key); J::ChoirNote& m = *men.back(); m.prepare(48000, sound * 3 + i); m.hardReset(); J::ChantCall c; c.chant = w.chant; c.length = w.length; c.force = .9f; c.singer = p.voiceType; c.place = i; m.start(true, c); ++p.notes; }
        auto stage = std::make_unique<J::ChoirStage>(); stage->prepare(48000); stage->reset(); auto bus = std::make_unique<J::ChoirBus>(); constexpr int kBlock = J::kControlBlock; Two y; int still = 0;
        for (int b = 0; b < 48000 * 4 / kBlock && still < 9600 / kBlock; ++b) { float l[kBlock] = {}, r[kBlock] = {}; bus->begin(); bool sings = false; for (size_t i = 0; i < men.size(); ++i) if (!men[i]->isOver()) { men[i]->render(p, keys[i], 1, .9f, 0, 0, false, 1, 1, l, r, *bus, kBlock); sings = true; }
            if (stage->sounds(*bus)) stage->process(*bus, 1, l, r, kBlock); for (int i = 0; i < kBlock; ++i) { y.l.push_back(l[i]); y.r.push_back(r[i]); } still = sings ? 0 : still + 1; } // the stage goes on ringing for a fifth of a second
        y.each([](Row& x) { x = high(std::move(x), 30); }); double a = 1e-9, b = 1e-9; for (double x : y.l) a += x * x; for (double x : y.r) b += x * x;
        const double lean = std::pow(b / a, .25); for (double& x : y.l) x *= lean; for (double& x : y.r) x /= lean; return y; } // the men stand where they stand, and yet neither side is the louder one
};

} // namespace nb::making
