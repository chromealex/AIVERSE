// The host side of the operations audio_generate_*, audio_contact_* and audio_sound_* (apps/editor/fledge/sound_ops.fdg), and of speech_* and
// voice_* (voice_ops.fdg).
#pragma once
#include "Workspace.h"
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::editor {
// The answer to a question "sound..." of those operations; nothing for other questions. "kept" of it are texts for the final answer.
std::optional<Json> soundAnswer(Workspace& ws, const std::string& what, const Json& with);
std::optional<Json> soundSpaceAnswer(Workspace& ws, const std::string& what, const Json& with); // SoundSpaceOps.cpp
std::optional<Json> speechAnswer(Workspace& ws, const std::string& what, const Json& with); // "speech..."
std::optional<Json> voiceAnswer(const std::string& what, const Json& with); // "voice..."

// A number as it is, for the operation to round.
Json exactNumber(double v);
std::string wavBase64(const std::vector<int16_t>& pcm, int channels, int rate);
}
