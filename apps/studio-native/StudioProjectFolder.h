#pragma once
// A folder of a project with small documents that Studio reads and writes: one <name>.json each, no links, no other folders.
#include "apps/editor/fledge/StudioForms.h"
#include "engine/data/Json.h"
#include "engine/platform/StagedWrite.h"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::studio {

struct StudioProjectFolder {
    std::string name; // "facial-rigs"
    std::string what; // "facial rig", for messages
    std::uintmax_t most; // bytes of a document

    std::filesystem::path folder(const std::string& project, bool create = false) const {
        namespace fs = std::filesystem;
        if (project.empty()) throw std::runtime_error("Open a project first");
        const fs::path root = fs::weakly_canonical(fs::path(project));
        if (!fs::is_directory(root)) throw std::runtime_error("Invalid project root");
        const fs::path dir = root / name;
        std::error_code ec;
        if (fs::is_symlink(fs::symlink_status(dir, ec))) throw std::runtime_error(title() + " folder cannot be a symlink");
        if (!fs::exists(dir)) {
            if (!create) return dir;
            if (!fs::create_directory(dir)) throw std::runtime_error("Cannot create " + name + " directory");
        }
        if (!platform::plainDirectory(dir)) throw std::runtime_error(title() + " folder is not a real directory");
        return dir;
    }

    std::filesystem::path file(const std::string& project, const std::string& document, bool create = false, const char* ending = ".json") const {
        namespace fs = std::filesystem;
        if (!fledge::studioFormName(document)) throw std::invalid_argument("Invalid " + what + " filename");
        const fs::path path = folder(project, create) / (document + ending);
        if (fs::is_symlink(fs::symlink_status(path))) throw std::runtime_error(title() + " file cannot be a symlink");
        if (fs::exists(path) && !fs::is_regular_file(path)) throw std::runtime_error(title() + " entry must be a regular file");
        return path;
    }

    // {under: [names]}, sorted.
    Json list(const std::string& project, const char* under) const {
        namespace fs = std::filesystem;
        const fs::path dir = folder(project);
        std::vector<std::string> sorted;
        if (fs::exists(dir))
            for (const auto& entry : fs::directory_iterator(dir)) {
                if (!entry.is_regular_file() || entry.is_symlink() || entry.path().extension() != ".json") continue;
                const auto document = entry.path().stem().string();
                if (fledge::studioFormName(document)) sorted.push_back(document);
                if (sorted.size() > 128) throw std::runtime_error("Too many " + what + " files");
            }
        std::sort(sorted.begin(), sorted.end());
        Json names = Json::array();
        for (const auto& document : sorted) names.push(Json::string(document));
        Json result = Json::object();
        result.set(under, std::move(names));
        return result;
    }

    Json read(const std::string& project, const std::string& document) const {
        namespace fs = std::filesystem;
        const fs::path path = file(project, document);
        if (!fs::exists(path) || fs::file_size(path) > most) throw std::runtime_error(title() + " file unavailable or too large");
        std::ifstream input(path, std::ios::binary);
        if (!input) throw std::runtime_error("Cannot read " + what + " file");
        return Json::parse(std::string(std::istreambuf_iterator<char>{input}, std::istreambuf_iterator<char>{}));
    }

    void write(const std::string& project, const std::string& document, const std::string& bytes) const {
        const auto path = file(project, document, true);
        const std::string filename = document + ".json";
        platform::stagedWrite(path.parent_path(), filename, filename + ".pending", bytes, what);
    }

private:
    std::string title() const {
        std::string out = what;
        if (!out.empty() && out[0] >= 'a' && out[0] <= 'z') out[0] = char(out[0] - 'a' + 'A');
        return out;
    }
};

} // namespace nemi::studio
