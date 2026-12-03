#pragma once
#ifdef __EMSCRIPTEN__
#include "engine/data/Json.h"
#include "engine/platform/Platform.h"
#include <emscripten.h>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace aiverse::bench {
// The workers that import a model read ordinary files. Publish a file only
// after every verified pack part has arrived, then let its usual owner load it.
struct BenchWebExhibits {
    size_t fileIndex = 0, partIndex = 0;
    bool requested = false;
    bool wasWanted = false;

    bool ready(const Json& files, bool wanted, const std::string& root) {
        if (!files.isArray() || fileIndex == files.size()) return true;
        if (!wanted) { wasWanted = false; return false; }
        if (!requested || !wasWanted) {
            platform::setContentSources({emscripten_run_script_string(
                "new URL('museum-chunks/',document.baseURI).href+'{hash}/'")});
            std::string marker;
            if (!platform::readContentFile("museum-exhibits.version", marker) || marker != "1")
                throw std::runtime_error("missing museum exhibit pack");
            std::vector<std::string> paths;
            for (const auto& file : files.items())
                for (const auto& part : file["parts"].items()) paths.push_back(part.str());
            platform::requestContent(paths);
            wasWanted = requested = true;
        }
        platform::pollContent();
        const auto& file = files[fileIndex];
        const auto& parts = file["parts"];
        const std::filesystem::path relative(file.getStr("path"));
        if (relative.empty() || relative.is_absolute() || relative.lexically_normal() != relative ||
            *relative.begin() == ".." || !parts.isArray() || !parts.size())
            throw std::runtime_error("invalid museum exhibit path or parts");
        const auto key = parts[partIndex].str();
        if (platform::contentState(key) != platform::ContentState::Ready) return false;
        std::string data;
        if (!platform::readContentFile(key, data)) throw std::runtime_error("cannot read exhibit pack part");
        const auto target = std::filesystem::path(root) / relative;
        std::filesystem::create_directories(target.parent_path());
        auto temporary = target;
        temporary += ".partial";
        std::ofstream out(temporary, std::ios::binary | (partIndex ? std::ios::app : std::ios::trunc));
        out.write(data.data(), data.size());
        out.close();
        if (!out) throw std::runtime_error("cannot stage museum exhibit");
        if (++partIndex == parts.size()) {
            std::filesystem::rename(temporary, target);
            partIndex = 0;
            ++fileIndex;
            if (fileIndex == files.size()) std::fprintf(stderr, "[museum] %zu exhibit files ready\n", fileIndex);
        }
        return fileIndex == files.size();
    }
};
}
#endif
