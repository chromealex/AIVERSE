// LENS camera presets: named starting points for the camera blocks (data only, no code paths per preset).
// A block picks one with "preset": "<name>"; its own keys go on top. Each preset is written in the keys of the
// block it belongs to (CameraBehavior.h): overhead = game.json "camera", follow = directControl.camera / a map's
// "camera", chase / firstPerson = the actor client blocks. Names describe the framing, not a game.
#pragma once
#include <string>
#include <vector>
#include "Json.h"

namespace nemi::render {

// The presets as JSON, and the body that one belongs to (overhead / follow / chase / firstPerson, "" if there is none):
// engine/fledge/camera_blocks.fdg.
std::string cameraPresetsText();
std::string cameraPresetBody(const std::string& name);

inline const Json& cameraPresets() {
    static const Json presets = Json::parse(cameraPresetsText());
    return presets;
}
inline std::vector<std::string> cameraPresetNames() {
    std::vector<std::string> out;
    for (const auto& [name, value] : cameraPresets().members()) out.push_back(name);
    return out;
}
// The block with its preset expanded: the preset's keys, then the block's own keys on top (nested objects such as
// "speedZoom" are replaced whole). Unknown preset: the block alone, error set.
inline Json resolveCameraPreset(const Json& block, std::string* error = nullptr) {
    if (!block.isObject() || !block["preset"].isString()) return block;
    const std::string name = block["preset"].str();
    Json out = Json::object();
    if (const Json& p = cameraPresets()[name]; p.isObject()) out = p;
    else if (error) *error = "camera: unknown preset '" + name + "'";
    for (const auto& [k, v] : block.members()) if (k != "preset") out.set(k, v);
    return out;
}
} // namespace nemi::render
