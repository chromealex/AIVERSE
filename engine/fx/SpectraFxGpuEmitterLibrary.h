// The emitters of a project, fx/gpu/<name>.gpu.json (engine/fledge/kept_files.fdg). Only what is written there, nothing of the graphics card.
#pragma once
#include "SpectraFxGpuEmitterAsset.h"
#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <string>

namespace nemi::fx {

class SpectraFxGpuEmitterLibrary {
public:
    using FileReader = std::function<bool(const std::string&, std::string&)>;
    struct LoadResult {
        bool valid = false, reloaded = false, fallback = false;
        uint64_t revision = 0;
        std::string error;
    };
    struct Entry {
        SpectraFxHybridEmitter::Config config;
        std::array<int64_t, 3> row{};
    };
    explicit SpectraFxGpuEmitterLibrary(FileReader reader) : reader_(std::move(reader)) {}
    static bool validName(const std::string& name);
    static std::string pathFor(const std::string& name) { return validName(name) ? "fx/gpu/" + name + ".gpu.json" : std::string{}; }
    // Reads a file once, and again after `invalidate`; one that is wrong then leaves what was there.
    LoadResult load(const std::string& name);
    const Entry* find(const std::string& name) const;
    void invalidate(const std::string& name);
    void invalidateAll();
    void clear() { cache_.clear(); }
    size_t size() const { return cache_.size(); }

private:
    FileReader reader_;
    std::map<std::string, Entry> cache_;
};

} // namespace nemi::fx
