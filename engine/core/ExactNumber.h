// The shortest text that gives the same double again, for JSON.
#pragma once
#include <charconv>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace nemi {
inline std::string exactNumber(double v) {
    char text[32];
#if defined(__APPLE__)
    // std::to_chars of a double came with macOS 13.3 and iOS 16.3; the engine runs on older ones.
    for (int digits = 15; digits <= 17; ++digits) {
        std::snprintf(text, sizeof text, "%.*g", digits, v);
        if (std::strtod(text, nullptr) == v) break;
    }
    for (char& c : text) {
        if (!c) break;
        if (c == ',') c = '.';   // of a locale
    }
    return text;
#else
    return {text, std::to_chars(text, text + sizeof text, v).ptr};
#endif
}
} // namespace nemi
