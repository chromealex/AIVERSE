#include "engine/fledge/PatchPayloads.h"

#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {
using namespace detail;

fl_str textOf(PatchBytes b) { return given({reinterpret_cast<const char*>(b.data()), b.size()}); }
void keep(void* user, fl_str s) { static_cast<std::vector<std::string>*>(user)->push_back(text(s)); }
std::optional<std::string> unlessEmpty(std::string s) { return s.empty() ? std::nullopt : std::optional(std::move(s)); }

bool refused(int32_t failed, std::string* why) {
    if (failed && why) { const char* said = nemi_fdg_error(); *why = said ? said : "refused"; }
    return failed != 0;
}

// Pairs of a start and a length.
std::vector<PatchBytes> filesOf(PatchBytes packet, const fl_arr_long& places) {
    std::vector<PatchBytes> out;
    for (int64_t i = 0; i + 1 < places.len; i += 2) out.push_back(packet.subspan(size_t(places.ptr[i]), size_t(places.ptr[i + 1])));
    return out;
}
} // namespace

std::vector<std::uint64_t> patchNumbers(std::string_view target, std::string_view prefix, int many, std::uint64_t most) {
    const ThreadMemory memory;
    return copiedAs<std::uint64_t>(nemi_fdg_patch_numbers(given(target), given(prefix), many, int64_t(most)));
}

std::optional<std::uint64_t> patchPublication(std::string_view target, std::string_view prefix) {
    const auto n = patchNumbers(target, prefix);
    return n.empty() || !n[0] ? std::nullopt : std::optional(n[0]);
}

std::optional<std::string> patchName(std::string_view target, std::string_view prefix, int most) {
    const ThreadMemory memory;
    return unlessEmpty(text(nemi_fdg_patch_after(given(target), given(prefix), most)));
}

std::optional<std::string> patchLookType(std::string_view target) {
    const ThreadMemory memory;
    return unlessEmpty(text(nemi_fdg_patch_look_type(given(target))));
}

std::optional<std::string> patchUiPath(std::string_view target) {
    const ThreadMemory memory;
    return unlessEmpty(text(nemi_fdg_patch_ui_path(given(target))));
}

std::optional<std::pair<std::string, std::size_t>> patchModelPlace(std::string_view target) {
    const ThreadMemory memory;
    int32_t index = 0;
    auto type = text(nemi_fdg_patch_model_place(given(target), {&index, 1}));
    if (type.empty()) return {};
    return std::pair(std::move(type), size_t(index));
}

bool patchUiText(PatchBytes b) {
    const ThreadMemory memory;
    return nemi_fdg_patch_is_ui_text(items(b));
}

std::optional<PatchValues> patchValues(PatchValuesKind kind, PatchBytes payload) {
    const ThreadMemory memory;
    int64_t ids[2] = {};
    PatchValues out;
    if (!nemi_fdg_patch_values(int32_t(kind), textOf(payload), {ids, 2}, {out.at.data(), int64_t(out.at.size())})) return {};
    out.publication = uint64_t(ids[0]); out.version = uint64_t(ids[1]);
    return out;
}

std::optional<PatchDocuments> patchDocuments(PatchDocument kind, PatchBytes payload) {
    const ThreadMemory memory;
    int64_t ids[2] = {};
    PatchDocuments out;
    if (!nemi_fdg_patch_documents(int32_t(kind), textOf(payload), {ids, 2}, {keep, &out.found})) return {};
    out.publication = uint64_t(ids[0]); out.version = uint64_t(ids[1]);
    return out;
}

std::optional<std::string> patchEntityEffects(PatchBytes payload, std::uint64_t& version, std::string* why) {
    const ThreadMemory memory;
    int64_t v = 0;
    fl_str block{};
    if (refused(nemi_fdg_patch_entity_effects(textOf(payload), {&v, 1}, &block), why)) return {};
    version = uint64_t(v);
    return text(block);
}

