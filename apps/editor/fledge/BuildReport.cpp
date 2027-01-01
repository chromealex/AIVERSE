#include "BuildReport.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {
std::string atlas(const AtlasReport& a, bool people) {
    std::vector<fl_str> names{given(a.profile)};
    std::vector<AtlasGroupRow> groups;
    std::vector<int32_t> largest;
    for (const auto& g : a.groups) {
        names.push_back(given(g.name));
        groups.push_back({int64_t(g.used), int64_t(g.area), g.textures, g.unique, g.pages});
    }
    for (const auto& p : a.leftOut) {
        names.push_back(given(p.path));
        names.push_back(given(p.reason));
        largest.push_back(p.largest);
    }
    std::array<int64_t, 13> numbers{a.largestPage, a.candidates, a.textures, a.sheets, a.copies, a.pages, int64_t(a.source), int64_t(a.made),
                                    int64_t(a.stored), int64_t(a.gpuBefore), int64_t(a.gpuAfter), int64_t(a.used), int64_t(a.area)};
    const EditorMemory memory;
    return text(nemi_editor_fdg_report_atlas(items(std::span(names)), a.enabled, items(std::span(numbers)), items(std::span(groups)),
                                             items(std::span(largest)), people));
}

struct Parts {
    std::vector<fl_str> names;
    std::vector<SplitPart> sizes;
    Parts() = default;
    Parts(const SplitReport& s) {
        for (const auto& p : s.parts) {
            names.push_back(given(p.file));
            names.push_back(given(p.sha256));
            sizes.push_back({int64_t(p.size), int64_t(p.files)});
        }
    }
};
} // namespace

std::string atlasText(const AtlasReport& a) { return atlas(a, true); }
std::string atlasJson(const AtlasReport& a) { return atlas(a, false); }

std::string splitText(const SplitReport& s, const std::string& content) {
    Parts parts(s);
    GivenTexts sources(s.sources);
    std::array<int64_t, 3> numbers{int64_t(s.base), int64_t(s.total), int64_t(s.limit)};
    const EditorMemory memory;
    return text(nemi_editor_fdg_report_split(items(std::span(numbers)), items(std::span(parts.names)), items(std::span(parts.sizes)), sources, given(content)));
}

std::string packJson(const PackReport& pack, const AtlasReport& atlas, const SplitReport* split) {
    std::vector<fl_str> names, changed;
    std::vector<PackedFile> files;
    std::vector<ChangedFile> changes;
    for (const auto& f : pack.files) {
        names.push_back(given(f.path));
        files.push_back({int64_t(f.whole), int64_t(f.stored), f.packed, f.copy});
    }
    for (const auto& c : pack.changed) {
        changed.push_back(given(c.path));
        changed.push_back(given(c.what));
        changes.push_back({int64_t(c.before), int64_t(c.after)});
    }
    const std::string sheets = atlasJson(atlas);
    std::vector<int64_t> numbers{int64_t(pack.whole), int64_t(pack.packed), int64_t(pack.copies), pack.level};
    Parts parts;
    GivenTexts sources;
    if (split) {
        parts = Parts(*split);
        sources = GivenTexts(split->sources);
        for (const uint64_t n : {split->base, split->total, split->limit}) numbers.push_back(int64_t(n));
    }
    const EditorMemory memory;
    fl_str out{};
    need(nemi_editor_fdg_report_pack(items(std::span(names)), items(std::span(files)), items(std::span(changed)), items(std::span(changes)), given(pack.target),
                                     given(sheets), items(std::span(numbers)), items(std::span(parts.names)), items(std::span(parts.sizes)), sources, &out));
    return text(out);
}

} // namespace nemi::fledge
