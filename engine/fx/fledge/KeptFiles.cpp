// The C++ side of engine/fledge/kept_files.fdg and graph_library.fdg: files of a project that stay in memory.
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraFunctionAssets.h"
#include "engine/fx/SpectraFxGpuEmitterLibrary.h"
#include "engine/fx/fledge/EffectGraph.h"
#include <exception>
#include <sstream>

namespace nemi {
using namespace fledge::detail;

namespace {
using Row = std::array<int64_t, 3>; // version, hash, whether it has to be read again
fl_arr_long row(Row& r) { return {r.data(), int64_t(r.size())}; }
fl_arr_u8 bytes(const std::string& s) { return {reinterpret_cast<uint8_t*>(const_cast<char*>(s.data())), int64_t(s.size())}; }

std::string merged(const std::string& graph, const Json& library, bool replaces) {
    const std::string more = library.dump(-1);
    const SmallMemory memory;
    return text(nemi_fdg_library_merge(given(graph), given(more), replaces));
}
bool good(const std::string& out, std::vector<std::string>& errors) {
    errors.clear();
    if (out.empty() || out.starts_with('{')) return true;
    std::istringstream lines(out);
    for (std::string line; std::getline(lines, line);) errors.push_back(line);
    return false;
}
} // namespace

namespace spectra {
bool validateFunctionLibrary(const Json& library, std::vector<std::string>& errors) { return good(merged("", library, false), errors); }

bool mergeFunctionLibrary(Json& graph, const Json& library, std::vector<std::string>& errors, bool replaceExisting) {
    const std::string out = merged(graph.dump(-1), library, replaceExisting);
    if (!good(out, errors)) return false;
    graph.set("functions", Json::parse(out));
    return true;
}

FunctionLoadResult FunctionLibraryAssets::load(const std::string& name) {
    FunctionLoadResult result;
    if (!fledge::graphName(name, true)) {
        result.errors.push_back("unsafe SpectraFX function-library name");
        return result;
    }
    const std::string path = "fx/functions/" + name + ".vfxfn.json";
    const auto old = cache_.find(name);
    Entry next = old == cache_.end() ? Entry{} : old->second;
    const auto before = [&] {
        result.lastGoodFallback = !result.errors.empty();
        result.loaded = true;
        result.library = next.library;
    };
    std::string content;
    if (!reader_ || !reader_(path, content) || content.size() > (1u << 20)) result.errors.push_back("cannot load function library " + path);
    else if (nemi_fdg_kept_same(row(next.row), bytes(content))) before();
    else {
        try {
            next.library = Json::parse(content);
            if (validateFunctionLibrary(next.library, result.errors)) {
                nemi_fdg_kept_keep(row(next.row), bytes(content));
                result.library = next.library;
                result.loaded = result.reloaded = true;
                cache_[name] = std::move(next);
                return result;
            }
        } catch (const std::exception& e) {
            result.errors.push_back(std::string("invalid function-library JSON: ") + e.what());
        }
    }
    if (!result.errors.empty() && old != cache_.end()) {
        next.library = old->second.library;
        before();
    }
    return result;
}
} // namespace spectra

namespace fx {
bool SpectraFxGpuEmitterLibrary::validName(const std::string& name) { return fledge::graphName(name, true); }

SpectraFxGpuEmitterLibrary::LoadResult SpectraFxGpuEmitterLibrary::load(const std::string& name) {
    LoadResult result;
    if (!validName(name)) {
        result.error = "SpectraFX GPU asset name invalid";
        return result;
    }
    const auto old = cache_.find(name);
    Entry fresh;
    Entry& entry = old == cache_.end() ? fresh : old->second;
    if (nemi_fdg_kept_reads(row(entry.row))) {
        std::string content;
        SpectraFxHybridEmitter::Config next;
        if (!reader_ || !reader_(pathFor(name), content)) result.error = "Unable to read SpectraFX GPU emitter asset " + name;
        else if (!nemi_fdg_kept_same(row(entry.row), bytes(content)) && SpectraFxGpuEmitterAsset::readText(content, next, &result.error)) {
            nemi_fdg_kept_keep(row(entry.row), bytes(content));
            entry.config = std::move(next);
            result.reloaded = true;
        }
        // Not asked for again with each signal.
        if (!result.error.empty() && !(result.fallback = nemi_fdg_kept_stay(row(entry.row)))) return result;
    }
    result.valid = true;
    result.revision = uint64_t(entry.row[0]);
    if (old == cache_.end()) cache_[name] = std::move(fresh);
    return result;
}

const SpectraFxGpuEmitterLibrary::Entry* SpectraFxGpuEmitterLibrary::find(const std::string& name) const {
    const auto it = cache_.find(name);
    return it == cache_.end() ? nullptr : &it->second;
}

void SpectraFxGpuEmitterLibrary::invalidate(const std::string& name) {
    const auto it = cache_.find(name);
    if (it != cache_.end()) it->second.row[2] = 1;
}

void SpectraFxGpuEmitterLibrary::invalidateAll() {
    for (auto& [name, entry] : cache_) entry.row[2] = 1;
}
} // namespace fx
} // namespace nemi
