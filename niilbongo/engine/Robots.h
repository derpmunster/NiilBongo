// 1.6.0 (Eetu: "a set of Cyberpunk/Robotic hits"): Cyberpunk Voices' eight robots, each at four sizes. A throat (Throat.h) and a machine that speaks with the same mouth,
// then what the machine's electronics do to both. The owner approved the third size of each (Legion: the second), 2026-12-29.
#pragma once
#include "RobotNumbers.h"
#include "Throat.h"

namespace nb::making {

struct Person { Row sound; Sheet mouth; Row loud; }; // 48 kHz; the mouth's colour, a column per frame, and how loud each frame is (logarithms)

class Air { // from 32 to 48 kHz. What lies over 15 kHz is hiss, as loud as what lies just under it and falling on as steeply
public:
    Air() { Draw d(99); std::vector<Cx> a(kSize), h(kSize), b(kSize); for (Cx& v : a) v = d.normal(); const Spectrum& f = Spectrum::of(kSize); f.forward(a.data(), h.data());
        for (int two = 0; two < 2; ++two) { for (int i = 0; i < kSize; ++i) { const double hz = 48000. * std::min(i, kSize - i) / kSize, up = std::sin(kPi / 2 * std::clamp((hz - 14900) / 700, 0., 1.)), g = up * up * std::clamp((22500 - hz) / 2000, 0., 1.); const auto fall = [&](int s) { return g * std::pow(10, std::min(kSlope[s] * (hz / 1000 - 13.5), 0.) / 20); }; b[i] = h[i] * Cx(fall(2 * two), fall(2 * two + 1)); }
            f.back(b.data(), a.data()); for (int s = 0; s < 2; ++s) { Wave& w = treble[2 * two + s]; w.resize(kSize); for (int i = 0; i < kSize; ++i) w[i] = (float)(s ? a[i].imag() : a[i].real()); } }
        double sum = 0; const auto bessel = [](double x) { double s = 1, t = 1; for (int k = 1; k < 30; ++k) { t *= x * x / (4. * k * k); s += t; } return s; }; for (int i = -30; i <= 30; ++i) { const double u = i / 30., x = kPi * i / 3; sum += tap[i + 30] = (i ? std::sin(x) / x : 1) * bessel(5 * std::sqrt(1 - u * u)); } for (double& t : tap) t *= 3 / sum; }
    Row on(const Wave& y, int seed = 0) const {
        const Windows& w = Windows::of(128); Spectra s; w.go(y, s); const int size = (int)y.size(), n = size * 3 / 2, frames = s.re.cols; Row just(frames), under(frames); for (int k = 36; k < 60; ++k) if (k != 47 && k != 48) { Row& to = k > 48 ? just : under; const double g = w.tilt[k] * w.tilt[k] / 11; const float *a = s.re[k], *b = s.im[k]; for (int c = 0; c < frames; ++c) to[c] += g * (a[c] * a[c] + b[c] * b[c]); }
        const Row a = smooth(just, 10), b = smooth(under, 10); Row level(frames), place(frames); for (int c = 0; c < frames; ++c) { level[c] = std::sqrt(1.5 * just[c]); const double fall = std::clamp(10 * std::log10((a[c] + 1e-14) / (b[c] + 1e-14)) / 3.2, kSlope[0], kSlope[3]); int i = 0; while (i < 2 && fall > kSlope[i + 1]) ++i; place[c] = i + (fall - kSlope[i]) / (kSlope[i + 1] - kSlope[i]); }
        Row x(n); for (int m = 0; m < n; ++m) { double v = 0; for (int j = std::max(0, (2 * m - 28) / 3), end = std::min(size - 1, (2 * m + 30) / 3); j <= end; ++j) v += y[j] * tap[2 * m - 3 * j + 30]; const int c = std::min(m / 48, frames - 1), e = std::min(c + 1, frames - 1); const double f = (m % 48) / 48., g = level[c] + (level[e] - level[c]) * f, u = place[c] + (place[e] - place[c]) * f; const int k = std::min((int)u, 2), i = (m + seed * 7919) & (kSize - 1); x[m] = v + g * (treble[k][i] * (1 - (u - k)) + treble[k + 1][i] * (u - k)); }
        return x; }
private:
    static constexpr int kSize = 65536; static constexpr double kSlope[4] = {-8, -4, -2, -.6}; Wave treble[4]; double tap[61];
};

class Robots {
public:
    static constexpr int kPeople = 16, kKinds = 8; // Robot Shout, Machine Cry, Implant, Android Gasp, Respirator, Legion (six people), Choir Core (four mouths), Cyborg Moan
    Robots() { Unpack u(kRobotNumbers, kRobotBytes); for (Numbers& o : numbers) o = u.voice(); }
    static std::pair<int, int> peopleOf(int kind) { static const std::pair<int, int> all[kKinds] = {{0, 1}, {1, 1}, {5, 1}, {3, 1}, {4, 1}, {6, 6}, {12, 4}, {2, 1}}; return all[kind]; } // the first of them, and how many
    void sing(int who) { // before any robot that needs it
        const Numbers& o = numbers[who]; Person& p = people[who]; const int T = o.frames; Sung s; if (o.voice) { s = making::sing(o, true); p.sound = air.on(s.sound); }
        const Sheet l = Picture(kLoudness, T).middle(o.picture[kLoudness]); p.loud.resize(T); for (int t = 0; t < T; ++t) p.loud[t] = std::clamp((double)l[0][t], -9., 0.); const Ear& ear = Ear::get(); Sheet w(kBins, T); w.each([&](float, int k, int t) { const auto g = [](double f) { return std::log(1 + f / 900); }; return (float)(std::clamp(1 + p.loud[t] * 4.342945 / 45, .3, 1.) * along(g(ear.hz[k]), {{g(0), 1}, {g(1500), 1}, {g(6000), .5}, {g(15000), .4}})); });
        p.mouth = Picture(kMouth, T, 1, w).middle(o.picture[kMouth]); if (!o.voice) return; level(s.mouth); for (int t = 0; t < T; ++t) { float m = -1e9f; for (int k = 0; k < kBins; ++k) m = std::max(m, s.mouth[k][t]); for (int k = 0; k < kBins; ++k) p.mouth[k][t] += std::max(s.mouth[k][t], m - 45 / 4.342945f); } }
    Two make(int kind, int size) const { static const double notes[kKinds][4] = {{-7, -3, 0, 4}, {-7, -4, 0, 3}, {-7, -3, 0, 4}, {-6, -4, 0, 2}, {-2, -1, 0, 1}, {-2, 0, 3, 8}, {-7, -4, 0, 3}, {-3, -3, 0, 1}}; // what is left for the machine's note: the pad plays the whole faster or slower besides
        const double k = std::exp2(notes[kind][size] / 12); switch (kind) { case 0: return shout(k); case 1: return cry(k); case 2: return implant(k); case 3: return gasp(k); case 4: return respirator(k); case 5: return legion(k); case 6: return choir(k); default: return moan(k); } }
private:
    using Points = std::initializer_list<std::pair<double, double>>; static constexpr double kRate = 48000, kVoice = 2.5; Air air; Numbers numbers[kPeople]; Person people[kPeople];

