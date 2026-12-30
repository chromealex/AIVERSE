// Exercise the generated ABI used by the native compatibility runner.
// The expected values are the fields set by apps/headless/main.cpp at e4c58bf278.
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <string>
#include <vector>

#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "options line %d\n", __LINE__); std::exit(1); } } while (false)

static HeadlessFlags flags;
static std::vector<std::string> parse(std::initializer_list<const char*> args) {
    std::vector<fl_str> words;
    for (auto s : args) words.push_back(fl_cstr(s));
    auto strings = nemi_game_fdg_options({words.data(), int64_t(words.size())}, fl_cstr("default"), {&flags, 1});
    std::vector<std::string> result;
    for (int i = 0; i < strings.len; ++i) result.emplace_back(strings.ptr[i].ptr, size_t(strings.ptr[i].len));
    return result;
}

int main() {
    auto base = parse({});
    CHECK(base.size() == 18 && base[0] == "default" && base[8] == "auto");
    CHECK(flags.seed == 1 && flags.maxSeconds == 1800 && flags.desyncAt == UINT32_MAX && flags.desyncDetail == 2);
    CHECK(flags.workers == -1 && flags.benchBody == -1 && flags.benchFlow == -1 && flags.planetHpa == -1);
    CHECK(flags.playtestFrames && flags.playtestTwin && flags.twinTicks == 1200 && flags.restoreTicks == 100);
    auto all = parse({"--project","ignored","--project","p","--map","m","--replay","r","--record","out",
        "--desync-report","d","--desync-diff","A","B","--generate","g","--symmetry","s","--gen-out","o",
        "--gen-params","params","--save","save","--load","load","--checksum-log","sum","--tick-times","times",
        "--playtest","play","--playtest-report","report","--softlock","soft","--seed","18446744073709551615",
        "--at","19","--detail","0","--with-state","--players","4","--max-seconds","60","--save-at","21",
        "--bench-paths","1","--bench-clear","2","--bench-nav","3","--bench-body","4","--bench-group","5",
        "--bench-flow","on","--bench-ratio","0.125","--planet-hpa","off","--workers","6","--profile","--quiet",
        "--dump","--lua-twin-parity","--require-twins","--twin-ticks","42","--difficulty","2","--stuck-seconds","1.5",
        "--dead-end-seconds","2.25","--idle-seconds","3e1","--frozen-seconds","4","--no-frames","--no-twin"});
    CHECK((all == std::vector<std::string>{"p","m","r","out","d","A","B","g","s","o","params","save","load","sum","times","play","report","soft"}));
    CHECK(flags.seed == UINT64_MAX && flags.desyncAt == 19 && flags.desyncDetail == 1 && flags.desyncState);
    CHECK(flags.players == 4 && flags.maxSeconds == 60 && flags.saveAt == 21 && flags.workers == 6);
    CHECK(flags.benchPaths == 1 && flags.benchClear == 2 && flags.benchNav == 3 && flags.benchBody == 4);
    CHECK(flags.benchGroup == 5 && flags.benchFlow == 1 && flags.planetHpa == 0);
#ifdef NEMI_NUMERIC_FLOAT
    CHECK(std::bit_cast<double>(flags.ratioBits) == 0.125);
#else
    CHECK(flags.ratioBits == 8192);
#endif
    CHECK(flags.profile && flags.quiet && flags.dump && flags.luaTwinParity && flags.requireTwins && flags.twinTicks == 42);
    CHECK(flags.difficulty == 2 && flags.stuckSeconds == 1.5 && flags.deadEndSeconds == 2.25);
    CHECK(flags.idleSeconds == 30 && flags.frozenSeconds == 4 && !flags.playtestFrames && !flags.playtestTwin);
    CHECK(parse({"--verify-restore-at","7","--verify-restore-ticks","81","--cow-snapshots"}).size() == 18);
    CHECK(flags.verifyRestore && flags.restoreAt == 7 && flags.restoreTicks == 81 && flags.cowSnapshots);
    CHECK((parse({"--desync-diff","a"}) == std::vector<std::string>{"",""}));
    CHECK(parse({"--bad"}).at(0).starts_with("usage: nemi_headless"));
    CHECK(parse({"--verify-restore-at","1","--replay","x"}).at(1) == "restore verification requires a normal match");
    CHECK(parse({"--seed","bad"}).at(1) == "error: --seed: expected an integer");
    nemi_game_fdg_thread_end();
    std::puts("headless options passed");
}
