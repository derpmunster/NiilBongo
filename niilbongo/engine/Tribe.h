// 1.6.0 (Eetu: "let's bring some tribal accompaniment instruments like tribal toms, shaman drums, feather rustling, and bowed rustic horns. ... We can call
// the kits Tribal Voices"): people who gasp, moan, cry and bellow, the hordes they form, their feathers and horns, all out of the throat (Throat.h), and
// their drums (Hides.h). None of them was ever recorded: each is somebody, or something, that never was. The owner approved these sounds on 2026-12-29, the last twelve
// voices, eight of them fiercer bellows, on 2026-12-30. The four short shouts at the end are close staccato cries (Eetu, the same day: "we should go for a "hey!" or "ha!" or "ho!"").
#pragma once
#include "Hides.h"
#include "Throat.h"
#include "TribeNumbers.h"

namespace nb::making {

class Tribe {
public:
    enum Sounds { kGasps = 0, kMoans = 8, kCries = 14, kBellows = 20, kHordes = 24, kToms = 28, kShamans = 32, kFeathers = 36, kHorns = 40, kMoreMoans = 44, kMoreCries = 46, kMoreBellows = 48, kShouts = 56, kSounds = 60 }; static constexpr int kPeople = 100, kSides = 34; // people 36 to 70 only stand in the hordes, the twelve after them came later, then ten who shout "hey", six who shout "ho" and one who shouts "ha"; feathers and rattles have a second side, whose number is so much higher
    Tribe() { Unpack u(kTribeNumbers, kTribeBytes); for (Numbers& o : numbers) o = u.voice(); }
    template <class F> static void peopleOf(int sound, F&& f) { // who has to have sung before it is made
        const auto both = [&](int i) { f(i); f(i + kPeople); }; if (sound >= kShouts + 2) { for (const Man& m : horde(sound - kShouts + 2)) f(m.who); } else if (sound >= kShouts) f(sound == kShouts ? kHa : kHey); else if (sound < kHordes) f(sound); else if (sound < kToms) { for (const Man& m : horde(sound - kHordes)) f(m.who); } else if (sound == kShamans + 3) { both(kRattles); both(kRattles + 1); } else if (sound >= kMoreMoans) f(kMoreNumbers + sound - kMoreMoans); else if (sound >= kHorns) f(kHornNumbers + sound - kHorns); else if (sound >= kFeathers) both(kFeatherNumbers + sound - kFeathers); }
    void sing(int who) { sung[who] = who < kPeople ? shouted(making::sing(numbers[who]).sound, who) : making::sing(numbers[who - kPeople], false, 1000).sound; }
    Two make(int sound) const {
        if (sound >= kToms && sound < kShamans) return Circle::toms(sound - kToms); if (sound >= kShamans && sound < kFeathers) return Circle::shaman(sound - kShamans, sound == kShamans + 3 ? std::vector<Hanging>{{672, rattle(kRattles, -20)}, {1680, rattle(kRattles + 1, -28)}} : std::vector<Hanging>()); // hoofs and seeds hang on the last drum
        Two y; if (sound >= kShouts + 2) y = crowd(horde(sound - kShouts + 2)); else if (sound >= kShouts) y = alone(air.on(sung[sound == kShouts ? kHa : kHey], sound)); else if (sound >= kMoreMoans) { Row x = air.on(sung[kMoreNumbers + sound - kMoreMoans], sound); if (sound < kMoreCries) quieterBelow(x); y = alone(std::move(x)); } else if (sound >= kHorns) y = alone(air.on(sung[kHornNumbers + sound - kHorns])); else if (sound >= kFeathers) y = beside(kFeatherNumbers + sound - kFeathers); else if (sound >= kHordes) y = crowd(horde(sound - kHordes)); else { Row x = air.on(sung[sound], sound); if (sound < kCries) quieterBelow(x); y = alone(std::move(x)); }
        return y.each([](Row& x) { x = high(std::move(x), 20); }); } // what is too deep to be heard would only push the sound to one side of zero
private:
    static constexpr int kHornNumbers = 24, kFeatherNumbers = 28, kRattles = 32, kMoreNumbers = 71, kHey = 83, kHa = 99; using Hanging = std::pair<int, Two>; Air air; Numbers numbers[kPeople]; Wave sung[kPeople + kSides];
    static Two alone(Row x) { Row r = x; return Two(std::move(x), std::move(r)); }
    Two beside(int who) const { const Row a = air.on(sung[who]), b = air.on(sung[who + kPeople], 1); double p = 1e-12, q = 1e-12; for (double v : a) p += v * v; for (double v : b) q += v * v; const double g = .5 * std::sqrt(p / q); Two y((int)a.size()); for (int i = 0; i < y.size(); ++i) { y.l[i] = a[i] + g * b[i]; y.r[i] = a[i] - g * b[i]; } return y; } // before two ears: the middle, and a little of another hiss that has one side against the other
    static Wave shouted(const Wave& s, int who) { // a short cry needs its H, or "hey" is heard as "way": the slow glide before the vowel goes, and a breath through the same mouth comes before it. More edge, too, for whoever shouts dully
        static const uint8_t kBreath[] = {40, 1, 10, 40, 28, 33, 33, 10, 40, 35, 40, 4, 33, 33, 33, 11, 12}; if (who < kHey) return s; const int seed = kBreath[who - kHey];
        const int few = 384, all = (int)s.size(); Row e(all); double sum = 0, top = 0; for (int i = 0; i < all + few / 2; ++i) { if (i < all) sum += (double)s[i] * s[i]; if (i >= few) sum -= (double)s[i - few] * s[i - few]; if (i >= few / 2) top = std::max(top, e[i - few / 2] = sum); }
        int from = 0; while (e[from] < .2 * top) ++from; constexpr int kSize = 32768; const Spectrum& f = Spectrum::of(kSize); std::vector<Cx> a(kSize), b(kSize); const int n = std::min(all - from, kSize); for (int i = 0; i < n; ++i) a[i] = s[from + i]; const double step = kVoiceRate / kSize;
        f.forward(a.data(), b.data()); double low = 1e-12, edge = 1e-12; for (int i = (int)(60 / step); i < 4500 / step; ++i) (i < 1100 / step ? low : edge) += std::norm(b[i]); const double more = std::clamp(-5 - 10 * std::log10(edge / low), 0., 9.);
        const auto over = [](double hz, std::initializer_list<std::pair<double, double>> p) { return along(std::log2(hz + 1), p); }; for (int i = 0; i < kSize; ++i) b[i] *= std::pow(10, more * over(std::min(i, kSize - i) * step, {{0, 0}, {9.23, 0}, {10.35, 1}, {12.14, 1}, {13.14, .5}, {13.97, .2}}) / 20); f.back(b.data(), a.data());
        const int h = 2240, past = 1120, in = 320; Row v(n); for (int i = 0; i < n; ++i) v[i] = a[i].real(); // the voice from its vowel on
        Row mouth(kSize / 2 + 1); std::fill(a.begin(), a.end(), 0); for (int i = 0; i < 2048 && i + in < n; ++i) a[i] = v[i + in] * (.5 - .5 * std::cos(k2Pi * i / 2048)); f.forward(a.data(), b.data()); for (int i = 0; i <= kSize / 2; ++i) mouth[i] = std::norm(b[i]); mouth = smooth(mouth, 176); // through which it breathes
        Draw d((uint32_t)seed); for (Cx& x : a) x = d.normal(); f.forward(a.data(), b.data()); for (int i = 0; i < kSize; ++i) { const int k = std::min(i, kSize - i); b[i] *= std::sqrt(mouth[k]) * std::pow(10, along(k * step, {{0, -30}, {250, -18}, {500, -7}, {900, 0}, {3000, 5}, {8000, 3}, {16000, -6}}) / 20); } f.back(b.data(), a.data());
        double breath = 1e-12, voice = 0, run = 0; for (int i = h / 2; i < h; ++i) breath += std::norm(a[i]) / (h - h / 2); for (int i = 0; i < n; ++i) { run += v[i] * v[i] - (i >= 640 ? v[i - 640] * v[i - 640] : 0); voice = std::max(voice, run / 640); }
        const double g = std::pow(10, -11. / 20) * std::sqrt(voice / breath); Wave y(h + n); for (int i = 0; i < n; ++i) y[h + i] = (float)(v[i] * (i < in ? std::pow(std::sin(kPi / 2 * i / in), 2) : 1)); for (int i = 0; i < h + past && i < (int)y.size(); ++i) y[i] += (float)(g * a[i].real() * along(i, {{0, 0}, {640, .25}, {1340, .8}, {h, 1}, {h + past, 0}})); return y; }
    Two rattle(int who, double db) const { // from its first knock on
        Two y = beside(who); const double top = std::max(most(y.l), most(y.r)), g = std::pow(10, db / 20) / top; int first = 0; while (std::max(std::fabs(y.l[first]), std::fabs(y.r[first])) <= .05 * top) ++first; return y.each([&](Row& x) { x.erase(x.begin(), x.begin() + first); for (double& v : x) v *= g; }); }
    static void quieterBelow(Row& x) { // rumble and hum under a breath, no stronger than in the middle of the real ones
        const int size = (int)x.size(); int n = 1; while (n < size + 9600) n *= 2; std::vector<Cx> a(n), b(n); for (int i = 0; i < size; ++i) a[i] = x[i]; const Spectrum& f = Spectrum::of(n); f.forward(a.data(), b.data()); const double step = 48000. / n; const auto power = [&](double from, double to) { double p = 0; for (int i = (int)std::ceil(from / step); i * step < to; ++i) p += std::norm(b[i]); return p; };
        const double rest = power(300, 16000), g1 = std::min(0., -19 - 10 * std::log10(power(20, 150) / rest + 1e-9)), g2 = std::min(0., -12 - 10 * std::log10(power(150, 300) / rest + 1e-9)); for (int i = 0; i < n; ++i) b[i] *= std::pow(10, along(std::log(std::min(i, n - i) * step + 1), {{std::log(30.), g1 - 12}, {std::log(110.), g1}, {std::log(190.), g2}, {std::log(260.), g2}, {std::log(420.), g2 * .3}, {std::log(900.), 0}}) / 20);
        f.back(b.data(), a.data()); for (int i = 0; i < size; ++i) x[i] = a[i].real(); }

