// Localization text tests: right-to-left shaping and reorder, fonts of a project. The round trip of a
// translation is tested in engine/fledge/string_table_tests.fdg. Argument: path to engine/assets/fonts/ui.ttf.
#include "engine/data/Json.h"
#include "engine/i18n/ProjectLocalization.h"
#include "engine/i18n/TextDirection.h"
#include "tests/TestCheck.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

using namespace nemi;
using namespace nemi::i18n;
namespace fs = std::filesystem;
#define CHECK NEMI_TEST_CHECK

namespace {

std::string u8(std::u32string_view s) { return encodeUtf8(s); }

void testUtf8() {
    const std::string s = "Aé日😀";
    const auto u = decodeUtf8(s);
    CHECK(u.size() == 4 && u[1] == 0xE9 && u[2] == 0x65E5 && u[3] == 0x1F600);
    CHECK(encodeUtf8(u) == s);
    CHECK(decodeUtf8("\xff" "a") == U"�a");
    CHECK(decodeUtf8("\xe6\x97") == U"��");   // cut sequence
}

void testDirection() {
    CHECK(isRtlLanguage("ar") && isRtlLanguage("he-IL") && isRtlLanguage("fa") && !isRtlLanguage("en") && !isRtlLanguage("zh-CN"));
    CHECK(languageDirection("en", "rtl") == Direction::Rtl && languageDirection("ar", "") == Direction::Rtl);
    CHECK(!hasRtl("Hello, мир 日本") && hasRtl("שלום") && hasRtl("abc سلام"));
    CHECK(firstStrong(U"123 שלום abc") == Direction::Rtl && firstStrong(U"!? abc שלום") == Direction::Ltr);
    CHECK(toVisual("plain text") == "plain text");   // no RTL characters: untouched
}

void testHebrewReorder() {
    // "שלום" (shin lamed vav final-mem) reads right to left: drawn left to right it is reversed.
    CHECK(visualOrder(U"שלום") == U"םולש");
    // Numbers keep their order inside right-to-left text: "שלב 12" -> "12 בלש"
    CHECK(visualOrder(U"שלב 12") == U"12 בלש");
    // A Latin word inside RTL keeps its order and the runs swap: "אב GO גד" -> "דג GO בא"
    CHECK(visualOrder(U"אב GO גד") == U"דג GO בא");
    // Brackets mirror in RTL runs: "(אב)" -> "(בא)"
    CHECK(visualOrder(U"(אב)") == U"(בא)");
    // Hebrew inside an English sentence: only the Hebrew run is reversed.
    CHECK(visualOrder(U"Say אב now") == U"Say בא now");
    // A decimal number stays one number: "3.5 אב" in an RTL line -> "בא 3.5"
    CHECK(visualOrder(U"3.5 אב", Direction::Rtl) == U"בא 3.5");
    // Trailing space stays at the logical end (paragraph level), punctuation joins the RTL run.
    CHECK(visualOrder(U"אב!", Direction::Rtl) == U"!בא");
}

void testArabicShaping() {
    // "سلام" = seen lam alef meem: seen initial, lam+alef ligature (final, joined to seen), meem isolated.
    const auto shaped = shapeArabic(U"سلام");
    CHECK(shaped == U"ﺳﻼﻡ");
    // "باب": beh initial, alef final, beh isolated (alef does not join forward).
    CHECK(shapeArabic(U"باب") == U"ﺑﺎﺏ");
    // Medial: "بيت" beh initial, yeh medial, teh final.
    CHECK(shapeArabic(U"بيت") == U"ﺑﻴﺖ");
    // Harakat are transparent: "بَيت" keeps beh initial and the mark.
    CHECK(shapeArabic(U"بَيت") == U"ﺑَﻴﺖ");
    // Isolated "لا" ligature.
    CHECK(shapeArabic(U"لا") == U"ﻻ");
    // Visual: shaped and reversed.
    CHECK(toVisual(u8(U"سلام")) == u8(U"ﻡﻼﺳ"));
    // Arabic with a placeholder value: "النقاط: 25" keeps 25 in order, at the left end.
    const std::u32string v = decodeUtf8(toVisual(u8(U"نقاط: 25")));
    CHECK(v.substr(0, 2) == U"25");
}

void write(const fs::path& path, const std::string& text) {
    fs::create_directories(path.parent_path());
    std::ofstream(path, std::ios::binary) << text;
}

// Fonts of a game, characters that they lack and widths, as nemi_i18n and the editor get them.
void testProjectFonts(const fs::path& font) {
    const fs::path dir = fs::temp_directory_path() / ("nemi-i18n-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const fs::path game = dir / "game", assets = dir / "assets";
    write(game / "game.json", R"({"name": "Play the game", "languages": ["en", "ru", "zh-CN", "de"]})");
    write(game / "fonts/ui.ttf", "junk"); // no font: left out
    fs::create_directories(assets / "fonts");
    fs::copy_file(font, assets / "fonts/ui.ttf");
    const auto one = [&](const char* tag, const std::string& table) {
        write(game / "lang" / (std::string(tag) + ".json"), table);
        return projectAnswer("i18n.fonts", Json::parse(std::string(R"({"lang": ")") + tag + "\"}"), game, assets)[size_t(0)];
    };
    const auto listed = [](const Json& list) {
        std::string out;
        for (const Json& x : list.items()) out += x.str() + ";";
        return out;
    };
    // Noto Sans covers Latin and Cyrillic, not CJK.
    const Json ru = one("ru", R"({"game.name": "Play — Играть"})");
    CHECK(ru["missingCount"].integer() == 0 && listed(ru["fonts"]) == "engine/fonts/ui.ttf;");
    const Json zh = one("zh-CN", R"({"@font": "fonts/more.ttf", "game.name": "开始 Play 开始"})");
    CHECK(zh["missingCount"].integer() == 2 && zh.getStr("missing") == "始开" && listed(zh["keys"]) == "game.name;");
    CHECK(zh.getStr("suggestedFont") == "Noto Sans SC" && listed(zh["fonts"]) == "engine/fonts/ui.ttf;");
    write(game / "fonts/more.ttf", [&] { std::ifstream f(font, std::ios::binary); return std::string(std::istreambuf_iterator<char>(f), {}); }());
    CHECK(listed(one("zh-CN", R"({"@font": "fonts/more.ttf", "game.name": "开"})")["fonts"]) == "engine/fonts/ui.ttf;fonts/more.ttf;");
    const std::pair<const char*, const char*> advice[] = {{"ja", "Noto Sans JP"}, {"ko", "Noto Sans KR"}, {"ar", "Noto Sans Arabic"},
        {"zh-TW", "Noto Sans TC"}, {"he", "Noto Sans Hebrew"}, {"th", "Noto Sans Thai"}, {"hi", "Noto Sans Devanagari"}, {"de", ""}};
    for (const auto& [tag, family] : advice) CHECK(one(tag, R"({"game.name": "开"})").getStr("suggestedFont") == family);
    // Three times the text is about three times as wide, and a line counts, not the whole text.
    const auto wide = [&](const std::string& text) {
        write(game / "lang/de.json", "{\"game.name\": \"" + text + "\"}");
        return projectAnswer("i18n.estimate", Json::parse(R"({"lang": "de"})"), game, assets);
    };
    const Json tripled = wide("Play the gamePlay the gamePlay the game");
    CHECK(tripled.size() == 1 && tripled[size_t(0)]["ratio"].toDouble(0) > 2.9 && tripled[size_t(0)]["ratio"].toDouble(0) < 3.1);
    CHECK(wide("Play the game\\nPlay the game\\nPlay the game!").size() == 0);
    // The program says the same and gives 1 when characters are missing.
    const ToolRun tool = runTool({"fonts", "--project", game.string(), "--lang", "ja"}, assets);
    CHECK(tool.code == 1 && tool.out.find("ja: error: 1 characters have no glyph") == 0 && tool.notes.empty());
    CHECK(runTool({"fonts"}, assets).code == 2 && runTool({"status", "--project", (dir / "none").string()}, assets).code == 1);
    // New languages: game.json and their tables are written.
    CHECK(runTool({"languages", "--project", game.string(), "--add", "fr,ru"}, assets).code == 0 && fs::exists(game / "lang/fr.json"));
    CHECK(listed(projectAnswer("i18n.game", Json::object(), game, assets)["available"]) == "en;ru;zh-CN;de;fr;");
    fs::remove_all(dir);
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "usage: nemi_i18n_text_tests <ui.ttf>\n"); return 2; }
    testUtf8();
    testDirection();
    testHebrewReorder();
    testArabicShaping();
    testProjectFonts(argv[1]);
    std::printf("i18n text tests: ok\n");
    return 0;
}
