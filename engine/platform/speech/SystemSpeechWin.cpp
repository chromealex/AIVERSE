// Windows: SAPI 5 (the voices from Settings > Time & language > Speech) and the state of Narrator, in Fledge
// (engine/system/fledge/speech_windows.fdg). COM is initialised on first use on the calling (owner) thread.
#include "engine/platform/SystemSpeech.h"
#include "engine/system/fledge/Glue.h"

namespace nemi::platform {
using namespace native;

namespace {
int64_t g_voice[2];
}

bool systemSpeechAvailable() {
    const Memory memory;
    return nemi_system_fdg_sapi_there({g_voice, 2});
}
bool systemSpeak(const std::string& text, const std::string&, bool interrupt) {
    const Memory memory;
    return nemi_system_fdg_sapi_say({g_voice, 2}, given(text), interrupt);
}
void systemSpeechStop() {
    const Memory memory;
    nemi_system_fdg_sapi_stop({g_voice, 2});
}
bool systemScreenReaderActive() {
    const Memory memory;
    return nemi_system_fdg_windows_reader();
}
} // namespace nemi::platform
