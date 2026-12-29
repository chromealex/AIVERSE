#pragma once
// What a build of a game says about its pack: texts for people and a document for the Build window. Written in Fledge (build_report.fdg).
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct AtlasGroupReport {
    std::string name;
    int textures = 0, unique = 0, pages = 0;
    uint64_t used = 0, area = 0; // pixels
};

struct LeftOutPicture {
    std::string path, reason;
    int largest = -1; // the size that would let it in
};

struct AtlasReport {
    bool enabled = false;
    std::string profile;
    int largestPage = 0, candidates = 0, textures = 0, sheets = 0, copies = 0, pages = 0;
    uint64_t source = 0, made = 0, stored = 0; // bytes: the files in it, its own files, those in the pack (0: not known)
    uint64_t gpuBefore = 0, gpuAfter = 0, used = 0, area = 0;
    std::vector<AtlasGroupReport> groups;
    std::vector<LeftOutPicture> leftOut;
};

std::string atlasText(const AtlasReport& atlas);
std::string atlasJson(const AtlasReport& atlas);

struct SplitPartReport {
    std::string file, sha256;
    uint64_t size = 0, files = 0;
};

struct SplitReport {
    uint64_t base = 0, total = 0, limit = 0; // bytes; `limit` for each part
    std::vector<SplitPartReport> parts;
    std::vector<std::string> sources;
};

std::string splitText(const SplitReport& split, const std::string& content); // `content`: the hash of the pack

struct PackedFileReport {
    std::string_view path; // of a name that lives until the report is written
    uint64_t whole = 0, stored = 0;
    bool packed = false, copy = false;
};

struct ChangedFileReport { // by a rule of the game
    std::string path, what;
    uint64_t before = 0, after = 0;
};

struct PackReport {
    std::vector<PackedFileReport> files;
    std::vector<ChangedFileReport> changed;
    uint64_t whole = 0, packed = 0, copies = 0;
    std::string target;
    int level = 0;
};

std::string packJson(const PackReport& pack, const AtlasReport& atlas, const SplitReport* split); // over several lines

} // namespace nemi::fledge
