#include "GameLanguage.h"
#include "../data/Json.h"
#include "SourceStrings.h"
#include "engine/fledge/Call.h"

#include <filesystem>
#include <fstream>

using namespace nemi::fledge::detail;

std::string nemi::game::mapStem(const std::string& mapFile) {
    const ThreadMemory memory;
    return text(nemi_fdg_map_stem(given(mapFile)));
}

namespace nemi::i18n {

// CoreFoundation and the generated header both declare Size and Style.
std::vector<std::string> rawSystemLanguages();

std::vector<std::string> systemLanguages() {
    const auto raw = rawSystemLanguages();
    const ThreadMemory memory;
    return texts(nemi_fdg_language_tags(GivenTexts(raw)));
}

const std::vector<std::string> kDefaultLangDirs = {"engine/lang", "lang"};

GameLanguages readGameLanguages(const Json& manifest) {
    std::vector<std::string> asked;
    for (const Json& l : manifest["languages"].items()) asked.push_back(l.str());
    const std::string source = manifest.getStr("sourceLanguage", "en");
    const ThreadMemory memory;
    auto all = texts(nemi_fdg_language_offered(given(source), GivenTexts(asked)));
    return {all.at(0), {all.begin() + 1, all.end()}};
}

std::string chooseLanguage(const GameLanguages& g, const std::string& saved, const std::vector<std::string>& system) {
    const ThreadMemory memory;
    return text(nemi_fdg_language_chosen(given(g.source), GivenTexts(g.available), given(saved), GivenTexts(system)));
}

const std::vector<std::string>& siteLanguages() {
    static const std::vector<std::string> all = [] {
        const ThreadMemory memory;
        return texts(nemi_fdg_site_languages());
    }();
    return all;
}

void loadGameLocalization(Localization& loc, const FileReader& read, const GameLanguages& g, const std::string& language) {
    // "qps" (pseudo-locale): source texts, visibly transformed — finds strings that bypass tr().
    bool pseudo = normalizeTag(language) == "qps";
    loc.load(read, pseudo ? g.source : language, kDefaultLangDirs, {g.source, "en"});
    loc.setPseudo(pseudo);
}

// What the tables of a language say in `name`, those of the engine first. Tables that cannot be read say nothing.
static std::vector<std::string> said(const FileReader& read, const std::string& tag, const char* name) {
    std::vector<std::string> out;
    for (const std::string& dir : kDefaultLangDirs) {
        std::string file;
        if (!read(dir + "/" + tag + ".json", file)) continue;
        try {
            if (std::string x = Json::parse(file).getStr(name); !x.empty()) out.push_back(std::move(x));
        } catch (const std::exception&) {}
    }
    return out;
}

std::string languageSelfName(const FileReader& read, const std::string& tag) {
    const auto names = said(read, tag, "@language");
    return names.empty() ? tag : names.front();
}

std::vector<std::string> splitFontList(const std::string& list) {
    const ThreadMemory memory;
    return texts(nemi_fdg_language_fonts(given(list)));
}

std::vector<std::string> languageFonts(const FileReader& read, const std::string& tag) {
    const auto lists = said(read, tag, "@font");
    return lists.empty() ? lists : splitFontList(lists.back());
}

std::string readSavedLanguage(const std::string& userDir) {
    std::ifstream f(userDir + "/language.txt");
    std::string tag;
    if (f) std::getline(f, tag);
    return normalizeTag(tag);
}

bool saveLanguage(const std::string& userDir, const std::string& tag) {
    std::error_code ec;   // first run: the per-user directory may not exist yet
    std::filesystem::create_directories(userDir, ec);
    std::ofstream f(userDir + "/language.txt", std::ios::trunc);
    if (!f) return false;
    f << normalizeTag(tag) << "\n";
    return bool(f);
}

} // namespace nemi::i18n
