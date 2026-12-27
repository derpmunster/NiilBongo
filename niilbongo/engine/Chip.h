// 1.4.0: the sound chip of an old game console, for the Chip model and the Chip noise. What makes it sound like one, all of it public knowledge about such chips:
// waves of 32 steps with 16 heights, a volume of 16 steps, a pitch that a game could only change once a frame (60 times a second), chords played as a
// quick run of single notes, and noise that is a shift register read at one of 16 speeds, either its long run or a short loop with a pitch of its own.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace nb {

// Spread picks the way the pitch goes and Char the wave. Both are knobs from 0 to 1 in a saved kit, so these two lists can never grow
enum ChipWay { ChipSlide, ChipRise, ChipOctave, ChipFifth, ChipMajor, ChipMinor, ChipClimb, ChipTumble, ChipTwo, ChipSiren, ChipDice, kChipWays };
inline const char* const kChipWayNames[kChipWays] = {"Slide", "Rise", "Octave", "Fifth", "Major", "Minor", "Climb", "Tumble", "Two notes", "Siren", "Dice"};
enum ChipWave { ChipThin, ChipHollow, ChipSquare, ChipTriangle, kChipWaves };
inline const char* const kChipWaveNames[kChipWaves] = {"Thin pulse", "Pulse", "Square", "Triangle"};
inline int chipWay(float spread) { return std::clamp((int)std::lround(spread * (kChipWays - 1)), 0, kChipWays - 1); }
inline int chipWave(float chr) { return std::clamp((int)std::lround(chr * (kChipWaves - 1)), 0, kChipWaves - 1); }
inline int chipFrames(float speed) { return std::max(1, (int)std::lround(std::exp2(3.6f * (1 - std::clamp(speed, 0.f, 1.f))))); } // how many frames a note of a run lasts, 12 to 1
constexpr float kChipFrame = 1 / 60.f;

// The volume: 15 even steps down to nothing, over the whole of its length
inline float chipVolume(float since, float length) { return since >= length ? 0.f : std::ceil(15 * (1 - std::max(since, 0.f) / length)) / 15; }

// How many semitones over Tune the sound is in a frame. slide and slideTime: Pitch and Pitch time
inline float chipPitch(int way, int frame, int each, float slide, float slideTime, uint32_t seed) {
    const float left = std::exp(-frame * kChipFrame / std::max(slideTime, .001f)); const int n = frame / each;
    static constexpr int climb[] = {0, 4, 7, 12, 16, 19, 24}, major[] = {0, 4, 7}, minor[] = {0, 3, 7}, scale[] = {0, 3, 5, 7, 10};
    switch (way) {
        case ChipRise: return slide * (1 - left);
        case ChipOctave: return slide * left + 12.f * (n & 1);
        case ChipFifth: return slide * left + 7.f * (n & 1);
        case ChipMajor: return slide * left + major[n % 3];
        case ChipMinor: return slide * left + minor[n % 3];
        case ChipClimb: return (float)climb[std::min(n, 6)];
        case ChipTumble: return (float)climb[6 - std::min(n, 6)];
        case ChipTwo: return n ? 7.f : 0.f;
        case ChipSiren: return slide * (.5f - .5f * std::cos(6.2831853f * frame / (8.f * each)));
        case ChipDice: { uint32_t x = (seed + n) * 2654435761u; x ^= x >> 15; x *= 2246822519u; x ^= x >> 13; const int note = (int)((x >> 8) / 16777216.f * (slide * 5 / 12 + 1)); return 12.f * (note / 5) + scale[note % 5]; } // up to Pitch, on the notes of a minor pentatonic, so that it is in the song's key too
        default: return slide * left;
    }
}

// One of the four waves, read as its mean over each sample, so that its steps fall between samples without a harsh edge
class ChipOsc {
public:
    void start(int wave) {
        at = 0; float mean = 0; for (int i = 0; i < 32; ++i) mean += h[i] = wave == ChipTriangle ? (i < 16 ? 15 - i : i - 16) / 7.5f - 1 : i < (wave == ChipThin ? 4 : wave == ChipHollow ? 8 : 16) ? 1.f : -1.f;
        sum[0] = 0; for (int i = 0; i < 32; ++i) sum[i + 1] = sum[i] + (h[i] -= mean / 32); if (wave == ChipTriangle) at = 7.5; // from the middle of its way down, not from its top
    }
    float next(float turns) { // turns: of the wave, for one sample
        const double step = std::clamp(turns, 1e-7f, .5f) * 32., to = at + step; const float y = (float)((till(to) - till(at)) / step); at = to >= 32 ? to - 32 : to; return y; }
private:
    double till(double x) const { double whole = 0; if (x >= 32) { x -= 32; whole = sum[32]; } const int i = std::min((int)x, 31); return whole + sum[i] + (x - i) * h[i]; }
    float h[32] = {}; double sum[33] = {}, at = 0;
};

// The noise: 15 bits, and what falls out goes back in mixed with its neighbor (32,767 steps before it repeats) or with the seventh (93 steps: a rough, metallic note)
class ChipNoise {
public:
    void start(bool loop) {
        bits = loop ? 1 : 0x4D35; tap = loop ? 6 : 1; left = 1; middle = 0; if (!loop) return;
        int ones = 0; for (int i = 0; i < 93; ++i) { ones += bits & 1; turn(); } middle = 1 - 2 * ones / 93.f; } // the short loop has more of one than of the other, which would be a thump under it
    static float speed(float tone) { // steps a second at one of the 16 speeds
        static constexpr int cycles[16] = {4068, 2034, 1016, 762, 508, 380, 254, 202, 160, 128, 96, 64, 32, 16, 8, 4}; return 1789773.f / cycles[std::clamp((int)std::lround(tone * 15), 0, 15)]; }
    float next(float steps) { // steps: for one sample
        float y = 0, todo = std::min(steps, 64.f); const float all = todo;
        while (todo > 0) { const float part = std::min(todo, left); y += bits & 1 ? -part : part; todo -= part; left -= part; if (left <= 1e-6f) { turn(); left = 1; } }
        return all > 0 ? y / all - middle : 0.f; }
private:
    void turn() { const uint32_t in = (bits ^ (bits >> tap)) & 1; bits = (bits >> 1) | (in << 14); }
    uint32_t bits = 1; int tap = 1; float left = 1, middle = 0;
};

} // namespace nb