std::optional<std::string> patchLook(const std::string& old, PatchBytes payload) {
    const ThreadMemory memory;
    return unlessEmpty(text(nemi_fdg_patch_look(given(old), textOf(payload))));
}

std::optional<PatchEntityLook> patchEntityLook(PatchBytes payload) {
    const ThreadMemory memory;
    std::array<double, 8> n{};
    std::vector<std::string> found;
    if (!nemi_fdg_patch_entity_look(textOf(payload), {n.data(), int64_t(n.size())}, {keep, &found})) return {};
    using What = PatchEntityLook::What;
    PatchEntityLook out{What(int(n[0])), What(int(n[1])), What(int(n[3])), What(int(n[7])), int(n[2]), {n[4], n[5], n[6]}, std::move(found[0]), {}};
    for (size_t i = 1; i + 1 < found.size(); i += 2) out.slots.emplace_back(std::move(found[i]), std::move(found[i + 1]));
    return out;
}

std::optional<PatchNewTypes> patchNewTypes(PatchBytes payload, std::string* why) {
    const ThreadMemory memory;
    std::vector<std::string> found;
    fl_arr_f64 n{};
    if (refused(nemi_fdg_patch_new_types(textOf(payload), {keep, &found}, &n), why)) return {};
    PatchNewTypes out;
    const size_t many = size_t(n.ptr[0]);
    for (size_t i = 0; i < many; ++i) out.types.emplace_back(std::move(found[2 * i]), std::move(found[2 * i + 1]));
    const double* at = n.ptr + 1;
    for (size_t i = 2 * many; i < found.size(); ++i, at += 3) out.things.push_back({std::move(found[i]), int(at[0]), at[1], at[2]});
    return out;
}

std::optional<std::string> patchWithTypes(const std::string& rules, const std::vector<std::string>& ids, const std::vector<std::string>& types,
                                          const std::vector<std::string>& wanted, std::string* why) {
    GivenTexts names(ids), objects(types), things(wanted);
    const ThreadMemory memory;
    fl_str out{};
    if (refused(nemi_fdg_patch_with_types(given(rules), names, objects, things, &out), why)) return {};
    return text(out);
}

std::optional<std::vector<double>> patchStrokes(PatchBytes payload, std::string* why) {
    const ThreadMemory memory;
    fl_arr_f64 out{};
    if (refused(nemi_fdg_patch_strokes(textOf(payload), &out), why)) return {};
    return copiedAs<double>(out);
}

std::optional<PatchFile> patchModel(PatchBytes packet) {
    const ThreadMemory memory;
    std::vector<std::string> found;
    const auto files = filesOf(packet, nemi_fdg_patch_model(items(packet), {keep, &found}));
    if (files.empty()) return {};
    return PatchFile{std::move(found[0]), files[0]};
}

std::vector<PatchBytes> patchSounds(PatchBytes packet) {
    const ThreadMemory memory;
    return filesOf(packet, nemi_fdg_patch_sounds(items(packet)));
}

std::optional<std::string> patchMadeSound(PatchBytes packet) {
    const ThreadMemory memory;
    return unlessEmpty(text(nemi_fdg_patch_made_sound(items(packet))));
}

bool patchHasPictures(PatchBytes packet) {
    const ThreadMemory memory;
    return nemi_fdg_patch_is_pictures(items(packet));
}

std::optional<PatchPictures> patchPictures(PatchBytes packet) {
    const ThreadMemory memory;
    int64_t ids[2] = {};
    std::vector<std::string> found;
    const auto files = filesOf(packet, nemi_fdg_patch_pictures(items(packet), {ids, 2}, {keep, &found}));
    if (files.empty()) return {};
    PatchPictures out;
    out.publication = uint64_t(ids[0]); out.version = uint64_t(ids[1]);
    for (size_t i = 0; i < files.size(); ++i) out.maps.push_back({std::move(found[i]), files[i]});
    return out;
}

} // namespace nemi::fledge
