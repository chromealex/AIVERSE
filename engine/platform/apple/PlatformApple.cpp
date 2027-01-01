// What macOS and iOS have in common: the clipboard and links. The calls of the system are Fledge (engine/platform/apple/fledge/apple/small.fdg).
#include "engine/platform/apple/AppleCalls.h"

namespace nemi::platform {

std::string clipboardText() { return apple::text(nemi_apple_fdg_clipboard()); }
void setClipboardText(const std::string& s) { nemi_apple_fdg_copy_text(apple::given(s)); }
bool openUrl(const std::string& url) { return detail::urlAllowed(url) && nemi_apple_fdg_open_link(apple::given(url)); }

#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
bool setClipboardPng(const std::vector<uint8_t>& png) {
    if (png.empty() || png.size() > 32u * 1024u * 1024u) return false;
    return nemi_apple_fdg_copy_png(const_cast<uint8_t*>(png.data()), int64_t(png.size()));
}
#endif

} // namespace nemi::platform
