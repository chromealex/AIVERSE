#pragma once
// What the files of a project name: links of models to their buffers and pictures, paths in maps and rules, and whether they
// still lead to the same file when files move. The code is Fledge (asset_links.fdg). Paths go from the folder of the project,
// those of files that people add start with "content/". What cannot be read throws std::runtime_error.
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi {
class Json;
}

namespace nemi::fledge {

enum class LinkKind : int32_t { Gltf, Obj, Dae, Other }; // Other: no resource of a model

// The file that `name` in the file `source` means; empty if that is no file below "content/".
std::string linkedPath(LinkKind kind, std::string_view source, std::string_view name);
// The name with which a file at `owner` finds `target`; empty if there is none.
std::string linkTo(LinkKind kind, std::string_view owner, std::string_view target);

struct FileMove {
    std::string from, to;
    bool directory = false;
};

struct AssetLink {
    LinkKind kind;
    std::string_view document, path, name;
};
// For each link: does it still lead to its file after the moves, with the document as it is?
std::vector<int32_t> linksStay(std::span<const AssetLink> links, std::span<const FileMove> moves);

struct BrokenLink {
    static constexpr int32_t kTargetMoves = 1, kStays = 2, kTouched = 4;
    int32_t move, link;
    int32_t bits; // kStays and kTouched look at all the moves of `usual`
};
// Links that a move can break. free[i]: nothing is in the way of moves[i]. `alone`: it is the only move; then a link that surely
// leads to the same file is left out.
std::vector<BrokenLink> brokenLinks(std::span<const AssetLink> links, std::span<const FileMove> moves, std::span<const int32_t> free,
                                    std::span<const FileMove> usual, bool alone);

// What stands around a link: the text file that has it (an MTL file, or the document itself) and the place in it.
struct LinkPlace {
    std::string_view file, slot;
};
struct LinkRepair {
    std::string file, slot, was, now; // without a slot: nothing in the file changes
    bool model = false;               // a glTF file
};
// The changes that keep all links when files move. Files in `retained` have a text from before that comes back: their links are
// written again when they move.
std::vector<LinkRepair> linkRepairs(std::span<const AssetLink> links, std::span<const LinkPlace> places, std::span<const FileMove> moves,
                                    std::span<const std::string> retained);

struct ModelLink {
    std::string field, name, path; // `path` as linkedPath gives it
};
struct ModelLinks {
    std::vector<ModelLink> links;
    size_t inside = 0; // buffers and pictures that are part of the document
};
// `label` goes before the error of a text that is no JSON.
ModelLinks gltfLinks(std::string_view source, std::string_view json, std::string_view label = {});

struct WavefrontLink {
    std::string line, key, name;
};
// The material files of an OBJ file, or the pictures in an MTL file.
std::vector<WavefrontLink> wavefrontLinks(std::string_view text, bool obj);

// JSON documents one after another. `label` goes before the error of one that cannot be read.
class JoinedDocuments {
public:
    void add(std::string_view text, std::string label = {});
    size_t size() const { return ends_.size(); }

    // The first of `paths` (its place in the list and that of the document) that a document names, with or without "content/", or
    // for a directory something in it. {-1, -1} if there is none.
    std::pair<int, int> firstNamed(std::span<const std::pair<std::string, bool>> paths) const;

    struct Place {
        int document;
        std::string pointer, path;
    };
    // Texts that start with "content/" or are one of `files` ("content/..") without that; at most `most` of them.
    std::vector<Place> candidates(std::span<const std::string_view> files, size_t most) const;

private:
    std::string all_;
    std::vector<int32_t> ends_;
    std::vector<std::string> labels_;
};

struct ReachedLink {
    int32_t link, depth, cycle;
};
// The links that lead on from a file or a folder over at most `most` files, the nearest first. `back`: against the links.
std::vector<ReachedLink> reachedLinks(std::span<const AssetLink> links, std::string_view start, bool folder, bool back, int most);

struct NamedFile {
    std::string owner, field, path; // a material or a type, and the place in it; a material that is a path itself has no field
    bool writable = false;          // of a material
};
// The files that a library of materials and the types of a game name.
std::vector<NamedFile> namedFiles(const Json& materials, const Json& types);

// Gives the materials the new paths of files that move; the number of them.
size_t relinkMaterials(Json& materials, std::span<const FileMove> moves);

struct LinkOwner {
    std::string_view owner, field, guid;
    bool writable = false;
};
struct LinkPage {
    std::string_view start; // a file or a folder, without "content/"
    bool folder = false;
    int depth = 0;                    // 0: only what names it or what it names
    std::string_view direction, seen; // all, incoming or outgoing; the token of the page before
    int from = 0, count = 0;
};
// The rows of the list that shows what hangs together, as JSON. `coverage` is JSON that goes with them.
std::string linkPage(std::span<const AssetLink> links, std::span<const LinkOwner> owners, const LinkPage& page, std::string_view coverage);

} // namespace nemi::fledge
