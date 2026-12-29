// Linux: speech-dispatcher through its program `spd-say` when it is installed (the voice Orca uses), in Fledge
// (engine/system/fledge/speech_linux.fdg). The Orca state is not queried (systemScreenReaderActive() == false).
#include "engine/platform/SystemSpeech.h"
#include "engine/system/fledge/Glue.h"

#include <cstdlib>

namespace nemi::platform {
using namespace native;

namespace {
int64_t g_running[16];   // programs that were started and may not have ended
}

bool systemSpeechAvailable() {
    static const bool there = [] {
        const Memory memory;
        const char* path = std::getenv("PATH");
        return nemi_system_fdg_speech_there(given(std::string(path ? path : "/usr/bin:/bin")));
    }();
    return there;
}
bool systemSpeak(const std::string& text, const std::string& lang, bool interrupt) {
    if (!systemSpeechAvailable() || text.empty()) return false;
    const Memory memory;
    return nemi_system_fdg_speech_say({g_running, 16}, given(text), given(lang.substr(0, 2)), interrupt);
}
void systemSpeechStop() {
    const Memory memory;
    if (systemSpeechAvailable()) nemi_system_fdg_speech_stop({g_running, 16});
}
bool systemScreenReaderActive() { return false; }
} // namespace nemi::platform
