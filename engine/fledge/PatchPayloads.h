#pragma once
// What a change of a running game asks for: addresses and payloads of engine/livepatch, read by patch_payloads.fdg. Whatever is not exactly as
// described there is refused.
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::fledge {

using PatchBytes = std::span<const std::uint8_t>;

// The numbers of "PREFIX:1:2:3", or nothing.
std::vector<std::uint64_t> patchNumbers(std::string_view target, std::string_view prefix, int many = 1, std::uint64_t most = UINT64_MAX);
// The number of an address of something published: never 0.
std::optional<std::uint64_t> patchPublication(std::string_view target, std::string_view prefix);
std::optional<std::string> patchName(std::string_view target, std::string_view prefix, int most);
std::optional<std::string> patchLookType(std::string_view target);
std::optional<std::string> patchUiPath(std::string_view target);
std::optional<std::pair<std::string, std::size_t>> patchModelPlace(std::string_view target);
bool patchUiText(PatchBytes text);

// Which state of what is shown the change was made for.
struct PatchIdentity { std::uint64_t publication = 0, version = 0; };

enum class PatchValuesKind { Effect, Emission, Spawn, Material };
struct PatchValues : PatchIdentity { std::array<float, 5> at{}; };
std::optional<PatchValues> patchValues(PatchValuesKind kind, PatchBytes payload);

// The documents inside a payload, as texts: what is in them says their owner.
enum class PatchDocument { Program = 4, EffectGraph, Post, PostOutput, PostHdr, PostStack, PostGraph, Texture, Shader };
struct PatchDocuments : PatchIdentity { std::vector<std::string> found; };
std::optional<PatchDocuments> patchDocuments(PatchDocument kind, PatchBytes payload);

// The new block, "null" to clear the layer. Nothing and `why` if it is refused.
std::optional<std::string> patchEntityEffects(PatchBytes payload, std::uint64_t& version, std::string* why);

std::optional<std::string> patchLook(const std::string& old, PatchBytes payload);

struct PatchEntityLook {
    enum What { Keep, Clear, Set };
    What type = Keep, variant = Keep, scale = Keep, materials = Keep;
    int variantIndex = 0;
    std::array<double, 3> size{};
    std::string typeName;
    std::vector<std::pair<std::string, std::string>> slots;   // a slot and its material, "" takes it away
};
std::optional<PatchEntityLook> patchEntityLook(PatchBytes payload);

struct PatchNewTypes {
    struct Thing { std::string type; int owner = 0; double x = 0, z = 0; };
    std::vector<std::pair<std::string, std::string>> types;   // an id and its object
    std::vector<Thing> things;
};
std::optional<PatchNewTypes> patchNewTypes(PatchBytes payload, std::string* why);
std::optional<std::string> patchWithTypes(const std::string& rules, const std::vector<std::string>& ids, const std::vector<std::string>& types,
                                          const std::vector<std::string>& wanted, std::string* why);

// Strokes of a brush on the ground one after the other: ten numbers, then the points (`strokes` in patch_payloads.fdg).
std::optional<std::vector<double>> patchStrokes(PatchBytes payload, std::string* why);

// Files inside a packet.
struct PatchFile { std::string name; PatchBytes bytes; };
std::optional<PatchFile> patchModel(PatchBytes packet);   // the name is the format
std::vector<PatchBytes> patchSounds(PatchBytes packet);
std::optional<std::string> patchMadeSound(PatchBytes packet);
bool patchHasPictures(PatchBytes packet);
struct PatchPictures : PatchIdentity { std::vector<PatchFile> maps; };   // in the order of their names
std::optional<PatchPictures> patchPictures(PatchBytes packet);

} // namespace nemi::fledge
