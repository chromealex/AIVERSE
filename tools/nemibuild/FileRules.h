// Per-file build settings (game.json "packaging.files", set from the editor's Build window): leave a file out, choose its zstd level,
// shrink an image or compress it for the target. apps/editor/fledge/BuildFiles.h reads the rules. A compressed image is a KTX2 under
// the same name, which the loader of model and material textures reads; sprites, UI and particles need their PNG.
#pragma once
#include <string>
#include <vector>
#include "engine/data/Json.h"
#include "engine/pack/PackWriter.h"

namespace nemi::build {

// Texture compression context: encoder (findAstcenc()), cache of encoded files keyed by content + settings.
struct TextureCompressContext {
    std::string encoder, cacheDir, tmpDir, quality = "medium";
};

struct FileRulesReport {
    struct Item { std::string path, what; uint64_t before = 0, after = 0; };
    std::vector<Item> items;
    std::vector<std::string> warnings;
};

// Applies exclusions and image resizing to the inputs of `w` and returns the zstd level rules
// for WriteOptions::levelRules. A rule that makes no sense is an error. Deterministic (same input bytes -> same output bytes).
// `fixedImages`: sprite sheets and tile atlases, whose frames are addressed in pixels; they are
// never resized (a warning says so).
bool applyFileRules(pack::PackWriter& w, const std::string& game, const std::string& target, std::vector<std::pair<std::string, int>>& levelRules,
                    FileRulesReport& report, std::string* error, const std::vector<std::string>& fixedImages = {},
                    const TextureCompressContext* compress = nullptr);

} // namespace nemi::build
