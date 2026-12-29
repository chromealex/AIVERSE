// The browser's page for PlatformWeb.cpp and its neighbours, over the Fledge library (nemi_web_fdg.fdg). Only in WebAssembly.
#pragma once
#include "Web.h"
#include "engine/platform/Platform.h"

#include <string>

namespace nemi::web::page {

// What the page hears between frames.
struct Ear {
    virtual ~Ear() = default;
    virtual void event(const platform::Event& e) = 0;   // Resized: the window of the browser
    virtual void toggleFullscreen() = 0;
    virtual void backspace() = 0;                       // on the keyboard of a phone
    virtual void keyboardClosed() = 0;
    virtual void keyboardHeight(float points) = 0;
    virtual void pasted(const std::string& text, uint8_t mods) = 0;
    virtual void fullscreenChanged(bool on) = 0;
    virtual void filesLoaded() = 0;
    virtual void pluginAnswer(uint64_t id, bool ok, const std::string& text) = 0;
    virtual void pluginEvent(const std::string& plugin, const std::string& event, const std::string& data) = 0;
};
void open(Ear& ear);   // once, before the functions below
void listen();         // mouse, keys and touches; again for another canvas

struct Picture { double width = 0, height = 0, scale = 1; };   // of the canvas, in points; pixels of a point
Picture picture(bool highDpi, double asked, bool mobile, bool weakGpu, double maxPixels);
bool sizeIs(int width, int height);   // the canvas in whole points
void setPixels(int width, int height);
platform::Insets safeArea();
bool isMobile();

void showKeyboard(bool show, const platform::TextInputArea& area, bool touch);
void setFullscreen(bool on, const std::string& orientation);
void openStorage(const std::string& folder);   // then Ear::filesLoaded
void save();
void copy(const std::string& text);
void openAddress(const std::string& url);
void setTitle(const std::string& text);
std::string graphicsWish();                    // "gfx" of the address
void setPointer(const uint8_t* rgba, int w, int h, int x, int y);   // nullptr: the usual one
bool pointerLocked();
bool lockPointer(bool on);
void restartWithWebGL2();
void freshCanvas();
void showTrouble(bool show);
bool hasPlugin(const std::string& name);
void callPlugin(const std::string& name, const std::string& method, const std::string& args, uint64_t id);

} // namespace nemi::web::page
