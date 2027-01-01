// The host side of engine/fledge/xr_runtime.fdg.
#include "engine/xr/OpenXrBindings.h"

#include "engine/fledge/Call.h"
#include "engine/xr/XrHaptics.h"

#include <algorithm>
#include <deque>
#include <string>
#include <vector>

namespace nemi::xr {
namespace {

namespace fc = fledge::detail;

std::vector<std::string_view> parts(std::string_view text, char by) {
    std::vector<std::string_view> out;
    for (std::size_t at = 0; at <= text.size();) {
        const std::size_t to = std::min(text.find(by, at), text.size());
        out.push_back(text.substr(at, to - at));
        at = to + 1;
    }
    return out;
}

struct Tables {
    std::string words, lines, names;
    std::vector<std::string_view> extensions;
    std::vector<OpenXrActionInfo> actions;
    std::vector<std::vector<OpenXrBinding>> bindings;
    std::vector<OpenXrProfile> profiles;
    std::deque<std::string> paths;  // so that views of them stay good

    Tables() {
        const fc::ThreadMemory memory;
        words = fc::text(nemi_fdg_openxr_actions());
        names = fc::text(nemi_fdg_openxr_extensions());
        lines = fc::text(nemi_fdg_openxr_profiles());
        extensions = parts(names, '|');
        const auto w = parts(words, '|');
        for (std::size_t i = 0; i + 2 < w.size(); i += 3) actions.push_back({w[i], w[i + 1], kind(w[i + 2])});
        const auto each = parts(lines, '\n');
        bindings.reserve(each.size());
        for (const std::string_view line : each) {
            const auto p = parts(line, ' ');
            auto& list = bindings.emplace_back();
            for (std::size_t i = 2; i < p.size(); ++i) {
                std::string_view name = p[i].substr(0, p[i].find('='));
                std::uint8_t hands = kBothHands;
                if (name.size() > 1 && name[1] == ':') {
                    hands = name[0] == 'L' ? kLeftHand : kRightHand;
                    name.remove_prefix(2);
                }
                const auto a = std::find_if(actions.begin(), actions.end(), [&](const OpenXrActionInfo& x) { return x.name == name; });
                if (a == actions.end()) continue;
                list.push_back({OpenXrAction(a - actions.begin()), hands, kept("/", p[i].substr(p[i].find('=') + 1))});
            }
            profiles.push_back({kept("/interaction_profiles/", p[0]), p[1] == "-" ? std::string_view{} : p[1], list});
        }
    }

    static OpenXrActionKind kind(std::string_view word) {
        return word == "float" ? OpenXrActionKind::Float : word == "bool" ? OpenXrActionKind::Boolean : word == "vector" ? OpenXrActionKind::Vector2
               : word == "pose" ? OpenXrActionKind::Pose : OpenXrActionKind::Haptic;
    }
    std::string_view kept(const char* before, std::string_view text) { return paths.emplace_back(before + std::string(text)); }
};

const Tables& tables() {
    static const Tables all;
    return all;
}

} // namespace

std::span<const OpenXrActionInfo> openXrActions() { return tables().actions; }
std::span<const OpenXrProfile> openXrProfiles() { return tables().profiles; }
std::span<const std::string_view> openXrInputExtensions() { return tables().extensions; }

void openXrPad(std::span<const float, 2 * std::size_t(OpenXrAction::Count)> values, std::span<float> buttons, std::span<float> axes) {
    nemi_fdg_openxr_pad(fc::items(values), fc::items(buttons), fc::items(axes));
}

OpenXrBuzz openXrBuzz(float amplitude, float seconds, float frequencyHz) {
    const HandBuzz b = nemi_fdg_xr_buzz(amplitude, seconds, frequencyHz);
    return {b.nanos, b.strength, b.pitch};
}

XrHandBuzz xrHandBuzz(float heavy, float light, float lowHz, float highHz) {
    const auto b = nemi_fdg_xr_blend(heavy, light, lowHz, highHz);
    return {b.x, b.y};
}

int xrFreeSlot(unsigned used, int most) { return nemi_fdg_xr_free_slot(int32_t(used), most); }

} // namespace nemi::xr
