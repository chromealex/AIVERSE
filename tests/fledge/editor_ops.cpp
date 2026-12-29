// Operations of the editor in Fledge (apps/editor/fledge/EditorOps.h): what they are called, what they ask for, and what they refuse. The
// steps were compared with the C++ operations from before over 43000 random calls.
#include "apps/editor/fledge/EditorOps.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <set>
#include <stdexcept>
using namespace nemi;

namespace {
std::string step(const char* group, const char* name, const char* params, const char* around = "{\"dir\":\"/game\"}", const char* file = "") {
    try {
        return fledge::editorOpStep(group, name, params, around, file);
    } catch (const std::runtime_error& e) {
        return std::string("! ") + e.what();
    }
}

void check(const std::string& got, const std::string& want) {
    if (got != want) std::fprintf(stderr, "got  %s\nwant %s\n", got.c_str(), want.c_str());
    NEMI_TEST_CHECK(got == want);
}
} // namespace

int main() {
    std::set<std::string> names;
    for (const char* group : {"cloud", "fog", "haptics", "packages", "port"})
        for (const auto& op : fledge::editorOps(group)) {
            NEMI_TEST_CHECK(names.insert(op.name).second && !op.about.empty() && op.schema.starts_with("{\"properties\":"));
        }
    NEMI_TEST_CHECK(names.size() == 43);
    NEMI_TEST_CHECK(fledge::editorOps("none").empty());

    check(step("packages", "package_add", R"({"id":"stone@^1.0","force":true})"),
          R"({"tool":"tools/pkg/nemi_pkg.py","args":["add","stone@^1.0","--project","/game","--force"],"note":"Пакет: stone@^1.0"})");
    check(step("packages", "package_add", "{}"), "! id is required (package id, optionally id@range)");
    check(step("packages", "package_status", "{}", R"({"dir":""})"), "! no project is open (or pass project)");
    const char* catalog = R"({"skills":[{"id":"a","path":"skills/x/a/SKILL.md"},{"id":"b","path":"skills/../b"}]})";
    check(step("packages", "skill_read", R"({"id":"a"})", "{}", catalog), R"({"file":"skills/x/a/SKILL.md","result":{"id":"a","path":"skills/x/a/SKILL.md"}})");
    check(step("packages", "skill_read", R"({"id":"b"})", "{}", catalog), "! bad skill path");
    check(step("packages", "skill_read", R"({"id":"c"})", "{}", catalog), "! unknown skill: c (use skill_list or skill_search)");

    // A secret is marked, so that the host does not put it into a command line.
    check(step("cloud", "cloud_build_login", R"({"token":"t"})"), R"({"tool":"tools/cloudbuild/cloud_build.py","args":["login","--token-file",{"secret":"t"}]})");
    check(step("cloud", "cloud_build_start", R"({"platforms":["Web","ios"],"protect":true})"),
          R"({"tool":"tools/cloudbuild/cloud_build.py","args":["start","--project","/game","--platforms","web,ios","--config","Release","--protect"]})");
    check(step("cloud", "cloud_build_status", "{}"), "! runId is required (cloud_build_start / cloud_build_runs)");

    check(step("port", "port_import", R"({"path":"p","options":{"scale":2.50,"mode":"3d"},"mode":"2d"})"),
          R"({"port":["import",{"path":"p","options":{"scale":2.50,"mode":"3d"},"mode":"2d","scale":2.50}]})");
    check(step("fog", "fog_preset", R"({"preset":"paper"})", R"({"dir":"/game","rules.fogOfWar":{"memory":"all","color":[1],"preset":"clouds"}})"),
          R"({"call":["rules_set",{"path":"fogOfWar","value":{"memory":"all","preset":"paper"}}]})");
    check(step("fog", "fog_volume", R"({"enabled":true,"fog":1})"), "! unknown key fog");

    const std::string saved = step("haptics", "haptics_set", R"({"haptics":{"rules":[]},"expectedVersion":"null"})");
    NEMI_TEST_CHECK(saved.starts_with(R"({"save":"haptics","value":{"rules":[]},"history":)") && saved.find("\"changed\":true") != std::string::npos);
    check(step("haptics", "haptics_set", R"({"haptics":null,"expectedVersion":"{}"})"), "! Haptic settings changed. Read haptics_get again before saving.");
    check(step("haptics", "haptics_preview", R"({"effect":"none"})"), "! unknown effect 'none': pass effect (an id), definition or event");
    std::puts("editor ops: ok");
}
