// Projects of 4.x with files in every state are brought to this engine: reports and new files, with the digest of the C++ before the move.
#include "engine/data/Json.h"
#include "tests/TestCheck.h"
#include "tools/migrate/ProjectMigrate.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

using namespace nemi;
namespace fs = std::filesystem;

static uint64_t state = 0xcbf29ce484222325ull;
static void add(const std::string& text) {
    for (unsigned char c : text) state = (state ^ c) * 0x100000001b3ull;
}

static uint32_t seed = 7;
static uint32_t any(uint32_t count) { return seed = seed * 1664525u + 1013904223u, (seed >> 16) % count; }
template <size_t N> static const char* one(const char* const (&list)[N]) { return list[any(uint32_t(N))]; }

static std::string row(const char* const* words, uint32_t count, uint32_t most) {
    std::string out;
    for (uint32_t i = any(most); i > 0; --i) out += words[any(count)];
    return out;
}

static void value(std::string& out, int deep) {
    static const char* const names[] = {"topDown", "directControl", "royale", "lastStanding", "actor", "rules", "mode", "x", "include"};
    static const char* const simple[] = {"\"battleRoyale\"", "1", "null", "\"royale\"", "\"a\\\"b}\"", "[]", "0.50", "true"};
    static const char* const gaps[] = {"", "", " ", "\n", "/* } \" */", "// \"royale\": {\n"};
    if (deep > 0 && (deep > 3 || any(2))) {
        out += one(simple);
        return;
    }
    out += "{";
    for (uint32_t i = 0, count = any(5); i < count; ++i) {
        if (i) out += ",";
        out += one(gaps);
        out += "\"";
        out += one(names);
        out += "\"";
        out += one(gaps);
        out += ":";
        value(out, deep + 1);
    }
    out += one(gaps);
    out += "}";
}

static std::string input() {
    static const char* const names[] = {"FPS", "RTS.TopDown", "RTS.TopDownAbilities", "RTS.Gameplay", "Character", "MyRTS.X"};
    const bool asset = any(2);
    std::string out = asset ? R"({"version":1,"actions":[{"name":"FPS","type":"bool"}], "contexts" : [ // ])" "\n" : R"({"version":1,"rebindings":[)";
    for (uint32_t i = 0, count = any(4); i < count; ++i) {
        if (i) out += " , ";
        out += asset ? "{\"name\" : \"" : "{\"context\" : \"";
        out += one(names);
        out += asset ? "\",\"mappings\":[]}" : "\",\"id\":" + std::to_string(i + 1) + ",\"control\":{\"device\":\"keyboard\",\"code\":\"A\"}}";
    }
    return out + "]}";
}

int main() {
    static const char* const code[] = {"aiverse::", "namespace aiverse {", "AIVERSE_API ", "com.aiverse.platform", "\"aiverse.data\" ", "aiverseMacro ",
                                       "kHookSpeed ", "xkHookSpeed ", "function damage(", "function damages(", "\n", " Aiverse ", "// AIVERSE "};
    static const char* const cmake[] = {"target_link_libraries(g ", "nemi_native_module(m LINK ", "nemi_fps ", "NEMI::fps ", "aiverse_fps ",
                                        "AIVERSE::fps_bots;", "NEMI::lib_battle_royale)", "nemi_native_use_libraries(g ", "battle-royale ", ")\n",
                                        "# nemi_fps\n", "\"NEMI::fps\" ", "my_nemi_fps ", "#[=[ nemi_fps ]=] "};
    static const char* const formats[] = {"{\"format\" : 1}", "{}", "// mine\n{\"engine\":\"4.2\",\"format\":4,\"x\":0.50}", "{\"format\":5}", "{\"format\":9}",
                                          "{\"format\":4.1}", "{\"engine\":[]}", "[]", "{"};
    static const char* const games[] = {R"({"name":"A: b/c","topDown":{"camera":1}})", R"({"rules":"conf/base.json","maps":["stages/a.json",{"file":"stages/b.json"}]})",
                                        R"({"name":"Game","maps":[{"file":"stages/b.json"}]})"};
    const fs::path root = fs::temp_directory_path() / "nemi_project_steps_test";
    std::vector<std::string> made;
    const auto put = [&](const char* name, const std::string& text) {
        fs::create_directories((root / name).parent_path());
        std::ofstream(root / name, std::ios::binary) << text;
    };
    int edits = 0, refused = 0;
    for (int run = 0; run < 250; ++run) {
        fs::remove_all(root);
        put("game.json", one(games));
        for (const char* name : {"G.nemi", "G.aiverse", "A.rtsproj"}) if (!any(3)) put(name, one(formats));
        for (const char* name : {"rules.json", "conf/base.json", "maps/a.json", "stages/a.json", "stages/b.json", "settings.json", "Builds/a.json"})
            if (!any(3)) {
                std::string text;
                value(text, 0);
                put(name, text);
            }
        for (const char* name : {"input/a.json", "input/p/b.json", "inputs/c.json"}) if (any(2)) put(name, input());
        for (const char* name : {"native/m.cpp", "native/a.H", "s/t.lua", "x.txt", "java/A.java"}) if (any(2)) put(name, row(code, std::size(code), 8));
        for (const char* name : {"native/CMakeLists.txt", "a.cmake"}) if (any(2)) put(name, row(cmake, std::size(cmake), 12));

        const auto plan = migrate::reviewProject(root, "6.0.0");
        add(std::to_string(migrate::projectFormat(root)) + plan.report.toJson().dump(1) + plan.report.text());
        for (const auto& edit : plan.edits) {
            add(edit.path.lexically_relative(root).generic_string() + (edit.create ? " new" : "") + "\n" + edit.before + "\n" + edit.after);
            ++edits;
        }
        refused += !plan.report.errors.empty();
        if (run % 5) continue;
        const auto done = migrate::migrateProject(root, false, "6.0.0");
        NEMI_TEST_CHECK(done.applied == plan.report.errors.empty());
        for (const auto& edit : plan.edits) {
            std::ifstream file(edit.path, std::ios::binary);
            NEMI_TEST_CHECK(std::string(std::istreambuf_iterator<char>(file), {}) == edit.after);
        }
    }
    fs::remove_all(root);
    std::printf("project steps: %d files, %d refused, %016llx\n", edits, refused, static_cast<unsigned long long>(state));
    std::fflush(stdout);
    NEMI_TEST_CHECK(edits > 250 && refused > 20 && refused < 200);
    NEMI_TEST_CHECK(state == 0xdc3b55c954f6421eull);
}
