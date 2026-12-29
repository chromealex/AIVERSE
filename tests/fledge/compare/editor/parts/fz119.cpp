#include "apps/editor/core/WizardAgent.h"
#if __has_include("apps/studio-native/StudioGameWizard.h")
#include "apps/studio-native/StudioGameWizard.h"
#define ASK(p, a) nemi::studio::studioWizardSpec("@OLD@", p, a).toJson()
#else
#include "apps/editor/core/GameWizard.h"
#define ASK(p, a) nemi::editor::wizardStudioAnswers("@OLD@", p, a)
#endif
#include <random>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <chrono>
using namespace nemi::editor;
int main(int c, char** v) {
    if (c < 2) {
        std::mt19937 R(7);
        const char* vals[] = {"\"auto\"", "\"skirmish\"", "\"nope\"", "[\"ru\",\"en\"]", "[\"xx\"]", "[\"web\"]", "5", "-3", "1.7e3", "99999999999", "true", "false", "null", "\"/a\"", "\"small\"", "\"none\"", "[]", "{\"a\":1}", "[\"steam\"]", "\"\""};
        const char* names[] = {"title", "genre", "genre", "languages", "languages", "platforms", "stores", "mapPreset", "mapSize", "tutorial", "levels", "bossEvery", "seed", "xpPerLevel", "startResourcesPercent", "ads", "artDir", "ai", "location", "agent", "artUrl", "features", "zz"};
        int good = 0;
        for (int i = 0; i < 20000; ++i) {
            std::string t = "{";
            for (int k = 0, n = int(R() % 5); k < n; ++k) t += std::string(k ? "," : "") + "\"" + names[R() % 23] + "\":" + vals[R() % 20];
            try { const auto j = ASK(nemi::Json::parse(t + "}"), "/a"); std::printf("%s\n", j.dump(-1).c_str()); ++good; } catch (const std::exception& e) { std::printf("! %s\n", e.what()); }
        }
        std::printf("good %d\n", good); return 0;
    }
    for (auto id : {"claude-code", "codex", "x"}) std::printf("%s=%s\n", id, agentCliPath(id).c_str());
    for (auto id : {"claude-code", "codex", "x"}) {
        AgentRun r; std::string e;
        bool ok = r.start(id, v[1], std::string(v[1]) + "/ta'sk", std::string(v[1]) + "/log", &e, "--x 'y z'");
        std::printf("%d %s\n", ok, e.c_str());
        while (ok && r.running()) std::this_thread::sleep_for(std::chrono::milliseconds(20));
        for (auto& l : r.takeLines()) std::printf("| %s\n", l.c_str());
    }
}
