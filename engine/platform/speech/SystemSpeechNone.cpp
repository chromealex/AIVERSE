// No system text-to-speech on this platform yet: the screen reader uses the engine voice (VOCE).
#include "engine/platform/SystemSpeech.h"

namespace nemi::platform {
bool systemSpeechAvailable() { return false; }
bool systemSpeak(const std::string&, const std::string&, bool) { return false; }
void systemSpeechStop() {}
bool systemScreenReaderActive() { return false; }
} // namespace nemi::platform
