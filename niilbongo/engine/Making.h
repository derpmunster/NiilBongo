// 1.6.0: the tools that work out a made sound (Made.h): random numbers, filters, smoothing and spectra of whole sounds, in doubles and without a thought
// for the audio thread. They count like the bench the sounds were found on (numpy and scipy), so that what was approved there comes out here.
#pragma once
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <vector>

namespace nb::making {

using Row = std::vector<double>; using Cx = std::complex<double>; constexpr double kPi = 3.141592653589793238, k2Pi = 2 * kPi;

inline double nearest(double x) { constexpr double whole = 6755399441055744.; return x + whole - whole; } // whole number, a half to the even one
inline double sine(double x) { // a sine in a few steps, right to thirteen digits. The large number leaves the nearest whole one in the lowest bits
    constexpr double whole = 6755399441055744.; const double z = x * (1 / kPi) + whole, r = x - (z - whole) * kPi, q = r * r, s = r * (1 + q * (-.16666666666432137 + q * (.008333333318757413 + q * (-.0001984126641013652 + q * (2.755693180324417e-06 + q * (-2.5029514138048762e-08 + q * 1.5401102846655462e-10)))))); uint64_t odd, bits; std::memcpy(&odd, &z, 8); std::memcpy(&bits, &s, 8); bits ^= odd << 63; double y; std::memcpy(&y, &bits, 8); return y; }

struct Draw { // a stream of random numbers from a seed: PCG64, normal numbers by a ziggurat of 256 strips
    explicit Draw(uint32_t seed) {
        uint32_t h = 0x43b0d7e5u, pool[4]; const auto hash = [&](uint32_t v) { v ^= h; h *= 0x931e8875u; v *= h; return v ^ v >> 16; };
        for (int i = 0; i < 4; ++i) pool[i] = hash(i ? 0u : seed); for (int a = 0; a < 4; ++a) for (int b = 0; b < 4; ++b) if (a != b) { const uint32_t m = 0xca01f9ddu * pool[b] - 0x4973f715u * hash(pool[a]); pool[b] = m ^ m >> 16; }
        uint64_t w[4] = {}; h = 0x8b51f9ddu; for (int i = 0; i < 8; ++i) { uint32_t v = pool[i & 3] ^ h; h *= 0x58f38dedu; v *= h; v ^= v >> 16; w[i / 2] |= (uint64_t)v << (i & 1 ? 32 : 0); }
        addHi = w[2] << 1 | w[3] >> 63; addLo = w[3] << 1 | 1; step(); const uint64_t was = lo; lo += w[1]; hi += w[0] + (lo < was); step(); }
    uint64_t next() { step(); const uint64_t x = hi ^ lo; const int r = (int)(hi >> 58); return x >> r | x << ((64 - r) & 63); }
    double one() { return (double)(next() >> 11) * 1.1102230246251565e-16; }
    double between(double a, double b) { return a + (b - a) * one(); }
    double normal() {
        const Strips& z = strips(); for (;;) {
            uint64_t r = next(); const int i = (int)(r & 255); r >>= 8; const uint64_t a = r >> 1 & 0xfffffffffffffull; const double x = r & 1 ? -(double)a * z.w[i] : (double)a * z.w[i]; if (a < z.k[i]) return x;
            if (i) { const double u = one(); if ((z.f[i - 1] - z.f[i]) * u + z.f[i] < std::exp(-.5 * x * x)) return x; continue; }
            for (;;) { const double u = one(), v = one(), past = -.27366123732975828 * std::log1p(-u), up = -std::log1p(-v); if (up + up > past * past) return a >> 8 & 1 ? -(kEnd + past) : kEnd + past; } } }
    double waiting() { // until the next of things that come at random, one on average
        const Strips& z = waits(); for (;;) { uint64_t r = next() >> 3; const int i = (int)(r & 255); r >>= 8; const double x = (double)r * z.w[i]; if (r < z.k[i]) return x; if (!i) return 7.6971174701310497 - std::log1p(-one()); const double u = one(); if ((z.f[i - 1] - z.f[i]) * u + z.f[i] < std::exp(-x)) return x; } }
    Row normals(int n) { Row x(n); for (double& v : x) v = normal(); return x; }
private:
    static constexpr double kEnd = 3.6541528853610088; uint64_t hi = 0, lo = 0, addHi, addLo;
    void step() { // times a constant of 128 bits, plus one's own
        constexpr uint64_t mh = 2549297995355413924ull, ml = 4865540595714422341ull, low = 0xffffffffull; const uint64_t a = lo & low, b = lo >> 32, c = ml & low, d = ml >> 32, ac = a * c, bc = b * c, ad = a * d, mid = (ac >> 32) + (bc & low) + (ad & low);
        const uint64_t top = b * d + (bc >> 32) + (ad >> 32) + (mid >> 32), bottom = mid << 32 | (ac & low); hi = hi * ml + lo * mh + top; lo = bottom; const uint64_t was = lo; lo += addLo; hi += addHi + (lo < was); }
    struct Strips { uint64_t k[256]; double w[256], f[256]; template <class F, class B> Strips(double end, double area, double whole, F&& height, B&& back) { double x = end; w[255] = x / whole; f[255] = height(x); k[0] = (uint64_t)(x * f[255] / area * whole); w[0] = area / f[255] / whole; f[0] = 1; for (int i = 254; i > 0; --i) { const double y = back(area / x + f[i + 1]); k[i + 1] = (uint64_t)(y / x * whole); w[i] = y / whole; f[i] = height(y); x = y; } k[1] = 0; } };
    static const Strips& strips() { static const Strips s(kEnd, .00492867323399, 4503599627370496., [](double x) { return std::exp(-.5 * x * x); }, [](double y) { return std::sqrt(-2 * std::log(y)); }); return s; }
    static const Strips& waits() { static const Strips s(7.6971174701310497, .0039496598225815571993, 9007199254740992., [](double x) { return std::exp(-x); }, [](double y) { return -std::log(y); }); return s; }
};

// ---- filters that run forwards and backwards, so that nothing moves in time (Butterworth, second order; its ends mirrored)
struct Biquad { double b0, b1, b2, a1, a2; };
inline void throughBothWays(Row& x, const std::vector<Biquad>& q) {
    const int n = (int)x.size(); int zero = 0; for (auto& s : q) zero += s.b2 == 0; const int edge = std::min(3 * (2 * (int)q.size() + 1 - zero), n - 1); if (n < 2) return; Row y(n + 2 * edge);
    for (int i = 0; i < edge; ++i) { y[i] = 2 * x[0] - x[edge - i]; y[n + edge + i] = 2 * x[n - 1] - x[n - 2 - i]; } std::copy(x.begin(), x.end(), y.begin() + edge);
    for (int way = 0; way < 2; ++way) { double in = y[0]; std::vector<std::pair<double, double>> z(q.size()); for (size_t s = 0; s < q.size(); ++s) { const Biquad& b = q[s]; const double out = in * (b.b0 + b.b1 + b.b2) / (1 + b.a1 + b.a2); z[s].second = b.b2 * in - b.a2 * out; z[s].first = b.b1 * in - b.a1 * out + z[s].second; in = out; }
        for (size_t s = 0; s < q.size(); ++s) { const Biquad b = q[s]; double z1 = z[s].first, z2 = z[s].second; for (double& v : y) { const double i = v, o = b.b0 * i + z1; z1 = b.b1 * i - b.a1 * o + z2; z2 = b.b2 * i - b.a2 * o; v = o; } } std::reverse(y.begin(), y.end()); }
    std::copy(y.begin() + edge, y.begin() + edge + n, x.begin()); }
inline std::vector<Biquad> passes(double hz, bool high, double rate = 48000) { const double k = std::tan(kPi * hz / rate), r = std::sqrt(2.), d = 1 / (1 + r * k + k * k), g = high ? d : k * k * d; return {{g, high ? -2 * g : 2 * g, g, 2 * (k * k - 1) * d, (1 - r * k + k * k) * d}}; }
inline std::vector<Biquad> passes(double lo, double hi, double rate = 48000) { // a band
    const double a = 4 * std::tan(kPi * lo / rate), b = 4 * std::tan(kPi * hi / rate), wide = b - a; const Cx p = Cx(-std::sqrt(.5), std::sqrt(.5)) * (wide / 2), root = std::sqrt(p * p - Cx(a * b)); std::vector<Biquad> q; double g = wide * wide; const double f = 4;
    for (const Cx& s : {p + root, p - root}) { const Cx z = (f + s) / (f - s); g *= f / std::norm(f - s); q.push_back({1, 0, -1, -2 * z.real(), std::norm(z)}); } q[0].b0 = g; q[0].b2 = -g; return q; }
inline std::vector<Biquad> gently(double hz, double rate = 48000) { const double k = std::tan(kPi * hz / rate), g = k / (1 + k); return {{g, g, 0, (k - 1) / (k + 1), 0}}; } // half as steep: a low pass, and a band
inline std::vector<Biquad> gently(double lo, double hi, double rate) { const double a = std::tan(kPi * lo / rate), b = std::tan(kPi * hi / rate), d = 1 / (1 + b - a + a * b), g = (b - a) * d; return {{g, 0, -g, 2 * (a * b - 1) * d, (1 - b + a + a * b) * d}}; }
inline Row low(Row x, double hz, double rate = 48000) { throughBothWays(x, passes(hz, false, rate)); return x; }
inline Row high(Row x, double hz, double rate = 48000) { throughBothWays(x, passes(hz, true, rate)); return x; }
inline Row band(Row x, double lo, double hi, double rate = 48000) { throughBothWays(x, passes(lo, hi, rate)); return x; }

// ---- spectra of any size whose factors are 2, 3 and 5
class Spectrum {
public:
    static const Spectrum& of(int n) { static std::mutex m; static std::map<int, std::unique_ptr<Spectrum>> all; std::lock_guard<std::mutex> g(m); auto& s = all[n]; if (!s) s.reset(new Spectrum(n)); return *s; }
    void forward(const Cx* in, Cx* out) const { go(in, out, n, 1); }
    void back(const Cx* in, Cx* out) const { std::vector<Cx> t(in, in + n); for (Cx& v : t) v = std::conj(v); go(t.data(), out, n, 1); for (int i = 0; i < n; ++i) out[i] = std::conj(out[i]) / (double)n; }
private:
    explicit Spectrum(int size) : n(size), turn(size) { for (int i = 0; i < n; ++i) turn[i] = std::polar(1., -k2Pi * i / n); }
    void go(const Cx* in, Cx* out, int m, int by) const { // by: how far apart its numbers stand in the input, and its turns in the table
        if (m == 1) { out[0] = in[0]; return; } const int f = m % 4 == 0 ? 4 : m % 2 == 0 ? 2 : m % 3 == 0 ? 3 : 5, k = m / f; for (int i = 0; i < f; ++i) go(in + (size_t)i * by, out + (size_t)i * k, k, by * f);
        for (int i = 0; i < k; ++i) { Cx a[5]; for (int j = 0; j < f; ++j) a[j] = j ? out[i + j * k] * turn[(size_t)i * j * by] : out[i];
            if (f == 2) { out[i] = a[0] + a[1]; out[i + k] = a[0] - a[1]; } else if (f == 4) { const Cx p = a[0] + a[2], q = a[0] - a[2], r = a[1] + a[3], s(a[1].imag() - a[3].imag(), a[3].real() - a[1].real()); out[i] = p + r; out[i + k] = q + s; out[i + 2 * k] = p - r; out[i + 3 * k] = q - s; }
            else for (int o = 0; o < f; ++o) { Cx s = a[0]; for (int j = 1; j < f; ++j) s += a[j] * turn[(size_t)(o * j % f) * k * by]; out[i + o * k] = s; } } }
    int n; std::vector<Cx> turn;
};

// ---- smoothing by a bell: s is its width in steps, it reaches four widths out. mirrored: what lies beyond the ends is the inside mirrored, else the last value
inline Row bell(double s) { const int r = (int)(4 * s + .5); Row w(r + 1); double sum = 0; for (int i = 0; i <= r; ++i) sum += (i ? 2 : 1) * (w[i] = std::exp(-.5 * i * i / (s * s))); for (double& v : w) v /= sum; return w; }
inline double beyond(const double* x, int n, int i, bool mirrored, int by = 1) { if (i >= 0 && i < n) return x[(size_t)i * by]; if (!mirrored) return x[(size_t)(i < 0 ? 0 : n - 1) * by]; const int p = 2 * n; i = ((i % p) + p) % p; return x[(size_t)(i < n ? i : p - 1 - i) * by]; }
inline double smoothAt(const Row& x, const Row& w, int i, bool mirrored = true) { const int n = (int)x.size(), r = (int)w.size() - 1; double s = w[0] * x[i]; if (i >= r && i + r < n) for (int k = 1; k <= r; ++k) s += w[k] * (x[i - k] + x[i + k]); else for (int k = 1; k <= r; ++k) s += w[k] * (beyond(x.data(), n, i - k, mirrored) + beyond(x.data(), n, i + k, mirrored)); return s; }
inline Row smooth(const Row& x, double s, bool mirrored = true) {
    const Row w = bell(s); const int n = (int)x.size(), r = (int)w.size() - 1; Row y(n); if (r < 120) { for (int i = 0; i < n; ++i) y[i] = smoothAt(x, w, i, mirrored); return y; }
    int m = 1; while (m < n + 2 * r) m *= 2; std::vector<Cx> a(m), b(m); for (int i = -r; i < n + r; ++i) a[(size_t)(i + r)] = beyond(x.data(), n, i, mirrored); // a wide one by way of the spectrum
    std::vector<Cx> k(m); for (int i = 0; i <= r; ++i) { k[i] = w[i]; if (i) k[m - i] = w[i]; } const Spectrum& f = Spectrum::of(m); std::vector<Cx> A(m), K(m); f.forward(a.data(), A.data()); f.forward(k.data(), K.data()); for (int i = 0; i < m; ++i) A[i] *= K[i].real(); f.back(A.data(), b.data()); for (int i = 0; i < n; ++i) y[i] = b[(size_t)(i + r)].real(); return y; }

inline double along(double x, std::initializer_list<std::pair<double, double>> p) { const std::pair<double, double>* last = nullptr; for (auto& q : p) { if (x <= q.first) return last ? last->second + (q.second - last->second) * (x - last->first) / (q.first - last->first) : q.second; last = &q; } return last->second; } // a line through points
inline double most(const Row& x) { double m = 0; for (double v : x) m = std::max(m, std::fabs(v)); return m; }

struct Two { // a sound with two sides
    Row l, r; explicit Two(int n = 0) : l(n), r(n) {} Two(Row a, Row b) : l(std::move(a)), r(std::move(b)) {} int size() const { return (int)l.size(); }
    template <class F> Two& each(F&& f) { f(l); f(r); return *this; }
    void put(int at, const Two& o, double g = 1) { const int n = std::min(size() - at, o.size()); for (int i = 0; i < n; ++i) { l[at + i] += g * o.l[i]; r[at + i] += g * o.r[i]; } }
    void put(int at, const Row& o, double g = 1) { const int n = std::min(size() - at, (int)o.size()); for (int i = 0; i < n; ++i) { l[at + i] += g * o[i]; r[at + i] += g * o[i]; } }
};
inline Two hiss(Draw& d, int n) { Two y(n); for (int i = 0; i < n; ++i) { y.l[i] = d.normal(); y.r[i] = d.normal(); } return y; }
template <class F> inline Two shaped(Two y, F&& level) { for (int i = 0; i < y.size(); ++i) { const double g = level(i); y.l[i] *= g; y.r[i] *= g; } return y; }

// the end of every sound: its deepest rumble off, driven, cut where it can no longer be heard, faded, its loudest moment at one
inline Two finished(Two y, double drive, double fade = .12, double low_ = 30, int in = 48, double unheard = .0015, double calm = 100) {
    y.each([&](Row& x) { x = high(std::move(x), low_); }); double m = std::max(most(y.l), most(y.r)); const double over = std::tanh(drive); y.each([&](Row& x) { for (double& v : x) v = std::tanh(v / m * drive) / over; });
    const int n = y.size(); Row e(n); for (int i = 0; i < n; ++i) e[i] = std::max(std::fabs(y.l[i]), std::fabs(y.r[i])); const Row w = bell(calm); int i = n - 1; while (i > 0 && smoothAt(e, w, i) <= unheard) i -= std::min(i, 16); int last = std::min(n - 1, i + 15); while (last > i && smoothAt(e, w, last) <= unheard) --last;
    y.l.resize(last + 1); y.r.resize(last + 1); const int k = std::min((int)(fade * 48000), (last + 1) / 3); for (int j = 0; j < k; ++j) { const double c = std::cos(kPi / 2 * j / (k - 1)), g = c * c; y.l[last + 1 - k + j] *= g; y.r[last + 1 - k + j] *= g; } for (int j = 0; j < in && j <= last; ++j) { y.l[j] *= j / (in - 1.); y.r[j] *= j / (in - 1.); }
    m = std::max(most(y.l), most(y.r)); y.each([&](Row& x) { for (double& v : x) v /= m; }); return y; }

} // namespace nb::making