    // ---- electronics
    static Row crushed(Row y, int bits, int rate) { const int n = (int)y.size(); const double m = most(y), s = 1 << (bits - 1); Row x(n); for (int i = 0; i < n; ++i) x[i] = nearest(y[std::min((int)((int)((double)i * rate / kRate) * kRate / rate), n - 1)] / m * s) / s * m; return x; }
    static Row ring(Row y, double hz, double mix) { for (size_t i = 0; i < y.size(); ++i) y[i] = y[i] * (1 - mix) + y[i] * std::cos(k2Pi * hz * (double)i / kRate) * mix * 1.4; return y; }
    static Row tube(Row y, double hz, double back, double mix) { const size_t late = (size_t)(kRate / hz); Row z(y.size()); for (size_t i = 0; i < y.size(); ++i) { z[i] = (1 - back) * y[i] + (i >= late ? back * z[i - late] : 0); y[i] = y[i] * (1 - mix) + z[i] * mix * 2; } return y; }
    static Row gate(Row y, double ms, double open, double deep) { for (size_t i = 0; i < y.size(); ++i) { const double at = (double)i / kRate * 1000, t = at - ms * (int)(at / ms), g = std::clamp(std::min(t / 1.5, (ms * open - t) / 2.5), 0., 1.); y[i] *= 1 - deep * (1 - g); } return y; }
    static Row sum(std::initializer_list<std::pair<const Row&, double>> all) { size_t n = 0; for (auto& a : all) n = std::max(n, a.first.size()); Row y(n); for (auto& a : all) for (size_t i = 0; i < a.first.size(); ++i) y[i] += a.second * a.first[i]; return y; }
    static Two done(Row y, double drive) { Row r = y; return done(Two(std::move(y), std::move(r)), drive); }
    static Two done(Two y, double drive) { return finished(std::move(y), drive, .1, 32, 96); }

