// Nemi InputFlow · voice. Spoken commands become ordinary InputFlow controls.
//
// A platform speech recognizer (OS service, browser, phone) delivers text; this header never records audio. A
// VoiceGrammar matches the final transcript against registered commands with slots ("use {qty:number} {item:text}")
// and VoiceInput injects a one-frame pulse on Control{Device::Voice, commandId, localUser}. Actions, contexts,
// triggers, consumption and rebinding then work exactly as for keys or buttons, and the matched slots stay available
// to presentation code through VoiceInput::last(). Partial results, low confidence, an unavailable microphone and a
// canceled utterance inject nothing. Presentation-only: ECS receives validated Commands built from Actions.
// The words are Fledge (engine/fledge/voice_command.fdg).
#pragma once

#include "EnhancedInputCore.h"

#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::lib::gameplay::enhanced {

// Lower-case ASCII and Cyrillic (UTF-8), ё → е, every non-letter/digit becomes a single space.
std::string normalizeSpeech(std::string_view in);

// "12", "twelve", "двенадцать", "twenty one", "двадцать пять" → value; consumes 1 or 2 words.
std::optional<int> speechNumber(const std::vector<std::string>& words, std::size_t at, std::size_t& used);

struct VoiceCommand {
    int id = 0;              // Control code; stable for rebinding, 0..4095
    std::string name;        // e.g. "stock_use"
    std::vector<std::string> patterns; // "use {qty:number} {item:text}", "списать {qty:number} {item:text}"
};
struct VoiceMatch {
    int id = 0;
    std::string name;
    std::map<std::string, std::string> slots; // slot name → normalized text (numbers as decimal digits)
    float value = 1;                          // first number slot, else 1; becomes the control value
};
enum class VoiceStatus : std::uint8_t { Matched, NoMatch, Partial, LowConfidence, Unavailable, Canceled };

class VoiceGrammar {
public:
    // Patterns: literal words and slots {name:number|word|text}; a text slot must be last. Returns false with a
    // message for duplicates, bad IDs or malformed patterns; the grammar is unchanged on failure.
    bool add(VoiceCommand command, std::string* error = nullptr);
    // First command (registration order) whose pattern matches the whole utterance.
    std::optional<VoiceMatch> match(std::string_view text) const;
    const VoiceCommand* command(int id) const;
    const std::vector<VoiceCommand>& commands() const { return commands_; }

private:
    struct Sentence { std::string text; int command; };
    std::vector<VoiceCommand> commands_;
    std::vector<Sentence> sentences_;   // of all commands, ready for voice_command.fdg
};

// Bridges recognizer results into one InputFlow. One instance per local user (deviceIndex).
class VoiceInput {
public:
    VoiceInput(InputFlow& input, const VoiceGrammar& grammar, float minConfidence = 0.5f, int localUser = 0)
        : input_(input), grammar_(grammar), minConfidence_(minConfidence), user_(localUser) {}

    // Recognizer callback. Only a final transcript with enough confidence that matches a command reaches InputFlow.
    VoiceStatus heard(std::string_view text, float confidence, bool final) {
        if (!final) return VoiceStatus::Partial;
        if (!(confidence >= minConfidence_)) return VoiceStatus::LowConfidence;
        auto m = grammar_.match(text);
        if (!m) return VoiceStatus::NoMatch;
        input_.addDelta({Device::Voice, m->id, user_}, m->value);
        last_[m->id] = *m;
        return VoiceStatus::Matched;
    }
    // The microphone could not be opened or the user aborted the utterance: nothing reaches InputFlow, and a voice
    // pulse still pending from this user is dropped so no Action fires afterwards.
    VoiceStatus unavailable() { input_.cancelDevices({Device::Voice}, user_); return VoiceStatus::Unavailable; }
    VoiceStatus canceled() { input_.cancelDevices({Device::Voice}, user_); return VoiceStatus::Canceled; }
    // Slots of the latest match of a command, for presentation code handling the Action.
    const VoiceMatch* last(int id) const {
        auto it = last_.find(id);
        return it == last_.end() ? nullptr : &it->second;
    }

private:
    InputFlow& input_;
    const VoiceGrammar& grammar_;
    float minConfidence_;
    int user_;
    std::map<int, VoiceMatch> last_;
};

} // namespace nemi::lib::gameplay::enhanced