    struct Man { int who; double far_, side, late; }; // where he stands, and how long after the first one he shouts (s)
    static const std::vector<Man>& horde(int i) { static const std::vector<Man> all[6] = { // whoever leads comes first, clear and close by
            {{34, 0, 0, 0}, {36, .339, -.99, .0637}, {37, .227, .596, .0904}, {38, .265, -.85, .0595}, {39, .126, .34, .0196}, {40, .992, -.354, .1158}, {41, .942, .544, .0758}, {16, .926, -.666, .0957}, {42, .609, .86, .0846}, {43, .479, -.707, .1222}},
            {{37, 0, 0, 0}, {36, .285, -.395, .1236}, {44, .211, .317, .0578}, {45, .292, -.426, .2312}, {38, .288, .907, .0817}, {46, .229, -.356, .0225}, {47, .762, .475, .0734}, {48, .884, -.458, .1596}, {49, .742, .831, .2228}, {40, .557, -.575, .1433}, {50, .832, .67, .1666}, {16, .558, -.483, .0903}, {51, .605, .818, .1618}, {52, .879, -.958, .2253}, {53, .775, .744, .0662}},
            {{20, 0, 0, 0}, {54, .221, -.266, .0577}, {55, .326, .355, .0583}, {56, .145, -.754, .0056}, {57, .287, .826, .0549}, {48, .954, -.423, .0673}, {58, .755, .528, .0562}, {59, .895, -.488, .0645}, {60, .61, .636, .0142}, {61, .965, -.373, .042}, {62, .689, .994, .0224}},
            {{35, 0, 0, 0}, {47, .282, -.541, .0804}, {63, .238, .806, .0773}, {64, .185, -.565, .0351}, {65, .159, .706, .0254}, {66, .32, -.563, .0977}, {67, .656, .476, .0164}, {68, .814, -.497, .0542}, {69, .535, .889, .0849}, {70, .54, -.364, .0213}},
            {{95, 0, 0, 0}, {93, 0.25, -0.72, 0.012}, {98, 0.3, 0.44, 0.016}, {96, 0.55, -0.5, 0.024}, {97, 0.6, 0.7, 0.02}, {94, 0.75, -0.9, 0.03}}, // "ho", all of them at once
            {{83, 0, 0, 0}, {84, 0.256, -0.923, 0.0102}, {85, 0.156, 0.475, 0.0001}, {86, 0.101, -0.866, 0.0071}, {87, 0.684, 0.477, 0.019}, {88, 0.577, -0.584, 0.0136}, {89, 0.727, 0.997, 0.0076}, {90, 0.761, -0.992, 0.0}, {91, 0.53, 0.709, 0.0178}, {92, 0.468, -0.636, 0.0}}}; return all[i]; } // and "hey"
    Two crowd(const std::vector<Man>& men) const { // out in the open: whoever stands farther off is softer and duller, and everybody is heard by one ear a little before the other
        Two y; for (size_t k = 0; k < men.size(); ++k) { const Man& m = men[k]; Row x = air.on(sung[m.who], (int)k); const int n = (int)x.size(), few = n / 240; Row e(few); for (int i = 0; i < few * 240; ++i) e[i / 240] += x[i] * x[i] / 240; e = smooth(e, 10); std::sort(e.begin(), e.end()); // all equally loud before that: by the edge of each one's loudest quarter
            const double g = std::pow(10, -m.far_ / 2) * (k ? 1 : 1.5) / std::sqrt(e[(size_t)(few - (few + 3) / 4)] + 1e-12), turn = (m.side * .75 + 1) * kPi / 4, l = g * std::cos(turn), r = g * std::sin(turn); if (m.far_ > 0) throughBothWays(x, gently(16000 - 11800 * m.far_));
            const int at = (int)(m.late * 48000), apart = (int)(std::fabs(m.side) * 28.8), a = at + (m.side > 0 ? apart : 0), b = at + (m.side > 0 ? 0 : apart); if (y.size() < at + n + 60) { y.l.resize(at + n + 60); y.r.resize(at + n + 60); } for (int i = 0; i < n; ++i) { y.l[a + i] += l * x[i]; y.r[b + i] += r * x[i]; } }
        return y; }
};

} // namespace nb::making
