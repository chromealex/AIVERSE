#include "AssetLinks.h"
#include "Call.h"
#include "engine/data/Json.h"

namespace nemi::fledge {
using namespace detail;

namespace {
fl_arr_u8 bytes(std::string_view list) { // only read
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(list.data())), int64_t(list.size())};
}

struct Moves {
    std::vector<fl_str> from, to;
    std::vector<int32_t> folder;
    explicit Moves(std::span<const FileMove> moves) {
        for (const auto& move : moves) {
            from.push_back(given(move.from));
            to.push_back(given(move.to));
            folder.push_back(move.directory);
        }
    }
};

struct Links {
    std::vector<int32_t> kind;
    std::vector<fl_str> document, path, name;
    explicit Links(std::span<const AssetLink> links) {
        kind.reserve(links.size());
        document.reserve(links.size());
        path.reserve(links.size());
        name.reserve(links.size());
        for (const auto& link : links) {
            kind.push_back(int32_t(link.kind));
            document.push_back(given(link.document));
            path.push_back(given(link.path));
            name.push_back(given(link.name));
        }
    }
};
} // namespace

std::string linkedPath(LinkKind kind, std::string_view source, std::string_view name) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_link_path(int32_t(kind), given(source), given(name)));
}

std::string linkTo(LinkKind kind, std::string_view owner, std::string_view target) {
    const EditorMemory memory;
    return text(nemi_editor_fdg_link_to(int32_t(kind), given(owner), given(target)));
}

std::vector<int32_t> linksStay(std::span<const AssetLink> links, std::span<const FileMove> moves) {
    Links l(links);
    Moves m(moves);
    const EditorMemory memory;
    return copiedAs<int32_t>(nemi_editor_fdg_links_stay(items(std::span(l.kind)), items(std::span(l.document)), items(std::span(l.path)),
                                                        items(std::span(l.name)), items(std::span(m.from)), items(std::span(m.to)),
                                                        items(std::span(m.folder))));
}

std::vector<BrokenLink> brokenLinks(std::span<const AssetLink> links, std::span<const FileMove> moves, std::span<const int32_t> free,
                                    std::span<const FileMove> usual, bool alone) {
    Links l(links);
    Moves m(moves), all(usual);
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_links_broken(
        items(std::span(l.kind)), items(std::span(l.document)), items(std::span(l.path)), items(std::span(l.name)), items(std::span(m.from)),
        items(std::span(m.to)), items(std::span(m.folder)), items(free), items(std::span(all.from)), items(std::span(all.to)),
        items(std::span(all.folder)), alone);
    std::vector<BrokenLink> out;
    for (int64_t i = 0; i + 2 < made.len; i += 3) out.push_back({made.ptr[i], made.ptr[i + 1], made.ptr[i + 2]});
    return out;
}

std::vector<LinkRepair> linkRepairs(std::span<const AssetLink> links, std::span<const LinkPlace> places, std::span<const FileMove> moves,
                                    std::span<const std::string> retained) {
    Links l(links);
    Moves m(moves);
    std::vector<fl_str> file, slot, kept;
    for (const auto& place : places) {
        file.push_back(given(place.file));
        slot.push_back(given(place.slot));
    }
    for (const auto& path : retained) kept.push_back(given(path));
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_links_repairs(items(std::span(l.kind)), items(std::span(l.document)), items(std::span(l.path)), items(std::span(l.name)),
                                       items(std::span(file)), items(std::span(slot)), items(std::span(m.from)), items(std::span(m.to)),
                                       items(std::span(m.folder)), items(std::span(kept)), &made));
    const int64_t models = std::stoll(text(made.ptr[0]));
    std::vector<LinkRepair> out;
    for (int64_t i = 1; i + 3 < made.len; i += 4)
        out.push_back({text(made.ptr[i]), text(made.ptr[i + 1]), text(made.ptr[i + 2]), text(made.ptr[i + 3]), i / 4 < models});
    return out;
}

ModelLinks gltfLinks(std::string_view source, std::string_view json, std::string_view label) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_links_gltf(given(source), given(label), bytes(json), &made));
    ModelLinks out;
    out.inside = size_t(std::stoul(text(made.ptr[0])));
    for (int64_t i = 1; i + 2 < made.len; i += 3) out.links.push_back({text(made.ptr[i]), text(made.ptr[i + 1]), text(made.ptr[i + 2])});
    return out;
}

std::vector<WavefrontLink> wavefrontLinks(std::string_view from, bool obj) {
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_links_wavefront(given(from), obj, &made));
    std::vector<WavefrontLink> out;
    for (int64_t i = 0; i + 2 < made.len; i += 3) out.push_back({text(made.ptr[i]), text(made.ptr[i + 1]), text(made.ptr[i + 2])});
    return out;
}

void JoinedDocuments::add(std::string_view text, std::string label) {
    if (text.size() > size_t(std::numeric_limits<int32_t>::max()) - all_.size()) throw std::runtime_error("JSON text is too large");
    all_ += text;
    ends_.push_back(int32_t(all_.size()));
    labels_.push_back(std::move(label));
}

