// What every host does the same way with typed text, content paths, pictures and pointers. The rules are Fledge
// (engine/fledge/host_rules.fdg); HostRules.cpp also has those of WindowSettings.h, GraphicsSettings.h, GpuSettings.h,
// WindowPresence.h and android/InputWatchdog.h.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::platform::detail {

// Typed UTF-8: a character as its number, Enter, Tab and Backspace as minus their Key.
std::vector<int32_t> typedText(const std::string& utf8);

bool contentNameInside(const std::string& name);   // no absolute path, no drive, no "..": it stays in the content
// The name in the content of a full path below `root`, "" for any other path.
std::string contentNameBelow(const std::string& path, const std::string& root);
std::string contentFullPath(const std::string& path, const std::string& root);
// Where a content file may be, the best place first; `hosted` and `own` hold the files of "engine/" (may be empty).
std::vector<std::string> contentPlaces(const std::string& name, const std::string& root, const std::string& hosted, const std::string& own);

struct ContentSources {
    std::vector<std::string> urls;
    bool autoDownload = true;
    double waitSeconds = 30;
};
// game.json "packaging"; `more`: addresses with ; between them that come first.
ContentSources contentSources(const std::string& packagingJson, const std::string& more);

// `last` below 0: the first frame. fixed: always 1/60 s.
double frameTime(double now, double last, bool fixed);

// The colours of an RGBA picture; upward: its first row is the lowest one, the result starts with the upper one.
std::vector<uint8_t> pictureColours(const uint8_t* rgba, int width, int height, bool upward);

bool pointerFits(int width, int height, int x, int y);
// RGBA to blue, green, red, alpha with the colours times alpha: what Windows and X11 take.
void pointerPixels(const uint8_t* rgba, uint8_t* out, int width, int height);

// A window dragged at `edge` (WMSZ_* of Windows) keeps its shape. rect: left, top, right, bottom.
void keepWindowShape(int32_t (&rect)[4], int edge, int borderX, int borderY, float aspect);

double memoryLine(const std::string& meminfo, const std::string& name);   // MiB of a line of /proc/meminfo, -1 without it
int heatLevel(int status, bool android);                                   // ThermalState from what the system says

} // namespace nemi::platform::detail
