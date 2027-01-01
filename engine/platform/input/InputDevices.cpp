// The host side of touch_motion.fdg, voice_command.fdg and xr_hands.fdg in engine/fledge: fingers, spoken commands and hands as controls.
#include "TouchMotion.h"
#include "VoiceInput.h"
#include "XrInput.h"
#include "engine/fledge/Call.h"
#include "engine/fledge/ReflectBytes.h"

#include <bit>
#include <cstddef>

namespace nemi::lib::gameplay::enhanced {
namespace {

using fledge::detail::GivenTexts;
using fledge::detail::SmallMemory;
using fledge::detail::given;
using fledge::detail::items;
using fledge::detail::text;
using fledge::detail::value;

static_assert(sizeof(TouchMotion::Finger) == sizeof(TouchFinger) && offsetof(TouchMotion::Finger, down) == offsetof(TouchFinger, down));
static_assert(sizeof(TouchMotion::Pair) == sizeof(TouchPair) && offsetof(TouchMotion::Pair, known) == offsetof(TouchPair, known));
static_assert(sizeof(XrGestureConfig) == sizeof(HandRules) && offsetof(XrGestureConfig, offThreshold) == offsetof(HandRules, stop));
static_assert(sizeof(XrGestureState) == sizeof(HandState) && offsetof(XrGestureState, point) == offsetof(HandState, point));

// x, y and z of the joints that the gestures need; `n` stays 0 if one is missing.
struct Places {
    float at[21];
    size_t n = 0;

    explicit Places(const XrHandSkeleton& hand) {
        using J = XrHandJoint;
        if (!hand.tracked || !hand[J::MiddleMetacarpal].pose.valid || !hand[J::IndexProximal].pose.valid) return;
        float* to = at;
        for (const J j : {J::Palm, J::Wrist, J::ThumbTip, J::IndexTip, J::MiddleTip, J::RingTip, J::LittleTip}) {
            const XrPose& pose = hand[j].pose;
            if (!pose.valid) return;
            *to++ = pose.position.x;
            *to++ = pose.position.y;
            *to++ = pose.position.z;
        }
        n = 21;
    }
    auto row() const { return items(std::span(at, n)); }
};

XrGestureState state(const HandState& s) { return std::bit_cast<XrGestureState>(s); }

} // namespace

void TouchMotion::step(InputFlow& input, Kind kind, std::int64_t id, float x, float y) {
    const TouchStep s = nemi_fdg_touch_step(items(std::span(fingers_)), items(std::span(&pair_, 1)), int32_t(kind), id, x, y);
    if (s.place < 0) return;
    if (kind != Kind::Begin) input.addDeltas({Device::Touch, 1, s.place}, std::array{s.x, s.y});
    if (kind != Kind::Move) input.setControl({Device::Touch, 0, s.place}, kind == Kind::Begin ? 1.f : 0.f);
    else if (pair_.known) input.addDeltas({Device::Touch, 3, 0}, std::array{s.pinch, s.pair_x, s.pair_y, s.twist});
}

std::string normalizeSpeech(std::string_view in) {
    const SmallMemory memory;
    return text(nemi_fdg_voice_normalize(given(in)));
}

std::optional<int> speechNumber(const std::vector<std::string>& words, std::size_t at, std::size_t& used) {
    const VoiceNumber n = nemi_fdg_voice_number(GivenTexts(words), int32_t(std::min(at, words.size())));
    if (n.value < 0) return std::nullopt;
    used = std::size_t(n.words);
    return n.value;
}

bool VoiceGrammar::add(VoiceCommand command, std::string* error) {
    const auto fail = [&](std::string why) { if (error) *error = std::move(why); return false; };
    if (command.id < 0 || command.id > 4095) return fail("voice command id must be 0..4095");
    if (command.name.empty() || command.patterns.empty()) return fail("voice command needs a name and patterns");
    for (const VoiceCommand& c : commands_) if (c.id == command.id || c.name == command.name) return fail("duplicate voice command " + command.name);
    std::vector<std::string> sentences;
    for (const std::string& p : command.patterns) {
        const SmallMemory memory;
        const auto ready = nemi_fdg_voice_ready(given(p));
        if (ready.ptr[0].len) return fail(text(ready.ptr[0]));
        sentences.push_back(text(ready.ptr[1]));
    }
    for (std::string& s : sentences) sentences_.push_back({std::move(s), int(commands_.size())});
    commands_.push_back(std::move(command));
    return true;
}

std::optional<VoiceMatch> VoiceGrammar::match(std::string_view said) const {
    GivenTexts patterns;
    for (const Sentence& s : sentences_) patterns.list.push_back(given(s.text));
    const SmallMemory memory;
    const auto bytes = nemi_fdg_voice_find(patterns, given(said));
    fledge::ReflectReader r{bytes.ptr, size_t(bytes.len)};
    const auto pattern = r.number<int32_t>();
    if (pattern < 0) return std::nullopt;
    const VoiceCommand& c = commands_[size_t(sentences_[size_t(pattern)].command)];
    VoiceMatch m{c.id, c.name, {}, r.number<float>()};
    std::vector<std::string> names(r.count());
    for (std::string& name : names) name = r.word();
    r.count();
    for (const std::string& name : names) m.slots[name] = r.word();
    return m;
}

const VoiceCommand* VoiceGrammar::command(int id) const {
    for (const VoiceCommand& c : commands_) if (c.id == id) return &c;
    return nullptr;
}

XrGestureState evaluateHandGestures(const XrHandSkeleton& hand, const XrGestureConfig& rules, const XrGestureState& previous) {
    return state(nemi_fdg_hand_gestures(Places(hand).row(), value(rules), value(previous)));
}

void XrInput::submit(const XrFrame& frame) {
    frame_ = frame;
    for (int h = 0; h < 2; ++h) {
        auto& pad = frame_.controllers[std::size_t(h)];
        const auto& hand = frame_.hands[std::size_t(h)];
        auto& gesture = gestures_[std::size_t(h)];
        if (!pad.active) { pad.buttons.fill(0); pad.axes.fill(0); }
        auto buttons = pad.buttons;
        auto axes = pad.axes;
        gesture = state(nemi_fdg_hand_controls(Places(hand).row(), value(options_.gestures), value(gesture), pad.active, hand.tracked,
                                               options_.handsDriveControllerControls, items(std::span(buttons)), items(std::span(axes))));
        input_.setControls(Device::XrButton, h, buttons);
        input_.setControls(Device::XrAxis, h, axes);
    }
}

} // namespace nemi::lib::gameplay::enhanced
