#include "AssetLinks.h"
#include "Call.h"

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

} // namespace nemi::fledge
