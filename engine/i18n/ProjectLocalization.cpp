#include "ProjectLocalization.h"
#include "engine/fledge/Call.h"

#include <fstream>
#include <iterator>
#include <stdexcept>

namespace fs = std::filesystem;

namespace nemi::i18n {

using namespace fledge::detail;

namespace {

// Files that Fledge asked for; a folder is the names in it.
struct Known {
    std::vector<std::string> paths, texts;
    std::vector<uint8_t> found;

    void read(const std::string& path) {
        std::string text;
        bool there = false;
        std::error_code none;
        if (path.ends_with('/')) {
            for (const auto& e : fs::directory_iterator(path, none)) text += e.path().filename().string() + "\n";
            there = !none;
        } else if (!fs::is_directory(path, none)) {
            std::ifstream f(path, std::ios::binary);
            there = bool(f);
            if (there) text.assign(std::istreambuf_iterator<char>(f), {});
        }
        paths.push_back(path);
        texts.push_back(std::move(text));
        found.push_back(there);
    }
};

// Calls until nothing is missing, then writes the files that begin at `first` of the answer.
template <class Call> std::vector<std::string> answered(size_t first, Call&& call) {
    Known known;
    for (;;) {
        std::vector<std::string> out;
        {
            const ThreadMemory memory;
            out = texts(call(GivenTexts(known.paths), GivenTexts(known.texts), fl_arr_u8{known.found.data(), int64_t(known.found.size())}));
        }
        if (out.at(0) == "wrong") throw std::runtime_error(out.at(1));
        if (out[0] == "need") {
            for (size_t i = 1; i < out.size(); ++i) known.read(out[i]);
            continue;
        }
        for (size_t i = first; i + 1 < out.size(); i += 2) {
            const fs::path path = out[i];
            fs::create_directories(path.parent_path());
            std::ofstream f(path, std::ios::binary | std::ios::trunc);
            if (!(f << out[i + 1])) throw std::runtime_error(path.generic_string() + ": cannot write");
        }
        return out;
    }
}

} // namespace

Json projectAnswer(const std::string& what, const Json& with, const fs::path& project, const fs::path& engineAssets) {
    const std::string asked = with.dump(), dir = project.generic_string(), assets = engineAssets.generic_string();
    return Json::parse(answered(2, [&](GivenTexts paths, GivenTexts files, fl_arr_u8 found) {
        return nemi_fdg_language_answer(given(what), given(asked), given(dir), given(assets), paths, files, found);
    }).at(1));
}

ToolRun runTool(const std::vector<std::string>& args, const fs::path& engineAssets) {
    const std::string assets = engineAssets.generic_string();
    const auto out = answered(4, [&](GivenTexts paths, GivenTexts files, fl_arr_u8 found) {
        return nemi_fdg_language_tool(GivenTexts(args), given(assets), paths, files, found);
    });
    return {std::stoi(out.at(1)), out.at(2), out.at(3)};
}

} // namespace nemi::i18n
