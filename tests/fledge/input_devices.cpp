// Ready-made actions, fingers, spoken commands and the hands of a headset (engine/fledge/input_presets.fdg, touch_motion.fdg,
// voice_command.fdg, xr_hands.fdg) give for random cases the digest of the C++ that the Fledge code took the place of.
#include "engine/platform/EnhancedInputAdapter.h"
#include "engine/platform/EnhancedInputPresets.h"
#include "engine/platform/input/VoiceInput.h"
#include "engine/platform/input/XrInput.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
using namespace nemi;
namespace ei = nemi::lib::gameplay::enhanced;
namespace pf = nemi::platform;

static uint64_t seed, digest = 14695981039346656037ull;
static uint64_t below(uint64_t n) {
    uint64_t z = (seed += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return (z ^ (z >> 31)) % n;
}
static float between(float a, float b) { return a + (b - a) * (float(below(4097)) / 4096.f); }
static void add(uint64_t x) { for (int i = 0; i < 8; ++i) { digest ^= x >> (i * 8) & 255; digest *= 1099511628211ull; } }
static void add(const std::string& s) { add(uint64_t(s.size())); for (const char c : s) { digest ^= uint8_t(c); digest *= 1099511628211ull; } }
static void add(float f) { uint32_t bits; f += 0.f; std::memcpy(&bits, &f, 4); add(uint64_t(bits)); }
// Angles and distances come from the C library, whose last digit differs from system to system.
static void about(float f) { add(uint64_t(std::llround(double(f) * 256))); }

static void presets() {
    for (const auto& asset : {pf::enhanced_presets::characterReference(), pf::enhanced_presets::unitsReference(), pf::enhanced_presets::xrReference()})
        add(pf::enhanced_config::writeAsset(asset).dump(-1));
}

static void touches() {
    ei::InputFlow input;
    ei::MappingContext all{"All"};
    for (int code = 0; code < 7; ++code)
        for (int finger = 0; finger < (code < 3 ? 32 : 1); ++finger) {
            const std::string name = "t" + std::to_string(code) + "." + std::to_string(finger);
            input.defineAction({name, ei::ValueType::Axis1D});
            all.bind(name, {ei::Device::Touch, code, finger});
        }
    input.registerContext(all);
    input.activateContext("All");
    pf::InputFlowAdapter adapter(input);
    float x[40] = {}, y[40] = {};
    for (int step = 0; step < 6000; ++step) {
        const int many = step < 5000 ? 4 : 40;
        const int finger = int(below(uint64_t(many)));
        const uint64_t what = below(20);
        pf::Event e;
        e.type = what < 4 ? pf::EventType::TouchBegin : what < 16 ? pf::EventType::TouchMove : what < 18 ? pf::EventType::TouchEnd : pf::EventType::TouchCancel;
        x[finger] += float(int(below(65)) - 32) / 4;
        y[finger] += float(int(below(65)) - 32) / 4;
        e.x = x[finger];
        e.y = y[finger];
        e.touchId = int64_t(finger) * 7919 % 41 - 20;
        adapter.onEvent(e);
        if (!below(300)) adapter.cancelTouch();
        if (below(3)) continue;
        for (const auto& event : input.update(1.f / 60)) {
            add(event.action);
            add(uint64_t(event.phase));
            about(event.value.x);
        }
    }
}

static std::string word() {
    static const char* const list[] = {"use", "Use,", "two", "ДВЕ", "двадцать", "пять", "Ёлки", "ёж", "17", "1234567", "twenty", "one", "door", "open",
                                       "日本", "eleven", "одна", "ноль", "!?", "ninety", "nineteen", "девяносто", "\xD7\x90", "\u00e9t\u00e9", "A-b", "007"};
    return list[below(26)];
}

static void voices() {
    static const char* const parts[] = {"use", "Open", "{n:number}", "{w:word}", "{t:text}", "{m:number}", "door", "ёж", "два", "{:number}", "{q}", "{a:b}", "a-b", "!", "{n:word}"};
    for (int round = 0; round < 1500; ++round) {
        ei::VoiceGrammar grammar;
        for (uint64_t i = 0, n = 1 + below(5); i < n; ++i) {
            ei::VoiceCommand c;
            c.id = int(below(30) ? i : below(5000));
            c.name = below(30) ? "c" + std::to_string(i) : "c0";
            for (uint64_t p = 0, m = below(20) ? 1 + below(3) : 0; p < m; ++p) {
                std::string s;
                for (uint64_t k = 0, z = below(20) ? 1 + below(4) : 0; k < z; ++k) {
                    if (k) s += below(9) ? " " : "  ";
                    s += parts[below(8) ? below(9) : below(15)];
                }
                c.patterns.push_back(s);
            }
            std::string why;
            add(uint64_t(grammar.add(c, &why)));
            add(why);
        }
        for (int k = 0; k < 12; ++k) {
            std::string said;
            for (uint64_t w = 0, n = below(6); w < n; ++w) {
                said += word();
                said += below(9) ? " " : " , ";
            }
            add(ei::normalizeSpeech(said));
            const auto m = grammar.match(said);
            add(uint64_t(m ? m->id + 1 : 0));
            if (!m) continue;
            add(m->name);
            add(m->value);
            for (const auto& [name, text] : m->slots) { add(name); add(text); }
        }
    }
    for (int i = 0; i < 3000; ++i) {
        std::vector<std::string> words;
        for (uint64_t k = 0, n = below(4); k < n; ++k) words.push_back(ei::normalizeSpeech(word()));
        std::size_t used = 0;
        const auto n = ei::speechNumber(words, below(3), used);
        add(uint64_t(n ? *n + 1 : 0));
        add(uint64_t(used));
    }
}

static void hands() {
    ei::InputFlow input;
    ei::MappingContext all{"All"};
    for (int hand = 0; hand < 2; ++hand) {
        for (int i = 0; i < int(ei::XrButton::Count); ++i) {
            const std::string name = "b" + std::to_string(hand) + "." + std::to_string(i);
            input.defineAction({name, ei::ValueType::Boolean});
            all.bind(name, {ei::Device::XrButton, i, hand});
        }
        for (int i = 0; i < int(ei::XrAxis::Count); ++i) {
            const std::string name = "a" + std::to_string(hand) + "." + std::to_string(i);
            input.defineAction({name, ei::ValueType::Axis1D});
            all.bind(name, {ei::Device::XrAxis, i, hand});
        }
    }
    input.registerContext(all);
    input.activateContext("All");
    for (const bool drive : {true, false}) {
        ei::XrInputOptions options;
        options.handsDriveControllerControls = drive;
        ei::XrInput xr(input, options);
        ei::XrFrame frame;
        for (int step = 0; step < 3000; ++step) {
            for (int h = 0; h < 2; ++h) {
                auto& hand = frame.hands[size_t(h)];
                hand.tracked = below(12) != 0;
                const float bent = between(0, 1.2f), pinch = between(0, 0.06f), point = float(below(2));
                for (auto& j : hand.joints) {
                    j.pose.valid = below(600) != 0;
                    j.pose.position = {between(-0.01f, 0.01f), between(-0.01f, 0.01f), between(-0.01f, 0.01f)};
                }
                const auto at = [&](ei::XrHandJoint j) -> ei::XrVec3& { return hand[j].pose.position; };
                at(ei::XrHandJoint::Wrist).z += 0.05f;
                for (const auto j : {ei::XrHandJoint::MiddleTip, ei::XrHandJoint::RingTip, ei::XrHandJoint::LittleTip}) at(j).z -= 0.15f * (1 - bent) + 0.05f;
                at(ei::XrHandJoint::IndexTip).z -= point > 0 ? 0.16f : 0.15f * (1 - bent) + 0.05f;
                at(ei::XrHandJoint::ThumbTip) = at(ei::XrHandJoint::IndexTip);
                at(ei::XrHandJoint::ThumbTip).x += pinch;
                auto& pad = frame.controllers[size_t(h)];
                pad.active = below(3) == 0;
                for (float& b : pad.buttons) b = between(0, 1);
                for (float& a : pad.axes) a = between(-1, 1);
            }
            xr.submit(frame);
            for (int h = 0; h < 2; ++h) {
                const auto& g = xr.gesture(ei::XrHand(h));
                about(g.pinchStrength);
                about(g.grabStrength);
                for (const float c : g.curl) about(c);
                add(uint64_t(g.pinch) * 4 + uint64_t(g.grab) * 2 + uint64_t(g.point));
            }
            for (const auto& event : input.update(1.f / 72)) {
                add(event.action);
                add(uint64_t(event.phase));
                about(event.value.x);
            }
            if (!below(200)) xr.focusLost();
        }
    }
}

int main() {
    uint64_t parts[4];
    int i = 0;
    for (const auto part : {presets, touches, voices, hands}) {
        seed = uint64_t(i + 1);
        part();
        parts[i++] = digest;
    }
    std::printf("input devices %016llx %016llx %016llx %016llx\n", static_cast<unsigned long long>(parts[0]), static_cast<unsigned long long>(parts[1]),
                static_cast<unsigned long long>(parts[2]), static_cast<unsigned long long>(parts[3]));
    constexpr uint64_t kBefore = 0x902efa684c30bd9full;
    return digest == kBefore ? 0 : 1;
}