    static void level(Sheet& e) { // every frame as loud as the next
        const Ear& ear = Ear::get(); Wave s(e.wide); for (int k = 0; k < kBins; ++k) { const float g = (float)ear.bandSum[k], *x = e[k]; for (int t = 0; t < e.cols; ++t) s[t] += g * quickExp(x[t]); } for (float& v : s) v = std::log(v + 1e-12f); for (int k = 0; k < kBins; ++k) { float* x = e[k]; for (int t = 0; t < e.cols; ++t) x[t] -= s[t]; } }
    // a machine that says what the person says: plain pulses at the notes of a line, hiss, and the person's mouth in steps, sharper than it was
    Row machine(const Person& m, double hz, Points tones, Points line, int step, double hiss = .06, double top = .3, double sharp = 1.2, uint32_t seed = 0, double flat = .35) const {
        const Ear& ear = Ear::get(); const Windows& w = Windows::of(640); const int T = m.mouth.cols, n = T * kFrame; Sheet e = m.mouth; level(e); if (step) { const Sheet was = e; e.each([&](float, int k, int t) { return was[k][std::min(t / step * step + step / 2, T - 1)]; }); overTime(e, .7); }
        const Sheet slow = overHeights(e, 12.5, true); e.each([&](float v, int k, int t) { const float a = slow[k][t]; return a + (v - a) * (float)sharp; }); level(e); Row l = smooth(m.loud, 2); double loudest = l[0]; for (double v : l) loudest = std::max(loudest, v); for (double& v : l) v = std::max(v - loudest, -9.) * (1 - flat);
        Row tune(T); for (int t = 0; t < T; ++t) tune[t] = line.size() ? nearest(along(t / (T - 1.), line)) : 0; tune = smooth(tune, 1, false); double all = 0; for (auto& t : tones) all += t.second * t.second; all = std::sqrt(all); Wave y(n);
        for (auto& t : tones) { double p = 0; const double g = t.second / all; for (int a = 0; a < T; ++a) { const double from = tune[a], by = tune[std::min(a + 1, T - 1)] - from; double f = hz * std::exp2((from + t.first) / 12); for (int i = 0; i < kFrame; ++i) { if (by != 0) f = hz * std::exp2((from + by * i / kFrame + t.first) / 12); p += k2Pi * f / kVoiceRate; y[(size_t)a * kFrame + i] += (float)(g * pulse(p, f)); } } }
        Spectra x, h; w.go(y, x); { Draw d(seed); for (float& v : y) v = (float)d.normal(); w.go(y, h); } Sheet deep(kBins, T); Wave high(T, -1e9f); for (int k = 0; k < kBins; ++k) for (int t = 0; t < T; ++t) { e[k][t] = .5f * (e[k][t] + (float)l[t]); high[t] = std::max(high[t], e[k][t]); } deep.each([&](float, int k, int t) { return std::max(e[k][t] - high[t], -9.f); }); const Sheet turn = w.phase(deep);
        for (int k = 0; k < kBins; ++k) { const double a = along(ear.hz[k], {{200, hiss}, {1500, hiss}, {5000, (hiss + top) / 2}, {12000, top}}); const float g = (float)(ear.tilt[k] * std::sqrt(1 - a)), i = (float)(ear.tilt[k] * std::sqrt(a)); for (int t = 0; t < T; ++t) { const float s = quickExp(e[k][t]), c = std::cos(turn[k][t]) * s, d = std::sin(turn[k][t]) * s, u = g * x.re[k][t] + i * h.re[k][t], v = g * x.im[k][t] + i * h.im[k][t]; x.re[k][t] = u * c - v * d; x.im[k][t] = u * d + v * c; } x.re[k][T] = x.im[k][T] = 0; }
        w.back(x, y); edges(y, .004, .05); return air.on(y, (int)seed); }

