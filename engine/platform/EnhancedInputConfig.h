// Enhanced Input assets (Unreal Enhanced Input-inspired, not UE asset-format compatible).
// Optional presentation-side JSON config and user rebind profile. Never include from sim logic.
// The rules of the files are Fledge (engine/fledge/input_file.fdg).
#pragma once
#include "Platform.h"
#include "Gamepad.h"
#include "KeyNames.h"
#include "input/InputFlowCore.h"
#include "engine/data/Json.h"
#include "HapticsData.h"
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace nemi::platform::enhanced_config {
namespace ei = nemi::lib::gameplay::inputflow;

// Context names published before the engine dropped genre names. Assets and rebind profiles that still use
// them load under the current name; saving writes the current name.
std::string canonicalContextName(const std::string& name);

struct ContextConfig {
    ei::MappingContext context;
    int priority = 0;
    bool active = true;
};
struct Asset {
    std::vector<ei::Action> actions;
    std::vector<ContextConfig> contexts;
};
struct Rebind {
    std::string context;
    std::uint64_t mappingId = 0;
    ei::Control control;
};
struct Profile {
    std::vector<Rebind> rebindings;
    // Player haptic preference (HapticsData.h: on/off, strength, gamepad / phone). Absent = engine defaults;
    // files without it keep loading and are written back without it.
    std::optional<haptics::Settings> haptics = std::nullopt;
};

namespace detail {
std::string deviceName(ei::Device device);
// Of the controls 0, 1, 2 ... of a device; none where a file has numbers (touches, voice commands).
std::vector<std::string> controlNames(ei::Device device);
Json writeControl(const ei::Control& control);
} // namespace detail

// What is wrong leaves `out` as it was and says where in `error`. From the text of a file it is faster than from its Json.
bool readAsset(const Json& json, Asset& out, std::string* error = nullptr);
bool readAssetText(const std::string& json, Asset& out, std::string* error = nullptr);
Json writeAsset(const Asset& asset);
std::string writeAssetText(const Asset& asset);
bool installAsset(ei::InputFlow& input, const Asset& asset, std::string* error = nullptr);

bool readProfile(const Json& json, Profile& out, std::string* error = nullptr);
bool readProfileText(const std::string& json, Profile& out, std::string* error = nullptr);
Json writeProfile(const Profile& profile);
bool applyProfile(ei::InputFlow& input, const Profile& profile, std::string* error = nullptr);
} // namespace nemi::platform::enhanced_config
