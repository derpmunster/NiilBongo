// 1.6.0: Cyberpunk Voices' six machine hits, each at four sizes. Two or more things happen in each, so that none of them is a drum (the owner approved the second size, 2026-12-29).
#pragma once
#include "Making.h"

namespace nb::making {

struct Size { double high, deep, long_; uint32_t seed; }; // how high the metal and the air lie, how high the sub (Blade Draw: the note of its hum), how long everything takes; the approved one is 1, 1, 1

class Machine {
    static constexpr double kRate = 48000; const double k, s, T; Draw d;
    int at(double seconds) const { return (int)(seconds * T * kRate); }
    static double unit(double x) { return std::clamp(x, 0., 1.); }
    static Two both(Two y, double a, double b) { b = std::min(b, 20000.); return y.each([&](Row& x) { x = band(std::move(x), a, b); }); }
    static Two above(Two y, double hz) { return y.each([&](Row& x) { x = high(std::move(x), hz); }); }
    Two air(int n, double a, double b) { return both(hiss(d, n), a * k, b * k); }
    auto env(double from, double up, double len, double level) const { return [=, T = T](int i) { const double t = i / kRate - from * T; return t < 0 ? 0. : level * (1 - std::exp(-t / (from > 0 ? up * T : up))) * std::exp(-6.9 * t / (len * T)); }; } // the blow itself is as sudden at every size
    Row sub(int n, double f1, double f2, double len, double fall, double level, bool rooted = true) const { Row y(n); double p = 0; fall *= rooted ? std::sqrt(T) : T; for (int i = 0; i < n; ++i) { const double t = i / kRate; p += k2Pi * (f2 + (f1 - f2) * std::exp(-t / fall)) * s / kRate; y[i] = sine(p) * std::exp(-6.9 * t / (len * T)) * (1 - std::exp(-t / .0015)) * level; } return y; }
    Two plate(int n, double lo, double hi, int count, double len, double level) { // struck metal: many tones that never stand in a scale
        Row f(count); for (double& v : f) v = d.between(lo, hi) * k; Two y(n); for (double hz : f) { const double a = d.between(.1, 1.47), from = d.between(0, 6), fall = std::exp(-6.9 / (kRate * len * T * d.between(.5, 1.2) * std::pow(400 / hz, .35))), g = d.between(.4, 1) * std::pow(300 / hz, .25), left = g * std::cos(a), right = g * sine(a), w = k2Pi * hz / kRate; double e = 1; for (int i = 0; i < n; ++i, e *= fall) { const double v = e * sine(w * i + from); y.l[i] += left * v; y.r[i] += right * v; } }
        const double m = level / std::max(most(y.l), most(y.r)); return y.each([&](Row& x) { for (double& v : x) v *= m; }); }
    static Two housed(Two y, double hz, double back, double mix) { const int late = (int)(kRate / hz); return y.each([&](Row& x) { Row z(x.size()); for (size_t i = 0; i < x.size(); ++i) { z[i] = (1 - back) * x[i] + (i >= (size_t)late ? back * z[i - late] : 0); x[i] = x[i] * (1 - mix) + z[i] * mix * 2; } }); } // a resonance of a metal housing
public:
    explicit Machine(const Size& s) : k(s.high), s(s.deep), T(s.long_), d(s.seed) {}
    Two pistonSlam() { // a press comes down: valve, blow, air that escapes
        const int n = at(2.2), b = at(.055), q = n - b; Two y(n); y.put(0, shaped(air(n, 1800, 9000), env(0, .004, .07, .12)));
        y.put(b, sub(q, 120, 38, 1.1, .035, 1.5)); y.put(b, plate(q, 110, 900, 16, .5, .8)); y.put(b, shaped(both(hiss(d, q), 90 * s, 700 * k), env(0, .0008, .16, .5))); y.put(b, shaped(above(hiss(d, q), 1500 * k), env(0, .0004, .05, .35)));
        y.put(0, shaped(air(n, 700, 5200), env(.3, .03, 1.3, .17))); return finished(std::move(y), 2.2); }
    Two mechStep() { // a machine sets down its foot: a motor that grinds low and quietly, then weight, then joints that settle
        const int n = at(1.7), b = at(.17), q = n - b; Two y(n); Draw grain(99); Row motor = band(grain.normals(n), 180 * k, 1500 * k); const double m = most(motor); double p = 0; for (int i = 0; i < n; ++i) { const double t = i / kRate / T; p += k2Pi * (70 + 60 * unit(t / .17)) * k / kRate; motor[i] *= (.25 + .75 * std::pow(.5 + .5 * sine(p), 3)) / m * unit(t / .06) * unit((.19 - t) / .03) * .36; }
        y.put(0, motor); y.put(b, sub(q, 95, 41, .9, .05, 1.4)); y.put(b, plate(q, 160, 1500, 14, .28, .55)); y.put(b, shaped(both(hiss(d, q), 60 * s, 420 * k), env(0, .001, .22, .7)));
        const double when[] = {.09, .15, .2}; for (int i = 0; i < 3; ++i) { const int j = b + at(when[i]); y.put(j, plate(n - j, 700, 4200, 6, .07, .22 * std::pow(.7, i))); } return finished(std::move(y), 2); }
    Two railShot() { // charge, then a bolt that leaves faster than its sound
        const int n = at(1.9), b = at(.13), q = n - b; Two y(n); double p = 0; Row x(n); for (int i = 0; i < n; ++i) { const double t = i / kRate / T, c = unit(t / .13), up = t < .13 ? c * c : 0; p += k2Pi * (180 + 2600 * up) * k / kRate; x[i] = sine(p + 2.2 * sine(p * .5)) * up * .2; } y.put(0, x);
        p = 0; x.assign(q, 0); for (int i = 0; i < q; ++i) { const double t = i / kRate / T; p += k2Pi * (90 + 7200 * std::exp(-t / .014) + 900 * std::exp(-t / .09)) * k / kRate; x[i] = sine(p) * std::exp(-6.9 * t / .35) * .8; } y.put(b, x); y.put(b, sub(q, 160, 44, 1, .03, 1.1));
        y.put(b, shaped(above(hiss(d, q), 900 * k), env(0, .0003, .09, .8))); y.put(b, shaped(both(hiss(d, q), 300 * k, 2600 * k), env(.02, .02, 1.4, .22))); return finished(housed(std::move(y), 97 * s, .55, .25), 2.4); }
    Two bladeDraw() { // a blade as thin as a wire is switched on: a bright scrape that turns into a hum
        const int n = at(1.8); Two y(n); Row rise(n), level(n); for (int j = 0; j < n; ++j) { const double t = j / kRate / T; rise[j] = .55 + .45 * std::pow(unit(t / .16), .6); level[j] = along(t, {{0, 0}, {.02, .3}, {.16, 1}, {.24, .35}, {.9, 0}}); } for (int i = 0; i < 14; ++i) { const double f = d.between(1900, 7800) * k, a = d.between(.1, 1.47), from = d.between(0, 6), g = d.between(.3, 1), left = .12 * g * std::cos(a), right = .12 * g * sine(a); double p = from; for (int j = 0; j < n; ++j) { p += k2Pi * f * rise[j] / kRate; const double v = sine(p) * level[j]; y.l[j] += left * v; y.r[j] += right * v; } }
        y.put(0, shaped(above(hiss(d, n), 3200 * k), [&](int i) { return .35 * along(i / kRate / T, {{0, 0}, {.03, .25}, {.15, .6}, {.2, .12}, {.5, 0}}); })); Two hum(n); const int top = (int)std::min(60., 20000 / (98 * s));
        for (int side = 0; side < 2; ++side) { Row& h = side ? hum.r : hum.l; double p = 0; const double f = 98 * s * std::exp2(side * .09 / 12); std::vector<double> part(top); for (int j = 1; j < top; ++j) part[j] = 1 / std::pow(j, .75); for (int i = 0; i < n; ++i) { p += k2Pi * f * (1 + .004 * sine(k2Pi * 5.1 * i / kRate)) / kRate; const double c = 2 * sine(p + kPi / 2); double a = 1, b = c / 2, sum = 0; for (int j = 1; j < top; ++j) { sum += part[j] * b; const double e = c * b - a; a = b; b = e; } h[i] = sum; } h = low(std::move(h), 2600 * k); }
        y.put(0, shaped(std::move(hum), [&](int i) { return .16 * along(i / kRate / T, {{0, 0}, {.14, 0}, {.2, 1}, {1, .5}, {1.75, 0}}); })); Row deep = sub(n, 60, 49, 1.5, .1, .35, false); for (int i = 0; i < n; ++i) deep[i] *= unit((i / kRate / T - .12) / .05); y.put(0, deep); return finished(std::move(y), 1.8); }
    Two magLock() { // doors that magnets pull shut: hum, clamp, bolts
        const int n = at(1.6), b = at(.105), q = n - b, top = (int)std::min(40., 20000 / (100 * s)); Two y(n); Row hum(n); for (int j = 1; j < top; ++j) { const double g = 1 / std::pow(j, .6), w = k2Pi * 100 * s * j / kRate; for (int i = 0; i < n; ++i) hum[i] += g * sine(w * i + j * .4 + kPi / 2); } hum = band(std::move(hum), 90 * s, 3000 * k); for (int i = 0; i < n; ++i) hum[i] *= along(i / kRate / T, {{0, 0}, {.1, .16}, {.11, .02}, {.4, 0}});
        y.put(0, hum); y.put(b, sub(q, 140, 52, .7, .03, 1.3)); y.put(b, plate(q, 260, 2600, 18, .34, .9)); y.put(b, shaped(hiss(d, q), env(0, .0003, .03, .5))); const double when[] = {.075, .14}; for (int i = 0; i < 2; ++i) { const int j = b + at(when[i]); y.put(j, plate(n - j, 500, 3600, 10, .12, .42 - .1 * i)); y.put(j, shaped(hiss(d, n - j), env(0, .0003, .012, .25))); } return finished(std::move(y), 2.2); }
    Two overload() { // too much voltage: arcs, then the power is gone
        const int n = at(1.7); Row a(n); for (double x = 0; x < .55;) { const double L = d.between(.006, .05); const int i = at(x), j = std::min(n, i + at(L)); const double v = d.between(.25, 1); for (int m = i; m < j; ++m) a[m] = v; x += L + .018 * d.waiting(); }
        a = smooth(a, 25); for (int i = 0; i < n; ++i) a[i] *= along(i / kRate / T, {{0, 1}, {.02, 1}, {.55, .5}, {.6, 0}}); const Row shake = smooth(d.normals(n), 400); Two y = above(hiss(d, n), 1200 * k); double p = 0; for (int i = 0; i < n; ++i) { p += k2Pi * (100 + shake[i] * 900) * s / kRate; const double v = .35 * std::tanh(3 * sine(p) + 2 * sine(p * 3.01)); y.l[i] = .5 * y.l[i] + v; y.r[i] = .5 * y.r[i] + v; }
        y = shaped(both(std::move(y), 250 * k, 9500 * k), [&](int i) { return a[i]; }); y.put(0, sub(n, 190, 36, 1.4, .09, 1.2, false)); Row off(n); p = 0; for (int i = 0; i < n; ++i) { p += k2Pi * (1400 * std::exp(-i / kRate / T / .28) + 40) * s / kRate; const double v = sine(p); off[i] = v > 0 ? 1 : v < 0 ? -1 : 0; } off = low(std::move(off), 1800 * k); for (int i = 0; i < n; ++i) off[i] *= along(i / kRate / T, {{0, 0}, {.5, 0}, {.55, .13}, {1.4, 0}}); y.put(0, off); return finished(std::move(y), 2.2); }
};

inline Two machineHit(int which, int size) { // Piston Slam, Mech Step, Mag Lock, Rail Shot, Blade Draw, Overload; size 0 to 3 from the deepest up
    static const Size sizes[6][4] = {{{.7, .86, 1.45, 11}, {1, 1, 1, 1}, {1.35, 1.75, .68, 12}, {1.9, 3.1, .42, 13}}, {{.7, .8, 1.4, 21}, {1, 1, 1, 2}, {1.4, 1.7, .7, 22}, {2.1, 3, .45, 23}}, {{.68, .72, 1.45, 51}, {1, 1, 1, 5}, {1.35, 1.6, .7, 52}, {1.9, 2.7, .45, 53}},
        {{.7, .8, 1.4, 31}, {1, 1, 1, 3}, {1.3, 1.6, .7, 32}, {1.75, 2.7, .45, 33}}, {{.78, .75, 1.25, 41}, {1, 1, 1, 4}, {1.25, 1.5, .8, 42}, {1.5, 2, .62, 43}}, {{.72, .9, 1.45, 61}, {1, 1, 1, 6}, {1.35, 1.7, .68, 62}, {1.9, 2.8, .42, 63}}};
    Machine m(sizes[which][size]); switch (which) { case 0: return m.pistonSlam(); case 1: return m.mechStep(); case 2: return m.magLock(); case 3: return m.railShot(); case 4: return m.bladeDraw(); default: return m.overload(); } }

} // namespace nb::making
