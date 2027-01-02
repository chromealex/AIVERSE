// The compatibility CLI copies returned strings before the next game call.
#include "engine/game/fledge/generated/nemi_game_fdg.h"
#include <cstdio>
#include <string>
#include <vector>

#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "parity line %d\n", __LINE__); return 1; } } while (false)

static std::string copy(fl_str s) { return std::string(s.ptr, size_t(s.len)); }

int main() {
    auto plan = nemi_game_fdg_twin_plan(fl_cstr("arena"), fl_cstr("map2"),
        fl_cstr(R"({"rules":"r","maps":[{"file":"map1"}]})"));
    CHECK(plan.len == 3 && copy(plan.ptr[0]) == "game" && copy(plan.ptr[1]) == "arena/r" && copy(plan.ptr[2]) == "arena/map2");
    auto ids = nemi_game_fdg_twin_ids(fl_cstr(R"([3,{"id":""},{"id":"z"},{"id":"a"},{"id":"z"}])"));
    CHECK(ids.len == 3 && copy(ids.ptr[0]) == "z" && copy(ids.ptr[1]) == "a" && copy(ids.ptr[2]) == "z");
    auto report = fl_cstr(R"({"ok":true,"twinned":["z"],"missing":["a"]})");
    int64_t status = 2;
    auto loose = copy(nemi_game_fdg_twin_report(report, UINT64_MAX, false, {&status, 1}));
    CHECK(status == 0 && loose == R"(LUA TWIN PARITY {"ok":true,"twinned":["z"],"missing":["a"],"seed":-1})");
    auto strict = copy(nemi_game_fdg_twin_report(report, 42, true, {&status, 1}));
    CHECK(status == 1 && strict == R"(LUA TWIN PARITY {"ok":false,"twinned":["z"],"missing":["a"],"seed":42})");
    auto bad = copy(nemi_game_fdg_twin_report(fl_cstr("{"), 0, true, {&status, 1}));
    CHECK(status == 2 && !bad.empty());
}
