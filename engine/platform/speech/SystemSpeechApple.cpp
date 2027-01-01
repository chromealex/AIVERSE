// macOS and iOS: AVSpeechSynthesizer with the system's voice for the language, and whether VoiceOver runs. The calls of the system are Fledge
// (engine/platform/apple/fledge/apple/small.fdg).
#include "engine/platform/SystemSpeech.h"
#include "engine/platform/apple/AppleCalls.h"

namespace nemi::platform {
namespace {
void* speaker() {
    static void* const s = nemi_apple_fdg_new_speaker();
    return s;
}
} // namespace

bool systemSpeechAvailable() { return true; }
bool systemSpeak(const std::string& text, const std::string& lang, bool interrupt) {
    return !text.empty() && nemi_apple_fdg_say(speaker(), apple::given(text), apple::given(lang), interrupt);
}
void systemSpeechStop() { nemi_apple_fdg_hush(speaker()); }
bool systemScreenReaderActive() { return nemi_apple_fdg_reads_screen(); }
} // namespace nemi::platform
