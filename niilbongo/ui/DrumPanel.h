// NiilBongo's window, shared by every version. Drawing and behaviour live in DrumPanel.cpp; the operating system
// details are TapparSAW's (ui/PlatformWin.cpp, ui/PlatformMac.mm), built under NiilBongo's name.
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "../../ui/Platform.h"
#include "../engine/Drums.h"

struct DrumHost {
    virtual ~DrumHost() = default;
    virtual nb::Drums& drums() = 0;
    virtual void beginEdit(int param) { (void)param; }
    virtual void edit(int param, float norm) = 0;   // must also set the value in the drums
    virtual void endEdit(int param) { (void)param; }
    virtual void stateChanged() = 0;                // something that is not a parameter changed
    virtual void kitChanged() {}                    // another kit: every parameter may have moved
    virtual void resized(int w, int h) = 0;
    float windowScale = 0; // 1.5.0: the size of this plugin's own window once it has been open, so that it comes back as it was. 0: the size picked last
    virtual bool insideFL() const { return false; } // then outputs are mixer tracks counted from the channel's own, and C5 is note 60
    virtual bool paramMenu(int, PanelWindow&, int, int) { return false; } // the host's own right-click menu
    virtual bool toPianoRoll() { return false; } // FL: puts the chosen groove into the piano roll of this channel
    virtual bool hasTrack(int) const { return true; } // 1.0.15: FL has a mixer track that far after the channel's own (as far as the last hit there could tell)
    virtual int outputs() const { return nb::kOutputs; } // pairs a pad can be sent to, the main pair included
    // The standalone app has no host, so it puts its audio and MIDI choices at the top of the menu.
    virtual bool standalone() const { return false; }
    virtual void appMenu(std::vector<MenuItem>&) {} // ids from 20000
    virtual void appPick(int) {}
    virtual std::wstring padKey(int) const { return {}; } // 1.0.10, the standalone: the computer key that plays pad 1 to 16 of the bank on show, drawn on the pad
};

class DrumPanel {
public:
    static constexpr int W = 1040, H = 708;
    // The size that a new window opens at: the one picked last, in any window. Or, 1.5.0, the one that this host's window has or had
    static int firstPercent(int display, int height); static float scale(); static float scale(const DrumHost& host) { return host.windowScale > 0 ? host.windowScale : scale(); }
    static int width(); static int height(); static int width(const DrumHost& host); static int height(const DrumHost& host);
    static DrumPanel* create(void* parent, DrumHost& host);
    virtual ~DrumPanel() = default;
    virtual void* window() const = 0;
    virtual void destroy() = 0; // closes the window and deletes the object
    // 1.0.10: for the standalone's computer keyboard
    virtual int bankShown() const = 0;   // 0 to 3, A to D
    virtual void moveBank(int by) = 0;   // the bank on show, round from D to A
    virtual void moveKit(int by) = 0;    // like the arrows beside the kit's name
    virtual void redraw() = 0;
};

// 1.6.0: what the window says and writes, for the tests to look at too
namespace nb { struct SoundFile; }
const wchar_t* fxWords(const nb::Kit& kit, int line);                // what the chosen FX state does, in two lines
std::vector<nb::SoundFile> padFiles(const nb::Kit& kit, double bpm); // every pad of the kit as a 24-bit WAV file

void panelModuleInit(void* instance); // Windows: the module's HINSTANCE. Nothing to do on a Mac
void panelModuleExit(void* instance);
