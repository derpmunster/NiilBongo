// 1.6.0 (Eetu: "a set of Cyberpunk/Robotic hits"): sounds of a hundred parts, a throat or a machine, that are too much work to be made while they
// play. Each is worked out once, when a kit that has it comes in, away from the audio thread, and is then there for every NiilBongo that is open.
// No recording is among them. HitSound (Hit.h) plays them, faster or slower, like any other part of a cinematic hit.
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
#include "Dsp.h"

namespace nb {

struct MadeSound {
    std::vector<int16_t> l, r;                                 // its loudest moment is as loud as a number of 16 bits gets; r is empty where both sides are the same
    float ear[10] = {}, first = 0;                             // what the ear gets of its loudest third of a second, by octaves from 31 Hz up, and how the 32 ms of its blow stand to that: with these a knob can leave it as loud as it was
    int length() const { return (int)l.size(); }
    static float octave(int i) { return 31.25f * (float)(1 << i); }
    void weigh() {
        constexpr int n = 4096, hop = n / 2, few = 7; const Fft& fft = Fft::of(n); const int count = std::max(1, (length() + hop - 1) / hop); std::vector<std::array<float, 10>> all(count); std::vector<float> re(n), im(n);
        const auto look = [&](int from, int size, bool faded, std::array<float, 10>& e) { // both sides at once, as the two halves of a complex number
            for (int i = 0; i < n; ++i) { const int at = from + i; const float w = i < size && at < length() ? faded ? 1.1547f * (.5f - .5f * std::cos(kTau * i / n)) : 1.f : 0.f; re[i] = w > 0 ? w * l[at] / 32767.f : 0.f; im[i] = r.empty() ? re[i] : w > 0 ? w * r[at] / 32767.f : 0.f; }
            fft.inverse(re.data(), im.data()); e = {}; for (int i = 1; i < n; ++i) { const float hz = 48000.f * std::min(i, n - i) / n; if (hz < 20) continue; e[std::clamp((int)std::lround(std::log2(hz / 31.25f)), 0, 9)] += re[i] * re[i] + im[i] * im[i]; }
            for (int i = 0; i < 10; ++i) { const float f = octave(i), x = f * f / (38 * 38.f), low = x / (1 + x); e[i] *= low * low * std::pow(10.f, .4f / (1 + (1500 / f) * (1500 / f))); } };
        for (int i = 0; i < count; ++i) look(i * hop, n, true, all[i]); float most = -1; int best = 0; const auto sum = [](const std::array<float, 10>& e) { float a = 0; for (float x : e) a += x; return a; };
        for (int i = 0; i < count; ++i) { float a = 0; for (int k = i; k < std::min(count, i + few); ++k) a += sum(all[k]); if (a > most) most = a, best = i; }
        for (int k = best; k < std::min(count, best + few); ++k) for (int i = 0; i < 10; ++i) ear[i] += all[k][i]; std::array<float, 10> e; for (int i = 0; i < 10; ++i) { look(i * 1536, 1536, false, e); first = std::max(first, sum(e) / std::max(1e-9f, most)); }
    }
};

class MadeSounds {
public:
    static constexpr int kMost = 256; static constexpr float kRate = 48000;
    static const MadeSound* get(int i) { return i < 0 || i >= kMost ? nullptr : bank().made[i].load(std::memory_order_acquire); } // null until it is made
    static void make(std::vector<int> which) { // those that are still missing, by up to four threads. Several instances may ask at once: each sound is made by one of them, and all wait for it
        Bank& b = bank(); std::lock_guard<std::mutex> g(b.making); which.erase(std::remove_if(which.begin(), which.end(), [](int i) { return i < 0 || i >= kMost || get(i); }), which.end()); if (which.empty()) return;
        std::atomic<int> next{0}; const auto work = [&] { for (int i; (i = next++) < (int)which.size();) { auto s = std::make_unique<MadeSound>(); if (!from || !from(which[i], *s) || s->l.empty()) s->l.assign(64, 0); s->weigh(); b.kept[which[i]] = std::move(s); b.made[which[i]].store(b.kept[which[i]].get(), std::memory_order_release); } };
        std::vector<std::thread> others; const int hands = std::min({4, (int)which.size(), std::max(1, (int)std::thread::hardware_concurrency())}); for (int i = 1; i < hands; ++i) others.emplace_back(work); work(); for (auto& t : others) t.join();
    }
    static inline bool (*from)(int, MadeSound&) = nullptr; // who makes them
private:
    struct Bank { std::atomic<const MadeSound*> made[kMost] = {}; std::unique_ptr<MadeSound> kept[kMost]; std::mutex making; };
    static Bank& bank() { static Bank b; return b; }
};

} // namespace nb
