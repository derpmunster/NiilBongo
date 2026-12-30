// 1.6.0 (Eetu, about the voices: "considerably closer to 1:1 matching with real human voices"): a throat. What people have in common was learned from many
// recordings; none of them is here, only how a voice that never was moves, as a few pictures of whole numbers: how loud it is at each height, how that swings, when
// its folds beat, and how much of it is breath. The throat starts with a pulse for every beat and with hiss, and reshapes them, round by round, until
// everything the ear follows is as the pictures say. Dear work, done once per voice and off the audio thread (Made.h): in floats, sixteen windows at a time.
#pragma once
#include <cstring>
#include "Making.h"

#if defined(_MSC_VER) || defined(__GNUC__)
#define NB_APART __restrict
#else
#define NB_APART
#endif

namespace nb::making {

using Wave = std::vector<float>; constexpr int kFrame = 160, kBins = 321; constexpr double kVoiceRate = 32000; // two hundred frames a second; heights of the fine colour, 50 Hz apart
enum Course { kBreath, kColour, kFine, kLow, kHigh, kBeat, kVoiced, kMouth, kLoudness, kCourses };

struct Sheet { // a picture: rows are heights, columns moments
    int rows = 0, cols = 0, wide = 0; Wave v; Sheet() {} Sheet(int r, int c) { size(r, c); }
    void size(int r, int c) { rows = r; cols = c; wide = (c + 15) & ~15; v.assign((size_t)r * wide, 0.f); }
    float* operator[](int r) { return v.data() + (size_t)r * wide; } const float* operator[](int r) const { return v.data() + (size_t)r * wide; }
    template <class F> Sheet& each(F&& f) { for (int r = 0; r < rows; ++r) { float* x = (*this)[r]; for (int c = 0; c < cols; ++c) x[c] = f(x[c], r, c); } return *this; }
    Sheet turned() const { Sheet t(cols, rows); for (int r = 0; r < rows; ++r) for (int c = 0; c < cols; ++c) t.v[(size_t)c * t.wide + r] = v[(size_t)r * wide + c]; return t; }
};
inline float quickExp(float x) { const float y = x * 1.44269504f; const int i = (int)(y + 127.5f); const float f = (y - (float)(i - 127)) * .693147181f, e = 1 + f * (1 + f * (.5f + f * (.166666667f + f * (.0416666667f + f * (.00833333333f + f * .00138888889f))))); const int bits = i << 23; float two; std::memcpy(&two, &bits, 4); return e * two; } // for x within ±80

// ---- sums under a bell (its width in steps), the last value going on beyond the ends
inline Wave bellOf(double s) { const Row w = bell(s); return Wave(w.begin(), w.end()); }
template <class At> inline void underBell(float* NB_APART y, int n, const Wave& w, At&& at) { // at(j): the numbers j steps away
    const float* m = at(0); const float g0 = w[0]; for (int i = 0; i < n; ++i) y[i] = g0 * m[i]; const int r = (int)w.size() - 1; int j = 1;
    for (; j + 1 <= r; j += 2) { const float *a = at(-j), *b = at(j), *c = at(-j - 1), *d = at(j + 1); const float g = w[j], h = w[j + 1]; for (int i = 0; i < n; ++i) y[i] += g * (a[i] + b[i]) + h * (c[i] + d[i]); }
    if (j <= r) { const float *a = at(-j), *b = at(j); const float g = w[j]; for (int i = 0; i < n; ++i) y[i] += g * (a[i] + b[i]); } }
inline void overTime(const float* x, float* y, int n, const Wave& w) { const int r = (int)w.size() - 1; Wave e((size_t)n + 2 * r); for (int i = 0; i < r; ++i) { e[i] = x[0]; e[(size_t)n + r + i] = x[n - 1]; } std::copy(x, x + n, e.begin() + r); underBell(y, n, w, [&](int j) { return e.data() + r + j; }); }
inline void overTime(Sheet& x, double s) { const Wave w = bellOf(s); Wave y(x.wide); for (int r = 0; r < x.rows; ++r) { overTime(x[r], y.data(), x.cols, w); std::copy(y.begin(), y.end(), x[r]); } }
inline Sheet overHeights(const Sheet& x, double s, bool mirrored = false) { const Wave w = bellOf(s); Sheet y(x.rows, x.cols); const int n = x.rows; for (int r = 0; r < n; ++r) underBell(y[r], x.wide, w, [&](int j) { int i = r + j; if (mirrored) { i = ((i % (2 * n)) + 2 * n) % (2 * n); i = i < n ? i : 2 * n - 1 - i; } else i = std::clamp(i, 0, n - 1); return x[i]; }); return y; }

// ---- lines between heights
struct Between { int i; float s; };
inline std::vector<Between> between(const Row& to, const Row& from) { std::vector<Between> b; for (double x : to) { int i = 0; while (i + 2 < (int)from.size() && x >= from[i + 1]) ++i; b.push_back({i, (float)std::clamp((x - from[i]) / (from[i + 1] - from[i]), 0., 1.)}); } return b; }
inline Sheet laid(const Sheet& x, const std::vector<Between>& b) { Sheet y((int)b.size(), x.cols); for (int r = 0; r < y.rows; ++r) { const float *p = x[b[r].i], *q = x[b[r].i + 1], s = b[r].s; float* o = y[r]; for (int c = 0; c < x.wide; ++c) o[c] = p[c] + s * (q[c] - p[c]); } return y; }

// ---- what the ear weighs and follows
struct Ear {
    Row hz, colour, breath, low, high; std::vector<Between> fineColour, fineBreath, lowColour, highColour, lowBreath, highBreath; Row tilt, bandSum; // tilt: how the ear evens out a spectrum
    static double tiltAt(double f) { return 1 / std::sqrt(1 + f / 1500); }
    static const Ear& get() { static const Ear e; return e; }
private:
    Ear() : hz(kBins), tilt(kBins), bandSum(kBins) {
        double sum = 0; for (int i = 0; i < kBins; ++i) { hz[i] = 50. * i; tilt[i] = tiltAt(hz[i]); sum += tilt[i] * tilt[i]; } for (double& t : tilt) t *= std::sqrt(kBins / sum);
        const double a = std::log(1 + 70 / 700.), b = std::log(1 + 15500 / 700.); Row c; for (int i = 0; i < 42; ++i) c.push_back((std::exp(a + (b - a) * i / 41) - 1) * 700); colour.assign(c.begin() + 1, c.end() - 1);
        for (int i = 0; i < 40; ++i) { const double w = std::max(170., (c[i + 2] - c[i]) / 2); Row t(kBins); double all = 0; for (int k = 0; k < kBins; ++k) all += t[k] = std::max(0., 1 - std::fabs(hz[k] - c[i + 1]) / w); for (int k = 0; k < kBins; ++k) bandSum[k] += t[k] / all; }
        const double edge[] = {150, 500, 1000, 2000, 3200, 4800, 7000, 10000, 16001}; for (int i = 0; i < 8; ++i) breath.push_back(std::sqrt(edge[i] * (i ? edge[i + 1] : 500)));
        const double p = std::log(1 + 125 / 900.), q = std::log(1 + 15200 / 900.); for (int i = 0; i < 24; ++i) { const double f = (std::exp(p + (q - p) * i / 23) - 1) * 900; if (i < 13) low.push_back(f); if (i >= 11) high.push_back(f); }
        fineColour = between(hz, colour); fineBreath = between(hz, breath); lowColour = between(low, colour); highColour = between(high, colour); lowBreath = between(low, breath); highBreath = between(high, breath); }
};

// ---- a sound cut into windows of n samples, a quarter of a window apart, evened out for the ear, and put together again
struct Spectra { Sheet re, im; };
class Windows {
public:
    const int n, hop, bins; Row hz, tilt;
    static const Windows& of(int n) { static const Windows a(640), b(256), c(128); return n == 640 ? a : n == 256 ? b : c; }
    void go(const Wave& x, Spectra& s) const {
        const int size = (int)x.size(), frames = size / hop + 1; if (s.re.cols != frames || s.re.rows != bins) { s.re.size(bins, frames); s.im.size(bins, frames); } Wave t((size_t)4 * n * kSide); float* re = t.data(); float* im = re + n * kSide;
        for (int f = 0; f < frames; f += 2 * kSide) {
            std::fill(re, re + 2 * n * kSide, 0.f); for (int l = 0; l < 2 * kSide && f + l < frames; ++l) { float* to = l < kSide ? re + l : im + l - kSide; const int at = (f + l) * hop - n / 2; for (int j = std::max(0, -at), end = std::min(n, size - at); j < end; ++j) to[j * kSide] = x[at + j] * window[j]; }
            const float *r, *i; turn(re, im, im + n * kSide, im + 2 * n * kSide, r, i);
            for (int k = 0; k < bins; ++k) { const float *a = r + k * kSide, *b = i + k * kSide, *c = r + (n - k) % n * kSide, *d = i + (n - k) % n * kSide; const float g = in[k]; float* NB_APART u = s.re[k] + f; float* NB_APART v = s.im[k] + f; for (int l = 0; l < kSide; ++l) { u[l] = g * (a[l] + c[l]); v[l] = g * (b[l] - d[l]); u[l + kSide] = g * (b[l] + d[l]); v[l + kSide] = g * (c[l] - a[l]); } } } }
    void back(const Spectra& s, Wave& x) const { // x has the size it shall have
        const int size = (int)x.size(), frames = s.re.cols; std::fill(x.begin(), x.end(), 0.f); Wave t((size_t)4 * n * kSide); float* re = t.data(); float* im = re + n * kSide;
        for (int f = 0; f < frames; f += 2 * kSide) {
            for (int k = 0; k < bins; ++k) { const float *a = s.re[k] + f, *b = s.im[k] + f, *c = a + kSide, *d = b + kSide; const float g = out[k], h = k == 0 || k == n / 2 ? 0 : g; float *p = re + k * kSide, *q = im + k * kSide, *u = re + (n - k) % n * kSide, *v = im + (n - k) % n * kSide; for (int l = 0; l < kSide; ++l) { const float ar = g * a[l], ai = h * b[l], br = g * c[l], bi = h * d[l]; p[l] = ar - bi; q[l] = ai + br; u[l] = ar + bi; v[l] = br - ai; } }
            const float *r, *i; turn(im, re, im + n * kSide, im + 2 * n * kSide, i, r);
            for (int l = 0; l < 2 * kSide && f + l < frames; ++l) { const float* from = l < kSide ? r + l : i + l - kSide; const int at = (f + l) * hop - n / 2; for (int j = std::max(0, -at), end = std::min(n, size - at); j < end; ++j) x[at + j] += from[j * kSide] * window[j]; } } }
    // the phase of a tube whose loudness at every height (logarithms) is this: heights 0 to 16 kHz, a column per frame
    Sheet phase(const Sheet& loud) const {
        Sheet p(bins, loud.cols); Wave t((size_t)4 * n * kSide); float* re = t.data(); float* im = re + n * kSide; for (int f = 0; f < loud.cols; f += 2 * kSide) {
            for (int k = 0; k < n; ++k) { const float* a = loud[k < bins ? k : n - k] + f; for (int l = 0; l < kSide; ++l) { re[k * kSide + l] = a[l] / n; im[k * kSide + l] = a[l + kSide] / n; } } const float *r, *i; turn(re, im, im + n * kSide, im + 2 * n * kSide, r, i);
            Wave c((size_t)2 * n * kSide); for (int k = 0; k <= n / 2; ++k) { const float g = k == 0 || k == n / 2 ? 1.f : 2.f; for (int l = 0; l < kSide; ++l) { c[(size_t)k * kSide + l] = g * r[k * kSide + l]; c[(size_t)(n + k) * kSide + l] = g * i[k * kSide + l]; } }
            std::copy(c.begin(), c.end(), re); turn(re, im, im + n * kSide, im + 2 * n * kSide, r, i); for (int k = 0; k < bins; ++k) { const int m = (n - k) % n; float* o = p[k] + f; for (int l = 0; l < kSide; ++l) { o[l] = .5f * (i[k * kSide + l] - i[m * kSide + l]); o[l + kSide] = .5f * (r[m * kSide + l] - r[k * kSide + l]); } } }
        return p; }
private:
    static constexpr int kSide = 8; Wave window, in, out, turnRe, turnIm;
    explicit Windows(int size) : n(size), hop(size / 4), bins(size / 2 + 1), hz(bins), tilt(bins), window(n), in(bins), out(bins), turnRe(n), turnIm(n) {
        const Ear& e = Ear::get(); for (int i = 0; i < n; ++i) { window[i] = (float)std::sin(kPi * (i + .5) / n); turnRe[i] = (float)std::cos(k2Pi * i / n); turnIm[i] = (float)-std::sin(k2Pi * i / n); }
        const double k = std::sqrt(n / 2.); for (int i = 0; i < bins; ++i) { hz[i] = i * kVoiceRate / n; const double at = hz[i] / 50; const int j = std::min((int)at, kBins - 2); const double w = tilt[i] = e.tilt[j] + (e.tilt[j + 1] - e.tilt[j]) * (at - j); in[i] = (float)(.5 / k / w); out[i] = (float)(k * w / n / 2); } }
    // eight transforms side by side, from one half of the space to the other and back (Stockham)
    void turn(float* xr, float* xi, float* yr, float* yi, const float*& re, const float*& im) const {
        for (int s = 1, m = n; m > 1;) { const int p = m % 5 == 0 ? 5 : m % 4 == 0 ? 4 : 2, k = m / p; for (int q = 0; q < k; ++q) { const size_t a = (size_t)q * s * kSide, b = a * p; const int c = s * kSide, step = k * c; if (p == 4) four(c, step, xr + a, xi + a, yr + b, yi + b, q * s); else if (p == 5) five(c, step, xr + a, xi + a, yr + b, yi + b, q * s); else two(c, step, xr + a, xi + a, yr + b, yi + b, q * s); } std::swap(xr, yr); std::swap(xi, yi); s *= p; m = k; } re = xr; im = xi; }
    void two(int c, int step, const float* NB_APART xr, const float* NB_APART xi, float* NB_APART yr, float* NB_APART yi, int w) const { const float a = turnRe[w], b = turnIm[w]; const float *ur = xr + step, *ui = xi + step; float *vr = yr + c, *vi = yi + c; for (int i = 0; i < c; ++i) { const float pr = xr[i] - ur[i], pi = xi[i] - ui[i], sr = xr[i] + ur[i], si = xi[i] + ui[i]; yr[i] = sr; yi[i] = si; vr[i] = pr * a - pi * b; vi[i] = pr * b + pi * a; } }
    void four(int c, int step, const float* NB_APART xr, const float* NB_APART xi, float* NB_APART yr, float* NB_APART yi, int w) const {
        const float a1 = turnRe[w], b1 = turnIm[w], a2 = turnRe[2 * w], b2 = turnIm[2 * w], a3 = turnRe[3 * w], b3 = turnIm[3 * w]; for (int i = 0; i < c; ++i) {
            const float r0 = xr[i], r1 = xr[i + step], r2 = xr[i + 2 * step], r3 = xr[i + 3 * step], i0 = xi[i], i1 = xi[i + step], i2 = xi[i + 2 * step], i3 = xi[i + 3 * step], ar = r0 + r2, ai = i0 + i2, br = r0 - r2, bi = i0 - i2, cr = r1 + r3, ci = i1 + i3, dr = i1 - i3, di = r3 - r1, pr = br + dr, pi = bi + di, qr = ar - cr, qi = ai - ci, sr = br - dr, si = bi - di;
            yr[i] = ar + cr; yi[i] = ai + ci; yr[i + c] = pr * a1 - pi * b1; yi[i + c] = pr * b1 + pi * a1; yr[i + 2 * c] = qr * a2 - qi * b2; yi[i + 2 * c] = qr * b2 + qi * a2; yr[i + 3 * c] = sr * a3 - si * b3; yi[i + 3 * c] = sr * b3 + si * a3; } }
    void five(int c, int step, const float* NB_APART xr, const float* NB_APART xi, float* NB_APART yr, float* NB_APART yi, int w) const {
        const float c1 = .309016994f, c2 = -.809016994f, s1 = .951056516f, s2 = .587785252f, a1 = turnRe[w], b1 = turnIm[w], a2 = turnRe[2 * w], b2 = turnIm[2 * w], a3 = turnRe[3 * w], b3 = turnIm[3 * w], a4 = turnRe[4 * w], b4 = turnIm[4 * w]; for (int i = 0; i < c; ++i) {
            const float r0 = xr[i], i0 = xi[i], r1 = xr[i + step], i1 = xi[i + step], r2 = xr[i + 2 * step], i2 = xi[i + 2 * step], r3 = xr[i + 3 * step], i3 = xi[i + 3 * step], r4 = xr[i + 4 * step], i4 = xi[i + 4 * step], ar = r1 + r4, ai = i1 + i4, br = r2 + r3, bi = i2 + i3, dr = r1 - r4, di = i1 - i4, er = r2 - r3, ei = i2 - i3;
            const float pr = r0 + c1 * ar + c2 * br, pi = i0 + c1 * ai + c2 * bi, qr = r0 + c2 * ar + c1 * br, qi = i0 + c2 * ai + c1 * bi, ur = s1 * di + s2 * ei, ui = -s1 * dr - s2 * er, vr = s2 * di - s1 * ei, vi = -s2 * dr + s1 * er, x1 = pr + ur, y1 = pi + ui, x4 = pr - ur, y4 = pi - ui, x2 = qr + vr, y2 = qi + vi, x3 = qr - vr, y3 = qi - vi;
            yr[i] = r0 + ar + br; yi[i] = i0 + ai + bi; yr[i + c] = x1 * a1 - y1 * b1; yi[i + c] = x1 * b1 + y1 * a1; yr[i + 2 * c] = x2 * a2 - y2 * b2; yi[i + 2 * c] = x2 * b2 + y2 * a2; yr[i + 3 * c] = x3 * a3 - y3 * b3; yi[i + 3 * c] = x3 * b3 + y3 * a3; yr[i + 4 * c] = x4 * a4 - y4 * b4; yi[i + 4 * c] = x4 * b4 + y4 * a4; } }
};

// ---- the numbers of a voice
struct Shape { int heights, kept, rate, fastest; double wider, dead; int points; double step[5][2]; }; // of a course: its cosine waves over the heights that are kept, columns a second, the fastest swing kept (Hz), and how coarse each number is: dB by the rate of its swing, more toward the finest detail over the heights; dead: how wide the cell around nothing
inline const Shape& shapeOf(int course) { static const Shape all[kCourses] = {{8, 8, 50, 25, 1, .65, 2, {{0, 3}, {25, 3}}}, {40, 40, 200, 40, 1.5, .65, 3, {{0, 2}, {10, 2.5}, {30, 6}}}, {kBins, 200, 200, 20, 1.5, .65, 3, {{0, 2.5}, {4, 2.5}, {12, 6}}}, {13, 13, 500, 200, 1.2, .65, 4, {{0, 3}, {40, 3.5}, {90, 8}, {250, 14}}}, {13, 13, 1000, 330, 1.3, .65, 5, {{0, 3}, {40, 4}, {90, 9}, {250, 14}, {500, 18}}},
    {1, 1, 200, 100, 1, .5, 1, {{0, 1}}}, {1, 1, 50, 25, 1, .5, 1, {{0, 1}}}, {kBins, 90, 200, 10, 1.3, .6, 3, {{0, 5}, {5, 6.5}, {12, 12}}}, {1, 1, 200, 25, 1, .5, 2, {{0, 1.5}, {20, 2.5}}}}; return all[course]; }
inline int moments(int course, int frames) { return course == kBreath || course == kVoiced ? (frames + 3) / 4 : course == kLow ? frames * 5 / 2 + 1 : course == kHigh ? frames * 5 + 1 : course == kMouth || course == kLoudness ? frames : frames + 1; }
inline int details(int course, int n) { const Shape& s = shapeOf(course); return std::min(n, (2 * s.fastest * n + s.rate - 1) / s.rate); }

struct Numbers { bool voice = false, mouth = false, loud = false, beats = false, low = false; int frames = 0, seed = 0, start = 0, run = 0, still = 0; double coarse = 1; std::vector<int16_t> picture[kCourses]; }; // a voice, a mouth that a machine speaks with, or both. low: the tone of an instrument, whose beats are to be heard one by one; still (0 to 3): how much calmer the swings that the numbers leave open are to be

class Unpack { // reads them, one voice after another: every yes or no of them has the chance that those before it taught (a range coder in whole numbers, so that every compiler reads the same)
public:
    Unpack(const uint32_t* words, int bytes) : from(words), size(bytes), zero(kCourses * 18 * 14), more(kCourses * 14 * 15), beyondMore(kCourses * 20) { for (int i = 0; i < 5; ++i) code = code << 8 | next(); }
    Numbers voice() {
        Numbers o; o.voice = raw(1) != 0; o.mouth = raw(1) != 0; o.frames = raw(10);
        if (o.voice) { static const double coarse[] = {1, .8, 1.25, 1.5}; o.coarse = coarse[raw(2)]; o.loud = raw(1) != 0; o.beats = raw(1) != 0; o.low = raw(1) != 0; o.still = raw(2); o.seed = raw(14); if (o.beats) { o.start = raw(12); o.run = raw(23); picture(o, kBeat); picture(o, kVoiced); } for (int k = kBreath; k <= kHigh; ++k) picture(o, k); }
        if (o.mouth) { picture(o, kLoudness); picture(o, kMouth); } return o; }
private:
    struct Chance { int quick = 32768, slow = 32768, seen = 0; }; const uint32_t* from; int size, at = 0; uint32_t code = 0, range = 0xffffffffu; std::vector<Chance> zero, more, beyondMore;
    uint32_t next() { const uint32_t b = at < size ? from[at / 4] >> (8 * (at % 4)) & 255 : 0; ++at; return b; }
    bool yes(uint32_t chance) { const uint32_t b = (range >> 16) * chance; const bool v = code < b; if (v) range = b; else { code -= b; range -= b; } while (range < 1u << 24) { range <<= 8; code = code << 8 | next(); } return v; }
    bool yes(Chance& c) { const bool v = yes((uint32_t)(c.quick + c.slow) >> 1); const int t = v ? 65535 : 0; c.seen = std::min(c.seen + 1, 7); c.quick = std::clamp(c.quick + ((t - c.quick) >> std::min(c.seen, 4)), 48, 65487); c.slow = std::clamp(c.slow + ((t - c.slow) >> c.seen), 48, 65487); return v; }
    int raw(int bits) { int v = 0; while (bits--) v = v << 1 | (int)yes(32768u); return v; }
    void picture(Numbers& o, int k) {
        const int rows = details(k, moments(k, o.frames)), m = shapeOf(k).kept; std::vector<int16_t>& q = o.picture[k]; q.assign((size_t)rows * m, 0); const auto big = [&](int t, int f) { return t < 0 || f < 0 || f >= m ? 0 : std::min(60, std::abs((int)q[(size_t)t * m + f])); };
        for (int t = 0; t < rows; ++t) { int late = 0; while (late < 5 && (k == kLow || k == kHigh ? t >= 20 * ((2 << late) - 1) : 2 * t >= 5 * ((2 << late) - 1))) ++late;
            for (int f = 0; f < m; ++f) {
                const int fine = k == kFine || k == kMouth ? f < 3 ? 0 : f < m / 4 ? 1 : 2 : m > 1 ? std::min(2, f * 3 / m) : 0, around = 2 * (big(t - 1, f) + big(t, f - 1) + big(t - 1, f + 1)) + big(t - 1, f - 1) + big(t - 2, f) + big(t, f - 2) + big(t - 3, f) + big(t, f - 3); // what lies beside it says how large it may be
                static const int steps[] = {1, 1, 2, 3, 4, 5, 7, 9, 12, 16, 21, 28, 37}; int c = 0; while (c < 13 && around >= steps[c]) ++c; if (!yes(zero[(size_t)(k * 18 + late * 3 + fine) * 14 + c])) continue;
                const bool minus = yes(32768u); int a = 1; while (a < 15 && yes(more[(size_t)(k * 14 + c) * 15 + a])) ++a; if (a == 15) { int bits = 0; while (bits < 20 && yes(beyondMore[(size_t)k * 20 + bits])) ++bits; a = 14 + (1 << bits | raw(bits)); }
                q[(size_t)t * m + f] = (int16_t)(minus ? -a : a); } } }
};

// ---- n numbers and their k slowest cosine waves, for many columns at once
class Cosines {
public:
    Cosines(int n, int k) : n(n), k(k), half((n + 1) / 2), wave((size_t)4 * n) { for (int i = 0; i < 4 * n; ++i) wave[i] = (float)(std::cos(k2Pi * i / (4. * n)) * std::sqrt(2. / n)); }
    Sheet go(const Sheet& x) const { // n rows -> k rows. The second half of a wave is the first one mirrored, or mirrored and turned over
        Sheet y(k, x.cols), part[2] = {Sheet(half, x.cols), Sheet(half, x.cols)}; for (int j = 0; j < half; ++j) { const int o = n - 1 - j; const float *a = x[j], *b = x[o]; float *p = part[0][j], *q = part[1][j]; for (int c = 0; c < x.wide; ++c) { p[c] = o == j ? a[c] : a[c] + b[c]; q[c] = o == j ? 0 : a[c] - b[c]; } } Wave w(half);
        for (int i = 0; i < k; ++i) { for (int j = 0, a = i; j < half; ++j) { w[j] = wave[a] * (i ? 1.f : .707106781f); a += 2 * i; if (a >= 4 * n) a -= 4 * n; } sums(part[i & 1], w.data(), 1, half, y[i]); } return y; }
    Sheet back(const Sheet& x) const { // k rows -> n rows
        Sheet y(n, x.cols); Wave w((size_t)k + 1), even(x.wide), odd(x.wide); for (int j = 0; j < half; ++j) { for (int i = 0, a = 0, by = 2 * j + 1; i < k; ++i) { w[i] = wave[a] * (i ? 1.f : .707106781f); a += by; if (a >= 4 * n) a -= 4 * n; }
            sums(x, w.data(), 2, (k + 1) / 2, even.data()); sums(x, w.data() + 1, 2, k / 2, odd.data(), 1); float *p = y[j], *q = y[n - 1 - j]; for (int c = 0; c < x.wide; ++c) { const float a = even[c], b = odd[c]; q[c] = a - b; if (n - 1 - j != j) p[c] = a + b; else p[c] = a; } } return y; }
private:
    static void sums(const Sheet& x, const float* w, int by, int count, float* y, int first = 0) { for (int c = 0; c < x.wide; c += 16) { float s[16] = {}; const float* a = x.v.data() + (size_t)first * x.wide + c; const size_t step = (size_t)by * x.wide; for (int j = 0; j < count; ++j, a += step) { const float g = w[j * by]; for (int l = 0; l < 16; ++l) s[l] += g * a[l]; } std::copy(s, s + 16, y + c); } } // the rows first, first + by, ... of x, each times its number of w
    const int n, k, half; Wave wave;
};

class Picture { // one course of a voice out of its numbers
public:
    Picture(int course, int frames, double coarse = 1, Sheet loud = {}) : shape(shapeOf(course)), n(moments(course, frames)), time(n, details(course, n)), heights(shape.heights, shape.kept), weight(std::move(loud)), step(shape.kept, details(course, n)) { // loud: what is quiet is kept more coarsely
        for (int t = 0; t < step.cols; ++t) { const double x = std::log2((double)t * shape.rate / 2 / n + 1); double s = std::log(shape.step[shape.points - 1][1]); for (int i = 0; i + 1 < shape.points; ++i) { const double a = std::log2(shape.step[i][0] + 1), b = std::log2(shape.step[i + 1][0] + 1); if (x <= b) { s = std::log(shape.step[i][1]) + (std::log(shape.step[i + 1][1]) - std::log(shape.step[i][1])) * (x - a) / (b - a); break; } }
            for (int f = 0; f < step.rows; ++f) step[f][t] = (float)(std::exp(s + f * std::log(shape.wider) / std::max(shape.heights - 1, 1)) * .2302585 * coarse); } }
    Sheet middle(const std::vector<int16_t>& q) const { Sheet c(step.rows, step.cols); c.each([&](float, int f, int t) { return q[(size_t)t * step.rows + f] * step[f][t]; }); return from(c); }
    template <class F> void settle(Sheet& x, const std::vector<int16_t>& q, F&& swing) const { // x: what is there. What of it lies outside the cell of its number goes to the cell's edge; what lies inside stays as it is
        Sheet c = into(x); c.each([&](float v, int f, int t) { const int k = q[(size_t)t * step.rows + f], a = std::abs(k); const float s = step[f][t], w = (float)shape.dead; float lo = (a == 0 ? -w : a == 1 ? w : a - .5f) * s, hi = (a == 0 ? w : a + .5f) * s; if (k < 0) { const float z = lo; lo = -hi; hi = -z; } return std::clamp(v * (float)swing(f, t), lo, hi) - v; });
        const Sheet d = from(c); x.each([&](float v, int r, int i) { return v + d[r][i]; }); }
private:
    Sheet into(const Sheet& x) const { Sheet y = x; if (weight.rows) y.each([&](float v, int r, int c) { return v * weight[r][c]; }); return heights.go(time.go(y.turned()).turned()); }
    Sheet from(const Sheet& c) const { Sheet y = time.back(heights.back(c).turned()).turned(); if (weight.rows) y.each([&](float v, int r, int i) { return v / weight[r][i]; }); return y; }
    const Shape& shape; const int n; const Cosines time, heights; const Sheet weight; Sheet step;
};

// ---- the folds: a pulse on every beat, all its overtones as strong as each other, up to 15.5 kHz
inline double pulse(double phase, double hz) { const double most_ = std::min(15500 / hz, 200.), k = (int)most_, h = phase / 2, s = sine(h); return ((std::fabs(s) < 1e-7 ? k : .5 * sine((2 * k + 1) * h) / s - .5) + (most_ - k) * sine((2 * k + 2) * h + kPi / 2)) * std::sqrt(2 / most_); } // the sum of k cosines in closed form, and a last one that comes and goes

inline Sheet slowColour(const Sheet& fine, const Row& hz, const Row& voiced) { // the colour without the overtones: smoothed the wider, the farther they lie apart
    Sheet p = fine; p.each([](float v, int, int) { return quickExp(std::clamp(v, -9.f, 5.f)); }); const Sheet a = overHeights(p, 1.5), b = overHeights(p, 3), c = overHeights(p, 6); const int n = (int)hz.size(); Sheet e(p.rows, n);
    for (int t = 0; t < n; ++t) { const double s = voiced[t] > .3 ? std::clamp(.42 * hz[t] / 50, 1.5, 6.) : 1.5, u = s <= 3 ? (s - 1.5) / 1.5 : 1 + (s - 3) / 3; const Sheet &x = u < 1 ? a : b, &y = u < 1 ? b : c; const float f = (float)(u < 1 ? u : u - 1); for (int k = 0; k < p.rows; ++k) e[k][t] = std::log(x[k][t] * (1 - f) + y[k][t] * f + 1e-3f); } return e; }

struct Sung { Wave sound; Sheet mouth; }; // 32 kHz; and the slow colour of its own mouth, frame by frame, for a machine that speaks like it

inline void edges(Wave& y, double in, double out) { const int n = (int)y.size(); float m = 0; for (int i = 0; i < n; ++i) { const double w = std::min({1., i / (in * kVoiceRate), (n - 1 - i) / (out * kVoiceRate)}), s = std::sin(kPi / 2 * w); y[i] *= (float)(s * s); m = std::max(m, std::fabs(y[i])); } for (float& v : y) v *= .7f / m; }

inline Sung sing(const Numbers& o, bool mouthToo = false, int other = 0) { // other: the same once more with another hiss, as the two sides of a sound have it
    const Ear& ear = Ear::get(); const Windows &wide = Windows::of(640), &mid = Windows::of(256), &tight = Windows::of(128); const int T = o.frames, n = T * kFrame, slow = moments(kLow, T), fast = moments(kHigh, T);
    // its pictures: how much is breath (eight heights), the broad colour, and the fine one
    Sheet breath(8, T + 1); { const Sheet a = Picture(kBreath, T).middle(o.picture[kBreath]); for (int r = 0; r < 8; ++r) for (int t = 0; t <= T; ++t) { const double at = std::min(t, T - 1) / 4.; const int i = std::min((int)at, a.cols - 1), j = std::min(i + 1, a.cols - 1); const float f = (float)(at - i); breath[r][t] = std::clamp(std::exp(a[r][i]) * (1 - f) + std::exp(a[r][j]) * f, 1e-4f, 1.f); } }
    const Sheet colour = Picture(kColour, T, o.coarse).middle(o.picture[kColour]); float loudest = -1e9f; for (int r = 0; r < 40; ++r) for (int t = 0; t <= T; ++t) loudest = std::max(loudest, colour[r][t]);
    Sheet weight = colour; weight.each([&](float v, int, int) { return std::clamp(1 + (v - loudest) * (4.342945f / 60), .3f, 1.f); });
    const auto at = [&](const Sheet& x, int cols, int hop) { Sheet y(x.rows, cols); y.each([&](float, int r, int c) { return x[r][std::min(c * hop / kFrame, T)]; }); return y; };
    const Picture fineOnes(kFine, T, o.coarse, laid(weight, ear.fineColour)), lowOnes(kLow, T, o.coarse, at(laid(weight, ear.lowColour), slow, 64)), highOnes(kHigh, T, o.coarse, at(laid(weight, ear.highColour), fast, 32)); Sheet fine = fineOnes.middle(o.picture[kFine]);
    // what it starts from: a pulse on every beat, laid through its mouth, and hiss
    Row voiced(T), hz(T, 300.); Spectra x; Sheet share = laid(breath, ear.fineBreath); { Wave y(n); Draw d((uint32_t)(o.seed + other)); for (float& v : y) v = (float)d.normal(); wide.go(y, x); }
    for (int k = 0; k < kBins; ++k) { const float g = (float)ear.tilt[k]; for (int t = 0; t <= T; ++t) { const float s = g * std::sqrt(share[k][t]); x.re[k][t] *= s; x.im[k][t] *= s; } }
    Sheet slowOnes;
    if (o.beats) {
        Row p(T + 1), by(T + 1); { Sheet c(T + 1, 1); for (int i = 0; i <= T; ++i) c[i][0] = o.picture[kBeat][i] * .3f; const Sheet b = Cosines(T + 1, T + 1).back(c); for (int i = 0; i <= T; ++i) p[i] = (o.start + (double)o.run * i / T) * k2Pi / 4096 + b[i][0]; }
        for (int i = 0; i <= T; ++i) by[i] = i == 0 ? p[1] - p[0] : i == T ? p[T] - p[T - 1] : (p[i + 1] - p[i - 1]) / 2; for (int i = 0; i < T; ++i) { hz[i] = std::max(by[i] * 200 / k2Pi, 30.); const double a = i / 4.; const int j = (int)a, e = std::min(j + 1, moments(kVoiced, T) - 1); voiced[i] = (o.picture[kVoiced][j] * (1 - (a - j)) + o.picture[kVoiced][e] * (a - j)) / 7; }
        Row pitch(T); for (int t = 0; t < T; ++t) pitch[t] = std::log(hz[t]); Wave y(n); for (int i = 0; i < n; ++i) { const int f = i / kFrame, g = std::min(f + 1, T - 1); const double u = (i % kFrame) / (double)kFrame, v = 1 - u, loud = voiced[f] * v + voiced[g] * u; if (loud <= 0) continue; y[i] = (float)(loud * pulse(p[f] * (1 + 2 * u) * v * v + by[f] * u * v * v + p[f + 1] * u * u * (3 - 2 * u) + by[f + 1] * u * u * (u - 1), std::exp(pitch[f] * v + pitch[g] * u))); }
        slowOnes = slowColour(fine, hz, voiced); Sheet tube = slowOnes, broad(40, T); overTime(tube, 2); broad.each([&](float, int k, int t) { return colour[k][t]; }); overTime(broad, 1.5); broad = laid(broad, ear.fineColour); tube.each([&](float v, int k, int t) { return .5f * (v + broad[k][t]); }); const Sheet turn = wide.phase(tube); Spectra r; wide.go(y, r);
        for (int k = 0; k < kBins; ++k) { const float g = (float)ear.tilt[k]; for (int t = 0; t <= T; ++t) { const float s = g * std::sqrt(1 - share[k][t]), a = turn[k][std::min(t, T - 1)], c = std::cos(a) * s, d = std::sin(a) * s; x.re[k][t] += r.re[k][t] * c - r.im[k][t] * d; x.im[k][t] += r.re[k][t] * d + r.im[k][t] * c; } } }
    // the corrections of the quick loudness must not follow the single beats of a voice: how wide they are smoothed, as places on a ladder of four widths
    const Sheet lowBreath = laid(breath, ear.lowBreath), highBreath = laid(breath, ear.highBreath); const auto ladder = [&](const Sheet& b, int cols, int hop) { Sheet s(13, cols); s.each([&](float, int r, int c) { const int t = std::min(c * hop / kFrame, T - 1); return (float)((o.low ? .15 : .3) * kVoiceRate / hz[t] * voiced[t] / hop * (1 - b[r][t])); }); return s; };
    Sheet lowHold = ladder(lowBreath, slow, 64), highHold = ladder(highBreath, fast, 32); Wave burstShare(fast); std::vector<bool> calm(fast); const auto b1500 = between({1500.}, ear.breath)[0]; for (int c = 0; c < fast; ++c) { const int t = std::min(c * 32 / kFrame, T - 1); burstShare[c] = breath[b1500.i][t] * (1 - b1500.s) + breath[b1500.i + 1][t] * b1500.s; calm[c] = (highHold[0][c] + highHold[1][c] + highHold[2][c] + highHold[3][c]) / 4 > 1; }
    for (Sheet* s : {&lowHold, &highHold}) s->each([](float v, int, int) { return v <= 2 ? v : std::min(3.f, 2 + (v - 2) / 2); }); const Wave bells[] = {bellOf(1), bellOf(2), bellOf(4)};
    const auto hold = [&](Sheet& d, const Sheet& s) { if (!o.beats) return; Wave w[4]; for (int r = 0; r < d.rows; ++r) { w[0].assign(d[r], d[r] + d.cols); for (int i = 0; i < 3; ++i) { w[i + 1].resize(d.cols); overTime(w[0].data(), w[i + 1].data(), d.cols, bells[i]); } for (int c = 0; c < d.cols; ++c) { const int k = std::min((int)s[r][c], 2); const float f = s[r][c] - k; d[r][c] = w[k][c] * (1 - f) + w[k + 1][c] * f; } } };
    // how the bins of a window lie between the heights: what each height hears of them, and who is in charge of a bin
    struct Reach { int from; Wave w; }; const auto hears = [](const Windows& s, const Row& c, double least) { std::vector<Reach> h; for (int i = 0; i < 13; ++i) { const double w = std::max(least, (c[std::min(i + 1, 12)] - c[std::max(i - 1, 0)]) / 2); Reach r{-1, {}}; double sum = 0; for (int k = 0; k < s.bins; ++k) { const double g = 1 - std::fabs(s.hz[k] - c[i]) / w; if (g <= 0) continue; if (r.from < 0) r.from = k; r.w.push_back((float)g); sum += g; } for (float& g : r.w) g /= (float)sum; h.push_back(std::move(r)); } return h; };
    const std::vector<Reach> lowHears = hears(mid, ear.low, 250), highHears = hears(tight, ear.high, 400); const std::vector<Between> lowBins = between(mid.hz, ear.low), highBins = between(tight.hz, ear.high); Wave lowRule(mid.bins), highRule(tight.bins), burst(tight.bins);
    for (int k = 0; k < mid.bins; ++k) lowRule[k] = (float)std::clamp((ear.low[12] - mid.hz[k]) / (ear.low[12] - ear.low[11]), 0., 1.); for (int k = 0; k < tight.bins; ++k) { highRule[k] = (float)std::clamp((tight.hz[k] - ear.high[0]) / (ear.high[1] - ear.high[0]), 0., 1.); burst[k] = (float)std::clamp(std::min((tight.hz[k] - 125) / 250, (3250 - tight.hz[k]) / 500), 0., 1.); }
    const auto heard = [](const Spectra& y, const std::vector<Reach>& h) { Sheet l(13, y.re.cols); for (int r = 0; r < 13; ++r) { float* o_ = l[r]; for (size_t i = 0; i < h[r].w.size(); ++i) { const float *a = y.re[h[r].from + (int)i], *b = y.im[h[r].from + (int)i], g = h[r].w[i]; for (int c = 0; c < l.wide; ++c) o_[c] += g * (a[c] * a[c] + b[c] * b[c]); } for (int c = 0; c < l.cols; ++c) o_[c] = std::log(o_[c] + 1e-4f); } return l; };
    const auto apply = [](Spectra& y, const Sheet& d, const std::vector<Between>& b, const Wave& rule) { for (int k = 0; k < y.re.rows; ++k) if (rule[k] > 0) { const float g = .5f * rule[k], s = b[k].s, *p = d[b[k].i], *q = d[b[k].i + 1]; float* NB_APART u = y.re[k]; float* NB_APART v = y.im[k]; for (int c = 0; c < d.wide; ++c) { const float e = quickExp(g * (p[c] + s * (q[c] - p[c]))); u[c] *= e; v[c] *= e; } } };
    const auto quick = [](const Wave& a) { static const Wave w = bellOf(4); Wave s(a.size()); overTime(a.data(), s.data(), (int)a.size(), w); for (size_t i = 0; i < a.size(); ++i) s[i] = a[i] - s[i]; return s; };
    // six rounds: what is there is measured and set right, slowly and finely, then quickly. In the first one the goal is settled: what the numbers say, and where they leave it open, the swings that are there
    static const double places[] = {0, 5, 14, 32, 67, 135, 250, 410}, lowSwing[2][8] = {{1, 1, 1.05, 1.08, 1, .75, .8, 1}, {1, 1, 1, .92, .8, .7, .8, 1}};
    static const double highSwing[2][8][13] = {{{1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05, 1.05}, {1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02, 1.02}, {1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06, 1.06}, {1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16, 1.16}, {1.18, 1.12, 1.10, 1.10, 1.10, 1.11, 1.11, 1.11, 1.10, 1.10, 1.12, 1.12, 1.09}, {1.19, 1.10, 1.09, 1.07, 1.07, 1.09, 1.07, 1.06, 1.06, 1.05, 1.06, 1.05, 1.04}, {1.04, .96, .96, .95, .94, .95, .95, .94, .94, .93, .94, .94, .91}, {1.08, 1.06, 1.05, 1.01, 1.04, 1.03, 1.03, 1.01, .99, .99, .92, .90, .90}},
        {{1.0, .96, 1.07, 1.10, 1.08, 1.06, 1.08, 1.10, 1.10, 1.10, 1.09, 1.10, 1.10}, {1.0, 1.0, 1.03, 1.03, 1.03, 1.02, 1.05, 1.05, 1.08, 1.12, 1.12, 1.15, 1.15}, {1.18, 1.13, 1.13, 1.13, 1.13, 1.13, 1.13, 1.14, 1.16, 1.18, 1.20, 1.21, 1.19}, {1.22, 1.24, 1.26, 1.26, 1.26, 1.29, 1.29, 1.29, 1.31, 1.31, 1.31, 1.30, 1.28}, {1.53, 1.45, 1.43, 1.43, 1.41, 1.39, 1.39, 1.39, 1.38, 1.37, 1.36, 1.36, 1.33}, {1.72, 1.45, 1.41, 1.37, 1.33, 1.29, 1.25, 1.23, 1.22, 1.20, 1.19, 1.16, 1.14}, {1.21, 1.12, 1.07, 1.02, .99, .97, .97, .94, .92, .92, .92, .92, .90}, {.88, .96, .96, .96, .91, .90, .90, .90, .88, .88, .85, .83, .82}}};
    const auto open = [&](int course, int t) { static const double left[] = {1, .5, .25, 0}; const double hz_ = (double)t * shapeOf(course).rate / 2 / moments(course, T) + 1e-3; return 1 - (1 - left[o.still]) * std::clamp(std::min(std::log2(hz_ / 6) * 2 + 1, std::log2(45 / hz_) * 2 + 1), 0., 1.); };
    const auto swings = [&](int course, int count, const auto& of) { const int m = moments(course, T); Sheet s(13, count); for (int t = 0; t < count; ++t) { const double u = std::log2((double)t * shapeOf(course).rate / 2 / m + 1); int i = 0; while (i < 6 && u > std::log2(places[i + 1] + 1)) ++i; const double a = std::log2(places[i] + 1), b = std::log2(places[i + 1] + 1), f = std::clamp((u - a) / (b - a), 0., 1.); const double calmer = open(course, t); for (int k = 0; k < 13; ++k) s[k][t] = (float)((of(i, k) * (1 - f) + of(i + 1, k) * f) * calmer); } return s; };
    const Sheet lowSwings = swings(kLow, details(kLow, slow), [&](int i, int) { return lowSwing[o.loud][i]; }), highSwings = swings(kHigh, details(kHigh, fast), [&](int i, int k) { return highSwing[o.loud][i][k]; });
    const Wave overFrames = bellOf(12), overBins = bellOf(1.5); Wave y(n), want; Spectra z, q; Sheet goalFine, goalLow, goalHigh, power(kBins, T + 1);
    for (int round = 0; round < 6; ++round) {
        Wave row(x.re.wide); for (int k = 0; k < kBins; ++k) { const float *a = x.re[k], *b = x.im[k]; for (int t = 0; t < x.re.wide; ++t) row[t] = a[t] * a[t] + b[t] * b[t]; overTime(row.data(), power[k], T + 1, overFrames); } Sheet there = overHeights(power, 1.5);
        if (!round) { goalFine = there; goalFine.each([](float v, int, int) { return std::log(v + 1e-5f); }); Wave calmer(details(kFine, T + 1)); for (size_t t = 0; t < calmer.size(); ++t) calmer[t] = (float)open(kFine, (int)t); fineOnes.settle(goalFine, o.picture[kFine], [&](int, int t) { return calmer[t]; }); goalFine.each([](float v, int, int) { return std::exp(.5f * v); }); }
        for (int k = 0; k < kBins; ++k) { const float *g = goalFine[k], *p = there[k]; float *a = x.re[k], *b = x.im[k]; for (int t = 0; t <= T; ++t) { const float e = std::clamp(g[t] / std::sqrt(p[t] + 1e-5f), .0820849986f, 4.48168907f); a[t] *= e; b[t] *= e; } }
        wide.back(x, y); mid.go(y, z); Sheet d = heard(z, lowHears); if (!round) { goalLow = d; lowOnes.settle(goalLow, o.picture[kLow], [&](int f, int t) { return lowSwings[f][t]; }); } d.each([&](float v, int r, int c) { return std::clamp(goalLow[r][c] - v, -6.f, 4.f); }); hold(d, lowHold); apply(z, d, lowBins, lowRule);
        mid.back(z, y); tight.go(y, q); d = heard(q, highHears); if (!round) { goalHigh = d; highOnes.settle(goalHigh, o.picture[kHigh], [&](int f, int t) { return highSwings[f][t]; }); } d.each([&](float v, int r, int c) { return std::clamp(goalHigh[r][c] - v, -6.f, 4.f); }); hold(d, highHold); apply(q, d, highBins, highRule);
        Wave a(fast); for (int k = 2; k <= 11; ++k) { const float *u = q.re[k], *v = q.im[k]; for (int c = 0; c < fast; ++c) a[c] += .1f * (u[c] * u[c] + v[c] * v[c]); } for (float& v : a) v = std::log(v + 1e-4f); a = quick(a); // the tiny bursts of breath reach down into the low heights
        if (want.empty()) { Wave h(fast); int count = 0; for (int r = 0; r < 13; ++r) if (ear.high[r] > 2900 && ear.high[r] < 7600) { ++count; for (int c = 0; c < fast; ++c) h[c] += goalHigh[r][c]; } for (float& v : h) v /= (float)count; h = quick(h); want.resize(fast); for (int c = 0; c < fast; ++c) want[c] = (1 + .4f * burstShare[c]) * a[c] + .3f * burstShare[c] * h[c]; }
        Row miss(fast); for (int c = 0; c < fast; ++c) miss[c] = std::clamp(want[c] - a[c], -2.f, 2.f); const Row even = smooth(miss, 4); for (int k = 0; k < tight.bins; ++k) if (burst[k] > 0) { float *u = q.re[k], *v = q.im[k]; for (int c = 0; c < fast; ++c) { const float e = quickExp(.5f * burst[k] * (float)(calm[c] ? even[c] : miss[c])); u[c] *= e; v[c] *= e; } }
        tight.back(q, y); wide.go(y, x); }
    // last, the broad colour
    const Sheet broad = laid(colour, ear.fineColour); for (int k = 0; k < kBins; ++k) { const float g = (float)(1 / ear.tilt[k]); for (int t = 0; t <= T; ++t) { const float e = g * quickExp(.5f * broad[k][t]); x.re[k][t] *= e; x.im[k][t] *= e; } }
    Sung s; s.sound.resize(n); wide.back(x, s.sound); edges(s.sound, .012, .08);
    if (mouthToo) { if (!slowOnes.rows) slowOnes = slowColour(fine, hz, voiced); s.mouth = std::move(slowOnes); s.mouth.each([&](float v, int k, int t) { return v + broad[k][t]; }); } return s; }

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

} // namespace nb::making
