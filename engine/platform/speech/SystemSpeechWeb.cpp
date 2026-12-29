// Web: the voice of the browser (speechSynthesis), called by Fledge (engine/platform/web/fledge/web/devices.fdg). Browsers do not tell a page
// whether a screen reader runs (systemScreenReaderActive() == false).
#include "engine/platform/SystemSpeech.h"
#include "engine/platform/web/fledge/generated/nemi_web_fdg.h"

namespace nemi::platform {

bool systemSpeechAvailable() { return nemi_web_fdg_voice(); }
bool systemSpeak(const std::string& text, const std::string& lang, bool interrupt) {
    if (text.empty() || !systemSpeechAvailable()) return false;
    nemi_web_fdg_say({text.data(), int64_t(text.size())}, {lang.data(), int64_t(lang.size())}, interrupt);
    return true;
}
void systemSpeechStop() { nemi_web_fdg_hush(); }
bool systemScreenReaderActive() { return false; }

} // namespace nemi::platform
