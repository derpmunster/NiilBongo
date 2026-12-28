// Films NiilBongo's real window while an example of the groove reel plays (the release's video, dev/video.sh). It plays the example exactly as groovereel.cpp does,
// kit, groove, fill and all, and the window looks on at that same engine: what lights up in the picture is what sounds. The clock is the sound's own, so a slow computer drops nothing.
//   film.exe <percent> <seconds> <example> [second]      raw frames, 30 a second, 32-bit BGR0, top row first, to standard output; to standard error the size of a frame, the kit, and the groove it plays: its sixteenths and its hits.
// It opens the bank that the groove lives in. "second" looks at the second kit of a pair
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#define main reel_main
#include "groovereel.cpp"
#undef main
#include "niilbongo/ui/DrumPanel.h"
constexpr int kFps = 30;
struct Watcher : DrumHost { Drums* d = nullptr; Drums& drums() override { return *d; } void edit(int p, float v) override { d->set(p, v); } void stateChanged() override {} void resized(int, int) override {} bool insideFL() const override { return true; } };
static Watcher gHost; static DrumPanel* gPanel; static HWND gFrame; static HDC gMem; static void* gBits; static bool gSecond; static int gW, gH, gShot, gFrames;
static void look(Drums& first, Drums* second, int at) {
    Drums& d = gSecond && second ? *second : first;
    if (!gPanel) {
        gHost.d = &d; gW = DrumPanel::width(gHost); gH = DrumPanel::height(gHost); gFrame = CreateWindowA("film", "", WS_POPUP | WS_VISIBLE, 0, 0, gW, gH, 0, 0, 0, 0); gPanel = DrumPanel::create(gFrame, gHost);
        BITMAPINFO b{}; b.bmiHeader = {sizeof(BITMAPINFOHEADER), gW, -gH, 1, 32, BI_RGB}; HDC dc = GetDC(nullptr); gMem = CreateCompatibleDC(dc); SelectObject(gMem, CreateDIBSection(dc, &b, DIB_RGB_COLORS, &gBits, nullptr, 0)); ReleaseDC(nullptr, dc);
        MSG m; while (PeekMessageA(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageA(&m); int hits[kBanks] = {}; fprintf(stderr, "size %d %d\nkit %s\nsteps %d\n", gW, gH, d.kit.name, d.groove.steps);
        for (int i = 0; i < d.groove.count; ++i) { const GrooveHit& h = d.groove.hit[i]; ++hits[h.pad / kPadsPerBank % kBanks]; fprintf(stderr, "hit %.3f %d %.2f\n", h.at, h.pad, h.vel); }
        fprintf(stderr, "go\n"); fflush(stderr);
        const int most = (int)(std::max_element(hits, hits + kBanks) - hits); if (const int b = hits[0] * 3 >= hits[most] ? 0 : most) { // the first bank has the kick and the snare: it stays unless another plays far more
             const float z = gHost.windowScale; const LPARAM p = MAKELPARAM((int)((26 + 44 * b) * z), (int)(566 * z)); SendMessageA((HWND)gPanel->window(), WM_LBUTTONDOWN, MK_LBUTTON, p); SendMessageA((HWND)gPanel->window(), WM_LBUTTONUP, 0, p); }
    }
    while (gShot < gFrames && at >= (long long)gShot * 48000 / kFps) { // one step of the window's own clock for each picture
        HWND w = (HWND)gPanel->window(); SendMessageA(w, WM_TIMER, 1, 0); UpdateWindow(w); HDC dc = GetDC(w); BitBlt(gMem, 0, 0, gW, gH, dc, 0, 0, SRCCOPY); ReleaseDC(w, dc); GdiFlush();
        if (fwrite(gBits, (size_t)gW * 4, (size_t)gH, stdout) != (size_t)gH) exit(3);
        ++gShot;
    }
    if (gShot >= gFrames) { fflush(stdout); ExitProcess(0); }
}
int main(int c, char** a) {
    if (c < 4) return 1; _setmode(_fileno(stdout), _O_BINARY); gHost.windowScale = atoi(a[1]) / 100.f; gSecond = c > 4; gFrames = (int)std::lround(atof(a[2]) * kFps);
    WNDCLASSA k{}; k.lpfnWndProc = DefWindowProcA; k.lpszClassName = "film"; RegisterClassA(&k); panelModuleInit(GetModuleHandleA(nullptr)); gWatch = look; example("", 0, a[3]); return 0;
}
