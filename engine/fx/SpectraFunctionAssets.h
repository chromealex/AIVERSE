// Functions that several graphs of effects share (fx/functions/*.vfxfn.json; engine/fledge/graph_library.fdg, kept_files.fdg).
// The host reads the files.
#pragma once
#include "engine/data/Json.h"
#include <array>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace nemi::spectra {

bool validateFunctionLibrary(const Json& library, std::vector<std::string>& errors);
// Puts the functions into a graph, which may be unfinished; one with the same name but other contents stops it, unless it may be replaced.
bool mergeFunctionLibrary(Json& graph, const Json& library, std::vector<std::string>& errors, bool replaceExisting = false);

struct FunctionLoadResult {
    Json library;
    std::vector<std::string> errors;
    bool loaded = false, reloaded = false, lastGoodFallback = false;
};

class FunctionLibraryAssets final {
public:
    using Reader = std::function<bool(const std::string& path, std::string& content)>;
    explicit FunctionLibraryAssets(Reader reader) : reader_(std::move(reader)) {}
    // Reads the file each time; what is wrong now leaves the one from before.
    FunctionLoadResult load(const std::string& name);
    void invalidate(const std::string& name) { cache_.erase(name); }
    void invalidate() { cache_.clear(); }
    size_t size() const { return cache_.size(); }

private:
    struct Entry {
        std::array<int64_t, 3> row{};
        Json library;
    };
    Reader reader_;
    std::map<std::string, Entry> cache_;
};

} // namespace nemi::spectra
