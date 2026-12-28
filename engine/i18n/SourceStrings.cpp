#include "SourceStrings.h"
#include "engine/fledge/Call.h"

namespace nemi::game {

using namespace fledge::detail;

std::string mapStem(const std::string& mapFile) {
    const ThreadMemory memory;
    return text(nemi_fdg_map_stem(given(mapFile)));
}

// GPU-TWIN: exempt — infrequent project JSON and string processing.
std::vector<SourceString> collectSourceStrings(const Json& manifest, const Json& rules,
                                               const std::vector<std::pair<std::string, Json>>& maps) {
    const std::string about = manifest.dump(-1), rulesText = rules.dump(-1);
    std::vector<std::string> mapTexts;
    for (auto& [file, map] : maps) mapTexts.push_back(map.dump(-1));
    std::vector<fl_str> files, contents;
    for (size_t i = 0; i < maps.size(); ++i) {
        files.push_back(given(maps[i].first));
        contents.push_back(given(mapTexts[i]));
    }
    const ThreadMemory memory;
    const auto found = texts(nemi_fdg_text_sources(given(about), given(rulesText), items(std::span(files)), items(std::span(contents))));
    std::vector<SourceString> out;
    for (size_t i = 0; i + 2 < found.size(); i += 3) out.push_back({found[i], found[i + 1], found[i + 2]});
    return out;
}

} // namespace nemi::game