std::pair<int, int> JoinedDocuments::firstNamed(std::span<const std::pair<std::string, bool>> paths) const {
    std::vector<fl_str> names;
    std::vector<int32_t> folder;
    for (const auto& [path, directory] : paths) {
        names.push_back(given(path));
        folder.push_back(directory);
    }
    GivenTexts labels(labels_);
    const EditorMemory memory;
    fl_arr_int found{};
    need(nemi_editor_fdg_links_named(bytes(all_), items(std::span(ends_)), labels, items(std::span(names)), items(std::span(folder)), &found));
    return found.len ? std::pair<int, int>(found.ptr[0], found.ptr[1]) : std::pair<int, int>(-1, -1);
}

std::vector<JoinedDocuments::Place> JoinedDocuments::candidates(std::span<const std::string_view> files, size_t most) const {
    std::vector<fl_str> names;
    names.reserve(files.size());
    for (const auto file : files) names.push_back(given(file));
    GivenTexts labels(labels_);
    const EditorMemory memory;
    fl_arr_str made{};
    need(nemi_editor_fdg_links_candidates(bytes(all_), items(std::span(ends_)), labels, items(std::span(names)), int32_t(most), &made));
    std::vector<Place> out;
    out.reserve(size_t(made.len / 3));
    for (int64_t i = 0; i + 2 < made.len; i += 3) out.push_back({std::stoi(text(made.ptr[i])), text(made.ptr[i + 1]), text(made.ptr[i + 2])});
    return out;
}

std::vector<ReachedLink> reachedLinks(std::span<const AssetLink> links, std::string_view start, bool folder, bool back, int most) {
    Links l(links);
    const EditorMemory memory;
    const auto made =
        nemi_editor_fdg_links_reached(items(std::span(l.document)), items(std::span(l.path)), given(start), folder, back, most);
    std::vector<ReachedLink> out;
    for (int64_t i = 0; i + 2 < made.len; i += 3) out.push_back({made.ptr[i], made.ptr[i + 1], made.ptr[i + 2]});
    return out;
}

namespace {
// A library and types as asset_repairs.fdg reads them.
struct NamedIn {
    JsonRows all;
    NamedIn(const Json& materials, const Json& types) {
        all.list(2);
        all.add(materials);
        const auto models = all.object();
        for (const auto& [name, type] : types.members()) {
            const Json& model = type["view"]["model"];
            if (model.isNull()) continue;
            all.member(models, name);
            all.add(model);
        }
    }
    fl_arr_u8 texts() { return bytes({all.texts.data(), all.texts.size()}); }
    fl_arr_int spots() { return items(std::span(&all.rows.data()->kind, all.rows.size() * 4)); }
};
} // namespace

std::vector<NamedFile> namedFiles(const Json& materials, const Json& types) {
    NamedIn all(materials, types);
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_links_materials(all.texts(), all.spots());
    std::vector<NamedFile> out;
    out.reserve(size_t(made.len / 4));
    for (int64_t i = 0; i + 3 < made.len; i += 4)
        out.push_back({text(made.ptr[i]), text(made.ptr[i + 1]), text(made.ptr[i + 2]), made.ptr[i + 3].len != 0});
    return out;
}

size_t relinkMaterials(Json& materials, std::span<const FileMove> moves) {
    NamedIn all(materials, Json::object());
    Moves m(moves);
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_links_relinked(all.texts(), all.spots(), items(std::span(m.from)), items(std::span(m.to)), items(std::span(m.folder)));
    for (int64_t i = 0; i + 2 < made.len; i += 3) {
        Json& material = *materials.find(text(made.ptr[i]));
        const auto field = text(made.ptr[i + 1]);
        Json path = Json::string(text(made.ptr[i + 2]));
        if (field.empty()) material = std::move(path);
        else if (field == "aiverseMacro.heightTexture") material.member("aiverseMacro").set("heightTexture", std::move(path));
        else material.set(field, std::move(path));
    }
    return size_t(made.len / 3);
}

std::string linkPage(std::span<const AssetLink> links, std::span<const LinkOwner> owners, const LinkPage& page, std::string_view coverage) {
    Links l(links);
    std::vector<fl_str> owner, field, guid;
    std::vector<int32_t> writable;
    for (const auto& row : owners) {
        owner.push_back(given(row.owner));
        field.push_back(given(row.field));
        guid.push_back(given(row.guid));
        writable.push_back(row.writable);
    }
    const EditorMemory memory;
    fl_str made{};
    need(nemi_editor_fdg_links_page(items(std::span(l.document)), items(std::span(l.path)), items(std::span(l.name)), items(std::span(owner)),
                                    items(std::span(field)), items(std::span(guid)), items(std::span(writable)), given(page.start), page.folder,
                                    page.depth, given(page.direction), page.from, page.count, given(page.seen), given(coverage), &made));
    return text(made);
}

} // namespace nemi::fledge
