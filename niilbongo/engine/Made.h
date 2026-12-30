// 1.6.0 (Eetu: "a set of Cyberpunk/Robotic hits"): sounds of a hundred parts, a throat or a machine, that are too much work to be made while they
// play. Each is worked out once, when a kit that has it comes in, away from the audio thread, and is then there for every NiilBongo that is open.
// No recording is among them. HitSound (Hit.h) plays them, faster or slower, like any other part of a cinematic hit.
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <exception>
#include <memory>
#include <mutex>
#include <new>
#include <thread>
#include <vector>
#include "Choir.h"
#include "Dsp.h"
#include "Machines.h"
#include "Robots.h"
#include "Tribe.h"

namespace nb {

struct MadeSound {
    std::vector<int16_t> l, r;                                 // its loudest moment is as loud as a number of 16 bits gets; r is empty where both sides are the same
    float ear[10] = {}, first = 0;                             // what the ear gets of its loudest third of a second, by octaves from 31 Hz up, and how the 32 ms of its blow stand to that: with these a knob can leave it as loud as it was
    float top = 0;                                             // its loudest tenth of a second, 1 being full scale
    int length() const { return (int)l.size(); }
    float level(int from, int count) const { double e = 0; int n = 0; for (int i = std::max(0, from); i < std::min(length(), from + count); i += 4, ++n) e += (double)l[i] * l[i] + (r.empty() ? (double)l[i] * l[i] : (double)r[i] * r[i]); return n ? (float)std::sqrt(e / (2. * n)) / 32767.f : 0.f; } // of a tenth of a second or so: every fourth sample says enough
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
        for (int i = 0; i < length(); i += 960) top = std::max(top, level(i, 4800));
    }
};

class MadeSounds {
public:
    static constexpr int kMost = 256; static constexpr float kRate = 48000;
    static const MadeSound* get(int i) { return i < 0 || i >= kMost ? nullptr : bank().made[i].load(std::memory_order_acquire); } // null until it is made
    // the sounds by their numbers, for good: 0 to 23 the machine hits, 24 to 55 the robots, four sizes of each, 56 to 116 the tribe, and after it the words of the choir
    static constexpr int kMachines = 0, kRobots = 24, kTribe = 56, kChoir = kTribe + making::Tribe::kSounds, kSounds = kChoir + making::Choir::kSounds;
    // those that are still missing, by up to eight threads. Several instances may ask at once: each sound is made by one of them, and all wait for it.
    // It needs up to 100 MB for a moment. Where a computer has no more of that, a sound stays unmade and silent until its kit is picked again: a song must not go down with it
    static void make(const std::vector<int>& which) { try { makeThose(which); } catch (const std::exception&) {} }
private:
    static void makeThose(std::vector<int> which) {
        Bank& b = bank(); std::lock_guard<std::mutex> g(b.making); which.erase(std::remove_if(which.begin(), which.end(), [](int i) { return i < 0 || i >= kSounds || get(i); }), which.end()); if (which.empty()) return;
        std::unique_ptr<making::Robots> robots; std::unique_ptr<making::Tribe> tribe; std::vector<int> voices; const auto needs = [&](int k) { if (std::find(voices.begin(), voices.end(), k) == voices.end()) voices.push_back(k); }; constexpr int others = making::Robots::kPeople; // the tribe's people are counted after the robots'
        for (int i : which) if (i >= kChoir) continue; else if (i >= kTribe) { if (!tribe) tribe = std::make_unique<making::Tribe>(); making::Tribe::peopleOf(i - kTribe, [&](int k) { needs(others + k); }); } else if (i >= kRobots) { if (!robots) robots = std::make_unique<making::Robots>(); const auto p = making::Robots::peopleOf((i - kRobots) / 4); for (int k = p.first; k < p.first + p.second; ++k) needs(k); }
        shared((int)voices.size(), [&](int i) { const int k = voices[i]; if (k < others) robots->sing(k); else tribe->sing(k - others); }); // first the voices that several sounds have in common
        shared((int)which.size(), [&](int i) { const int k = which[i]; auto s = std::make_unique<MadeSound>(taken(k < kRobots ? making::machineHit(k / 4, k % 4) : k < kTribe ? robots->make((k - kRobots) / 4, k % 4) : k < kChoir ? tribe->make(k - kTribe) : making::Choir::make(k - kChoir))); s->weigh(); b.kept[k] = std::move(s); b.made[k].store(b.kept[k].get(), std::memory_order_release); });
    }
    template <class F> static void shared(int count, F&& job) {
        std::atomic<int> left{count}; std::atomic<bool> failed{false}; const auto work = [&] { for (int i; (i = --left) >= 0;) try { job(i); } catch (const std::exception&) { failed = true; } };
        std::vector<std::thread> others; const int hands = std::min({8, count, std::max(1, (int)std::thread::hardware_concurrency())});
        for (int i = 1; i < hands; ++i) try { others.emplace_back(work); } catch (const std::exception&) { break; } // no thread left: those there are do it
        work(); for (auto& t : others) t.join(); if (failed) throw std::bad_alloc(); }
    static MadeSound taken(const making::Two& y) { // from where it can be heard until it no longer can, in numbers of 16 bits
        const int n = y.size(); const auto loud = [&](int i) { return std::max(std::fabs(y.l[i]), std::fabs(y.r[i])); }; double top = 0; for (int i = 0; i < n; ++i) top = std::max(top, loud(i)); int first = 0, last = n - 1; while (first < last && loud(first) <= .003 * top) ++first; while (last > first && loud(last) <= .003 * top) --last; first = std::max(0, first - 60); last = std::min(n, last + 240); const int m = last - first;
        std::vector<double> l(y.l.begin() + first, y.l.begin() + last), r(y.r.begin() + first, y.r.begin() + last); double most = 1e-9, apart = 0; for (int i = 0; i < m; ++i) { double g = std::min(1., i / 95.); if (i >= m - 1440) { const double c = std::cos(making::kPi / 2 * (i - (m - 1440)) / 1439.); g *= c * c; } l[i] *= g; r[i] *= g; most = std::max({most, std::fabs(l[i]), std::fabs(r[i])}); }
        for (int i = 0; i < m; ++i) apart = std::max(apart, std::fabs(l[i] - r[i]) / most); MadeSound s; const auto whole = [&](const std::vector<double>& x) { std::vector<int16_t> z(m); for (int i = 0; i < m; ++i) z[i] = (int16_t)std::lround(x[i] / most * 32767); return z; }; s.l = whole(l); if (apart >= .002) s.r = whole(r); return s; }
    struct Bank { std::atomic<const MadeSound*> made[kMost] = {}; std::unique_ptr<MadeSound> kept[kMost]; std::mutex making; };
    static Bank& bank() { static Bank b; return b; }
};

} // namespace nb
