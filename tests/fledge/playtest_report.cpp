// The report of a playtest: classes, balance and pages, with the digest of the C++ before the move.
#include "engine/playtest/Playtest.h"
#include "tests/TestCheck.h"
#include <cstdio>

using namespace nemi;

static uint64_t mixed(uint64_t state, const std::string& text) {
    for (unsigned char c : text) state = (state ^ c) * 0x100000001b3ull;
    return state;
}

static Json run(int number) {
    static const char* const incidents[] = {R"([])", R"([{"kind": "stuck", "second": 12.25, "player": 1, "detail": "a|b\nc", "frame": "f/1.png"}])",
                                            R"([{"kind": "crash", "second": 3, "failure": true, "detail": "<b>"}, {"kind": "stuck"}, {"kind": "stuck"}])",
                                            R"([{"kind": "script-error"}])", R"([{"kind": "nondeterministic"}])"};
    const int won = number % 7 ? 0 : 1, result = number % 5 ? 1 : number % 2 ? -1 : 0;
    const std::string n = std::to_string(number);
    return Json::parse(R"({"map": ")" + std::string(number % 3 ? "arena" : "valley & co") + R"(", "seed": )" + n + R"(, "result": )" + std::to_string(result) +
                       R"(, "seconds": )" + n + R"(.35, "winner": "Орки", "replay": "r/)" + n + R"(.rep", "incidents": )" + incidents[number % 9 ? number % 2 : number / 9 % 5] +
                       R"(, "players": [{"slot": 0, "team": 1, "name": "Люди", "won": )" + (won ? "true" : "false") + R"(, "commands": 40, "objectsPeak": 12.5, "counters": {"kills": )" + n +
                       R"(, "built": 2}}, {"slot": 1, "team": 2, "name": "\"O\"", "won": )" + (won ? "false" : "true") +
                       R"(, "commands": 7}, {"slot": 2, "passive": true}], "frames": [{"label": "t-40", "path": "f/40.png"}, {"label": "incident-1", "path": "f/1.png"}]})");
}

int main() {
    std::vector<Json> runs;
    uint64_t state = 0xcbf29ce484222325ull;
    for (int i = 0; i < 50; ++i) {
        runs.push_back(run(i));
        state = mixed(state, playtest::classify(runs.back()));
        Json summary = playtest::summarize(runs);
        if (i % 2) summary.set("softlock", Json::parse(R"({"status": "stuck", "summary": "one way", "findings": [{"steps": [{"what": "take the lever"}, {"do": "enter"}], "frame": "f/s.png"}], "notModelled": ["wind"]})"));
        state = mixed(state, summary.dump(-1));
        state = mixed(state, playtest::reportMarkdown(summary, runs));
        state = mixed(state, playtest::reportHtml(summary, runs));
    }
    NEMI_TEST_CHECK(playtest::classify(Json::object()) == "timeout");
    NEMI_TEST_CHECK(playtest::summarize({}).getStr("headline") == "0 runs:");
    const std::string line = playtest::summarize(runs).getStr("headline");
    NEMI_TEST_CHECK(line == "50 runs: crash=1 draw=5 error=1 nondeterministic=1 timeout=5 win=37; findings: crash=1 nondeterministic=1 script-error=1 stuck=25; imbalance: Люди (slot 0) wins 16%, expected 50% (+1)");
    NEMI_TEST_CHECK(state == 0x8c6537d1c2564a17ull);
    std::puts("playtest report: OK");
}
