// Names of assets in the texts of a project (asset_names.fdg) and rows of a message that has a limit (studio_layers.fdg).
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// Views into `text`.
std::vector<std::string_view> namedAssets(std::string_view text);       // after every "content/"
std::vector<std::string_view> namedBesideModel(std::string_view text);  // in "uri" of a .gltf

struct Mention {
    int line;
    std::string_view shown;
};
std::vector<Mention> assetMentions(std::string_view text, std::string_view name, size_t most);

// How many rows of each list stay in a message of `most` bytes; `counts` has the lengths of the lists in `sizes`.
std::vector<int> rowsThatFit(std::span<const int> sizes, std::span<const int> counts, size_t used, size_t most);

} // namespace nemi::fledge