    // ---- the eight
    Two shout(double k) const { const Row m = machine(people[0], 146.8 * k, {{0, 1}, {-12, .8}, {.08, .5}}, {{0, 0}, {.6, 0}, {.62, -3}, {1, -3}}, 6, .06, .3, 1.4), &v = people[0].sound; return done(sum({{m, 1}, {crushed(ring(m, 73.4 * k, .25), 9, 14000), .4}, {v, .3 * kVoice}, {crushed(high(v, 300), 8, 10000), .22 * kVoice}}), 2); }
    Two cry(double k) const { const Row m = machine(people[1], 220 * k, {{0, 1}, {-.1, .8}, {-11.95, .6}}, {{0, -5}, {.07, 0}, {.72, 0}, {1, -5}}, 5, .1, .4), &v = people[1].sound; return done(sum({{m, .7}, {v, .4 * kVoice}, {crushed(high(v, 400), 7, 9000), .4 * kVoice}}), 2); }
    Two implant(double k) const { const Row m = machine(people[5], 293.7 * k, {{0, 1}, {-12, .5}}, {{0, 0}, {.33, 0}, {.34, 5}, {.66, 5}, {.67, 3}, {1, 3}}, 6, .06, .3, 1.45), &v = people[5].sound; return done(sum({{crushed(band(m, 260, 7600), 10, 18000), .6}, {m, .35}, {v, .25 * kVoice}, {crushed(high(v, 400), 8, 11000), .25 * kVoice}}), 1.8); }
    Two gasp(double k) const { const Row &v = people[3].sound, m = machine(people[3], 110 * k, {{0, 1}, {7.02, .6}}, {}, 5, .2, .6), t = sum({{tube(v, 440 * k, .8, .7), .6}, {tube(v, 659.3 * k, .78, .5), .42}}); return done(sum({{gate(t, 42, .75, .6), 1}, {v, .5 * kVoice}, {m, .2}}), 1.2); }
    Two respirator(double k) const { // a valve before the breath and one after it
        const Row& v = people[4].sound; Row y = sum({{tube(tube(v, 196 * k, .75, .55), 311 * k, .65, .35), 1}, {v, .2 * kVoice}}); const int q = 2400, first = 960; Draw d(1); Row c = band(d.normals(q), 900, 5200); for (int i = 0; i < q; ++i) c[i] *= std::exp(-i / kRate / .004); const double m = most(c), l = most(y); Row x(first + y.size() + q); for (size_t i = 0; i < y.size(); ++i) x[first + i] = y[i] / l; for (int i = 0; i < q; ++i) { x[i] += c[i] / m * .35; x[x.size() - q - 600 + i] += c[i] / m * .3; } return done(std::move(x), 1.4); }
    Two legion(double k) const { // six machines, each with a person in it, from the deepest up
        static const double all[6][3] = {{55, 0, 1}, {82.4, -.6, .8}, {110, .6, .75}, {110, -.3, .7}, {164.8, .3, .5}, {220, -.9, .3}}; Two y; for (int i = 0; i < 6; ++i) { const double f = all[i][0] * k, side = all[i][1], g = all[i][2], a = kPi / 4 * (1 + side); const Row& v = people[6 + i].sound; const Row m = sum({{machine(people[6 + i], f, {{0, 1}, {.07, .6}}, {{0, 0}, {.8, 0}, {1, -2}}, 8, .06, .3, 1.35, (uint32_t)i), all[i][0] < 60 ? .45 : .6}, {v, .5 * kVoice}, {ring(v, f, .4), .15 * kVoice}});
            const int late = (int)(std::fabs(side) * 28), l = side < 0 ? 0 : late, r = side < 0 ? late : 0, n = (int)m.size(); if (y.size() < n + 60) { y.l.resize(n + 60); y.r.resize(n + 60); } for (int j = 0; j < n; ++j) { y.l[j + l] += m[j] * std::cos(a) * g; y.r[j + r] += m[j] * std::sin(a) * g; } }
        y.each([&](Row& x) { x = tube(high(std::move(x), 55 * std::min(1., k)), 110 * k, .35, .08); }); return done(std::move(y), 1.6); }
    Two choir(double k) const { static const double all[4][3] = {{110, -.7, 1}, {164.8, .7, .8}, {220, -.25, .6}, {329.6, .25, .4}}; Two y; for (int i = 0; i < 4; ++i) { const Row m = machine(people[12 + i], all[i][0] * k, {{0, 1}, {.1, .8}, {-.1, .8}}, {}, 0, .12, .5, 1.2, (uint32_t)i, .6); if (y.size() < (int)m.size()) { y.l.resize(m.size()); y.r.resize(m.size()); } const double a = kPi / 4 * (1 + all[i][1]); for (size_t j = 0; j < m.size(); ++j) { y.l[j] += m[j] * std::cos(a) * all[i][2]; y.r[j] += m[j] * std::sin(a) * all[i][2]; } } return done(std::move(y), 1.3); }
    Two moan(double k) const { const auto at = [](double f) { return f / 257; }; const Row m = machine(people[2], 116.5409 * k, {{0, 1}, {.09, .7}, {-12, .5}}, {{0, 5}, {at(8.49), 5}, {at(8.51), 4}, {at(17.49), 4}, {at(17.51), 3}, {at(26.49), 3}, {at(26.51), 2}, {at(34.49), 2}, {at(34.51), 1}, {at(79.49), 1}, {at(79.51), 0}, {at(82.49), 0}, {at(82.51), 1}, {at(87.49), 1}, {at(87.51), 0}, {1, 0}}, 6, .06, .3, 1.4), &v = people[2].sound; return done(sum({{ring(m, 55 * k, .15), .5}, {v, .6 * kVoice}}), 1.5); }
};

} // namespace nb::making
