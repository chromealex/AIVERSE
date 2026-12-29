#pragma once
// GPU-TWIN: exempt — file I/O and change-detection hashing, no computational algorithm (docs/agents/lighting.md).
// Geometry inputs of baked scene data (the automatic light cache, Bench.h autoLightCache): every scene
// geometry file (top level and terra/: .gltf / .glb / .bin) with its size and a hash of its whole content.
// A vertex reorder with the same byte count changes the hash, so baked light made for the old vertex order is
// never reused. Whole-file hashes are remembered in <cache>/geometry-inputs.json by name, size and mtime, so
// an unchanged scene is not read again; a copied scene (new mtimes) hashes once and still hits its cache.
// Each light cache keeps the inputs it was baked from (<cache file>.inputs.json); when the cache misses, the
// newest earlier inputs file says exactly which geometry changed (issue #484: reject stale data and say why).
// The hash, what the memo knows and the lines about changes are in engine/fledge/bench_inputs.fdg.
#include "engine/data/Json.h"
#include "engine/fledge/BenchRules.h"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace nemi::bench {
struct GeometryInput {
    std::string name;      // "/scene.gltf", "terra/ground.bin"
    uint64_t size = 0;
    uint64_t hash = 0;     // whole content (geometryContentHash)
};

// Change detection only (not a simulation checksum).
inline uint64_t geometryContentHash(const std::filesystem::path& file) {
    std::ifstream f(file, std::ios::binary);
    fledge::BenchHash hash;
    std::vector<uint8_t> buffer(1 << 20);
    while (f) {
        f.read(reinterpret_cast<char*>(buffer.data()), std::streamsize(buffer.size()));
        hash.add({buffer.data(), size_t(f.gcount())});
    }
    return hash.end();
}

inline uint64_t fileTimeTicks(const std::filesystem::path& file) {
    std::error_code ec;
    const auto t = std::filesystem::last_write_time(file, ec);
    return ec ? 0 : uint64_t(t.time_since_epoch().count());
}

// Sorted by name. memoFile may be empty (no memo: always hash). Writes the memo back when it changed.
inline std::vector<GeometryInput> scanGeometryInputs(const std::filesystem::path& root,
                                                     const std::filesystem::path& memoFile) {
    namespace fs = std::filesystem;
    std::vector<std::pair<std::string, fs::path>> files;
    for (const char* sub : {"", "terra"}) {
        std::error_code ec;
        for (const auto& e : fs::directory_iterator(root / sub, ec)) {
            const auto ext = e.path().extension().string();
            if (ext == ".gltf" || ext == ".bin" || ext == ".glb") files.emplace_back(std::string(sub) + "/" + e.path().filename().string(), e.path());
        }
    }
    std::sort(files.begin(), files.end());
    fledge::BenchInputs inputs;
    for (const auto& [name, path] : files) {
        std::error_code ec;
        inputs.names.push_back(name);
        inputs.sizes.push_back(int64_t(fs::file_size(path, ec)));
        inputs.times.push_back(std::to_string(fileTimeTicks(path)));
    }
    std::string memo;
    if (std::ifstream f(memoFile); !memoFile.empty() && f) memo.assign(std::istreambuf_iterator<char>(f), {});
    size_t before = 0;
    const auto known = fledge::benchKnownInputs(memo, inputs, before);
    bool changed = before != files.size();
    std::vector<GeometryInput> out;
    for (size_t i = 0; i < files.size(); ++i) {
        if (!known[i]) { inputs.hashes[i] = geometryContentHash(files[i].second); changed = true; }
        out.push_back({files[i].first, uint64_t(inputs.sizes[i]), inputs.hashes[i]});
    }
    if (!memoFile.empty() && changed) {
        std::error_code ec; fs::create_directories(memoFile.parent_path(), ec);
        const auto tmp = memoFile.string() + ".tmp";
        { std::ofstream f(tmp); f << fledge::benchInputsText(inputs) << "\n"; }
        fs::rename(tmp, memoFile, ec);
    }
    return out;
}

inline fledge::BenchInputs geometryInputsGiven(const std::vector<GeometryInput>& from) {
    fledge::BenchInputs out;
    for (const auto& in : from) { out.names.push_back(in.name); out.sizes.push_back(int64_t(in.size)); out.hashes.push_back(in.hash); }
    return out;
}

inline Json geometryInputsJson(const std::vector<GeometryInput>& inputs) {
    return Json::parse(fledge::benchInputsText(geometryInputsGiven(inputs)));
}

// One line per difference between the inputs a cache was baked from and the current ones.
inline std::vector<std::string> changedGeometryInputs(const Json& baked, const std::vector<GeometryInput>& now) {
    return fledge::benchChangedInputs(baked.dump(-1), geometryInputsGiven(now));
}
}  // namespace nemi::bench
