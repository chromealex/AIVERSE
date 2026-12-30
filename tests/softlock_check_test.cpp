// "Cannot get stuck" prover (engine/playtest/SoftlockCheck.h, docs/softlock-check.md): hand-made maps with known answers,
// and random small maps against an independent cell-by-cell search without regions or reductions.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>
#include <string>
#include "AlwaysCheck.h"
#include "engine/playtest/SoftlockCheck.h"

using namespace nemi::playtest;
using When = SoftlockAction::When;

namespace {
// '#' wall, everything else walkable; `find` gives the cells of a letter.
struct Board {
    int w = 0, h = 0;
    std::string cells;
    explicit Board(std::vector<std::string> rows) : w(int(rows[0].size())), h(int(rows.size())) { for (auto& r : rows) { NEMI_TEST_CHECK(int(r.size()) == w); cells += r; } }
    std::vector<int> find(char c) const { std::vector<int> v; for (size_t i = 0; i < cells.size(); ++i) if (cells[i] == c) v.push_back(int(i)); return v; }
    SoftlockMap map() const {
        SoftlockMap m;
        m.cells = w * h;
        for (char c : cells) m.walkable.push_back(c != '#');
        m.steps = [b = *this](int c, std::vector<SoftlockStep>& out) {
            const int x = c % b.w, y = c / b.w;
            const auto open = [&](int px, int py) { return px >= 0 && py >= 0 && px < b.w && py < b.h && b.cells[size_t(py * b.w + px)] != '#'; };
            for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
                if ((!dx && !dy) || !open(x + dx, y + dy)) continue;
                if (dx && dy && (!open(x + dx, y) || !open(x, y + dy))) continue;
                out.push_back({(y + dy) * b.w + x + dx, dx && dy ? y * b.w + x + dx : -1, dx && dy ? (y + dy) * b.w + x : -1});
            }
        };
        if (!find('S').empty()) m.starts = find('S');
        return m;
    }
};

SoftlockAction act(std::string name, std::vector<int> cells, When when = When::Choice) { SoftlockAction a; a.name = std::move(name); a.cells = std::move(cells); a.when = when; return a; }

bool cmp(int64_t a, SoftlockCmp c, int64_t b) {
    switch (c) { case SoftlockCmp::Ge: return a >= b; case SoftlockCmp::Gt: return a > b; case SoftlockCmp::Le: return a <= b;
                 case SoftlockCmp::Lt: return a < b; case SoftlockCmp::Eq: return a == b; case SoftlockCmp::Ne: return a != b; }
    return false;
}

// The oracle: one state per (cell, gates, used, variables). Only maps whose variables stay bounded.
struct Naive {
    const SoftlockMap& m;
    using S = std::tuple<int, int, std::vector<char>, std::vector<char>, std::vector<int64_t>>;   // cell, end, gates, used, vars
    bool blocked(const S& s, int cell) const { for (size_t g = 0; g < m.gates.size(); ++g) if (!std::get<2>(s)[g] && std::count(m.gates[g].cells.begin(), m.gates[g].cells.end(), cell)) return true; return false; }
    std::vector<size_t> gatesAt(int cell) const { std::vector<size_t> v; for (size_t g = 0; g < m.gates.size(); ++g) if (std::count(m.gates[g].cells.begin(), m.gates[g].cells.end(), cell)) v.push_back(g); return v; }
    bool can(const SoftlockAction& a, size_t i, const S& s) const {
        if (!a.possible || (a.once && std::get<3>(s)[i])) return false;
        for (auto& n : a.needs) if (!cmp(std::get<4>(s)[size_t(n.var)], n.cmp, n.value)) return false;
        return true;
    }
    void apply(size_t i, S& s, int depth = 0) const {
        auto& a = m.actions[i];
        const auto before = std::get<4>(s);
        if (a.once) std::get<3>(s)[i] = 1;
        for (auto& e : a.effects) { auto& v = std::get<4>(s)[size_t(e.var)]; v = e.add ? v + e.value : e.value; if (m.vars[size_t(e.var)].floorZero) v = std::max<int64_t>(0, v); v = std::min<int64_t>(v, 12); }
        for (int g : a.opens) std::get<2>(s)[size_t(g)] = 1;
        for (int g : a.closes) std::get<2>(s)[size_t(g)] = 0;
        if (a.goal && !std::get<1>(s)) std::get<1>(s) = 1;
        if (a.lose && !std::get<1>(s)) std::get<1>(s) = 2;
        for (size_t r = 0; depth <= 32 && r < m.actions.size() && !std::get<1>(s); ++r) {
            auto& t = m.actions[r];
            if (t.when == When::Rise && !cmp(before[size_t(t.rise.var)], t.rise.cmp, t.rise.value) && cmp(std::get<4>(s)[size_t(t.rise.var)], t.rise.cmp, t.rise.value) && can(t, r, s)) apply(r, s, depth + 1);
        }
    }
    std::vector<size_t> enterAt(int cell) const { std::vector<size_t> v; for (size_t i = 0; i < m.actions.size(); ++i) if (m.actions[i].when == When::Enter && m.actions[i].possible && std::count(m.actions[i].cells.begin(), m.actions[i].cells.end(), cell)) v.push_back(i); return v; }
    bool alike(int a, int b) const { return b < 0 || (gatesAt(a) == gatesAt(b) && enterAt(a) == enterAt(b)); }
    void arrive(S& s, int from) const {   // entry actions happen when stepping in from a cell outside of them
        const auto was = from < 0 ? std::vector<size_t>{} : enterAt(from);
        const auto now = enterAt(std::get<0>(s));
        if (now == was) return;
        for (size_t i : now) if (!std::get<1>(s) && can(m.actions[i], i, s)) apply(i, s);
    }
    SoftlockStatus run() const {
        S first{m.starts[0], 0, {}, std::vector<char>(m.actions.size(), 0), {}};
        for (auto& g : m.gates) std::get<2>(first).push_back(g.open);
        for (auto& v : m.vars) std::get<4>(first).push_back(v.initial);
        for (size_t i = 0; i < m.actions.size(); ++i) if (m.actions[i].when == When::Start && can(m.actions[i], i, first)) apply(i, first);
        arrive(first, -1);
        std::map<S, int> ids{{first, 0}};
        std::vector<S> all{first};
        std::vector<std::vector<int>> back(1);
        std::vector<SoftlockStep> steps;
        for (size_t cur = 0; cur < all.size(); ++cur) {
            const S s = all[cur];
            if (std::get<1>(s)) continue;
            const auto add = [&](S t) {
                auto [it, fresh] = ids.emplace(t, int(all.size()));
                if (fresh) { all.push_back(t); back.emplace_back(); NEMI_TEST_CHECK(all.size() < 400000); }
                back[size_t(it->second)].push_back(int(cur));
            };
            const int c = std::get<0>(s);
            steps.clear(); m.steps(c, steps);
            const bool shut = blocked(s, c);
            for (auto& st : steps) {
                // caught inside a closing gate: the rest of the same gate can still be walked, it is not a wall yet
                if (blocked(s, st.cell) && !(shut && alike(c, st.cell) && alike(c, st.cornerA) && alike(c, st.cornerB))) continue;
                if (!shut && ((st.cornerA >= 0 && blocked(s, st.cornerA)) || (st.cornerB >= 0 && blocked(s, st.cornerB)))) continue;
                S t = s; std::get<0>(t) = st.cell; arrive(t, c); add(t);
            }
            for (size_t i = 0; i < m.actions.size(); ++i) {
                auto& a = m.actions[i];
                if (a.when != When::Choice || (!a.cells.empty() && !std::count(a.cells.begin(), a.cells.end(), c)) || !can(a, i, s)) continue;
                S t = s; apply(i, t); add(t);
            }
            for (auto& l : m.links) {
                if (!std::count(l.from.begin(), l.from.end(), c) || blocked(s, l.to)) continue;
                bool ok = true; for (auto& n : l.needs) ok = ok && cmp(std::get<4>(s)[size_t(n.var)], n.cmp, n.value);
                if (!ok) continue;
                S t = s; std::get<0>(t) = l.to; arrive(t, -1); add(t);
            }
        }
        const bool goals = std::any_of(m.actions.begin(), m.actions.end(), [](auto& a) { return a.goal; });
        std::vector<char> safe(all.size(), 0);
        std::vector<int> stack;
        bool any = false;
        for (size_t i = 0; i < all.size(); ++i) {
            const bool good = goals ? std::get<1>(all[i]) == 1 : std::get<1>(all[i]) == 0 && std::get<0>(all[i]) == m.starts[0];
            any = any || good;
            if (good || std::get<1>(all[i]) == 2) { safe[i] = 1; stack.push_back(int(i)); }
        }
        if (!any) return SoftlockStatus::NoGoal;
        while (!stack.empty()) { int u = stack.back(); stack.pop_back(); for (int p : back[size_t(u)]) if (!safe[size_t(p)]) { safe[size_t(p)] = 1; stack.push_back(p); } }
        if (!safe[0]) return SoftlockStatus::NoGoal;
        return std::count(safe.begin(), safe.end(), 0) ? SoftlockStatus::Stuck : SoftlockStatus::Safe;
    }
};

struct Rng { uint64_t s; uint32_t operator()(uint32_t n) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return uint32_t((s >> 11) % n); } };

void known() {
    {   // Step 65 used to require a second page. The next call reuses the same host vector.
        SoftlockMap m;
        SoftlockOptions o;
        o.budget = 0;
        m.cells = 66;
        m.walkable.assign(m.cells, 1);
        NEMI_TEST_CHECK(checkSoftlock(m, o).error == "the map has no cells");
        m.steps = [](int cell, std::vector<SoftlockStep>& out) {
            if (cell) out.push_back({0});
            else for (int i = 1; i < 66; ++i) out.push_back({i});
        };
        m.cells = 65;
        NEMI_TEST_CHECK(checkSoftlock(m, o).error == "the map has no cells");
        m.cells = 66;
        NEMI_TEST_CHECK(checkSoftlock(m, o).error == "budget must be positive");
        o.budget = o.maxFindings = size_t(-1);
        NEMI_TEST_CHECK(checkSoftlock(m, o).error == "no start");
        m.starts = {0};
        const auto* safe = softlockStatusName(SoftlockStatus::Safe);
        const auto r = checkSoftlock(m, o);
        NEMI_TEST_CHECK(r.status == SoftlockStatus::Safe && r.regions == 1 && r.states == 1 && r.returnOnly);
        NEMI_TEST_CHECK(std::string(softlockStatusName(SoftlockStatus::Invalid)) == "invalid");
        NEMI_TEST_CHECK(std::string(softlockStatusName(SoftlockStatus(255))) == "?");
        NEMI_TEST_CHECK(std::string(safe) == "safe");
    }
    {   // a key behind a chute: jumping first loses the key for good
        Board b({"#########", "#K.S.L..#", "#########", "#.D...G.#", "#########"});
        // upper corridor, chute L -> lower corridor; the lower exit needs the key
        auto m = b.map();
        m.vars = {{"key"}};
        auto key = act("key", b.find('K')); key.once = true; key.effects = {{0, true, 1}};
        auto exit = act("exit", b.find('G')); exit.goal = true; exit.needs = {{0, SoftlockCmp::Ge, 1}};
        m.actions = {key, exit};
        m.links = {{"chute", b.find('L'), b.find('D')[0], {}}};
        for (bool reduce : {true, false}) {
            SoftlockOptions o; o.reduce = reduce;
            auto r = checkSoftlock(m, o);
            NEMI_TEST_CHECK(r.status == SoftlockStatus::Stuck && r.findings.size() == 1);
            NEMI_TEST_CHECK(r.findings[0].way.size() == 2 && r.findings[0].way.back().kind == SoftlockMove::Kind::Link && r.findings[0].missed == std::vector<int>{1});
            NEMI_TEST_CHECK(r.solution.size() == 4 && r.neverUsed.empty());   // start, key, chute, exit
        }
        m.links.push_back({"stairs", b.find('D'), b.find('S')[0], {}});
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Safe);
        // stairs that need the key do not help whoever forgot it
        m.links.back().needs = {{0, SoftlockCmp::Ge, 1}};
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Stuck);
    }
    {   // small keys: two doors, one key each, the second key behind the first door only
        Board b({"##########", "#S.K.A.G##", "#.######.#", "#.B....#.#", "##########"});
        auto m = b.map();
        m.vars = {{"key"}};
        m.gates = {{"door A", b.find('A')}, {"door B", b.find('B')}};
        auto key = act("key", b.find('K')); key.once = true; key.effects = {{0, true, 1}};
        const auto door = [&](const char* n, int g, int cell) { auto a = act(n, {cell}); a.once = true; a.needs = {{0, SoftlockCmp::Ge, 1}}; a.effects = {{0, true, -1}}; a.opens = {g}; return a; };
        auto exit = act("exit", b.find('G')); exit.goal = true;
        m.actions = {key, door("open A", 0, b.find('A')[0] - 1), door("open B", 1, b.find('B')[0] - 1), exit};
        auto r = checkSoftlock(m);
        NEMI_TEST_CHECK(r.status == SoftlockStatus::Stuck && r.findings.size() == 1 && r.findings[0].way.back().index == 2);   // the key wasted on door B
        NEMI_TEST_CHECK(r.findings[0].closedGates == std::vector<int>{0});
        auto second = act("second key", {b.find('B')[0] + 1}); second.once = true; second.effects = {{0, true, 1}};
        m.actions.push_back(second);
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Safe);
    }
    {   // a door that shuts behind the player, and the same with a lever inside
        Board b({"########", "#S.D.T.#", "########"});
        auto m = b.map();
        m.gates = {{"door", b.find('D'), true}};
        auto trap = act("trap", b.find('T'), When::Enter); trap.closes = {0};
        m.actions = {trap};
        auto r = checkSoftlock(m);
        NEMI_TEST_CHECK(r.returnOnly && r.status == SoftlockStatus::Stuck && r.findings[0].way.back().kind == SoftlockMove::Kind::Enter && r.findings[0].closedGates == std::vector<int>{0});
        auto lever = act("lever", {b.find('T')[0] + 1}); lever.opens = {0};
        m.actions.push_back(lever);
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Stuck);   // walking back out over the trap shuts the door again
        m.actions[1].cells = {b.find('T')[0] - 1};
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Safe);
        m.actions[1].possible = false;   // the puzzle on the lever has no solution
        r = checkSoftlock(m);
        NEMI_TEST_CHECK(r.status == SoftlockStatus::Stuck && r.impossible == std::vector<int>{1});
    }
    {   // an unreachable goal, a rising counter that opens the way, defeat is not a dead end
        Board b({"###########", "#S.A.B.D.G#", "###########"});
        auto m = b.map();
        m.vars = {{"seals"}};
        m.gates = {{"door", b.find('D')}};
        auto one = act("seal A", b.find('A'), When::Enter), two = act("seal B", b.find('B'), When::Enter);
        for (auto* a : {&one, &two}) { a->once = true; a->effects = {{0, true, 1}}; }
        auto open = act("both seals", {}, When::Rise); open.rise = {0, SoftlockCmp::Ge, 2}; open.opens = {0};
        auto exit = act("exit", b.find('G'), When::Enter); exit.goal = true;
        m.actions = {one, two, open, exit};
        auto r = checkSoftlock(m);
        NEMI_TEST_CHECK(r.status == SoftlockStatus::Safe && r.neverUsed.empty());
        m.actions[2].rise.value = 3;
        r = checkSoftlock(m);
        NEMI_TEST_CHECK(r.status == SoftlockStatus::NoGoal && r.findings.size() == 1 && r.findings[0].closedGates == std::vector<int>{0});
        NEMI_TEST_CHECK((r.neverUsed == std::vector<int>{2, 3}));
        m.actions[2].rise.value = 2;
        auto lava = act("lava", {b.find('D')[0] + 1}, When::Enter); lava.lose = true; lava.needs = {{0, SoftlockCmp::Ge, 5}};
        m.actions.push_back(lava);
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Safe);
    }
    {   // 24 independent pickups: hopeless without the reduction, a handful of states with it
        Board b({"##############################", "#S........................G..#", "##############################"});
        auto m = b.map();
        for (int i = 0; i < 24; ++i) {
            m.vars.push_back({"k" + std::to_string(i)});
            auto a = act("pick", {b.w + 2 + i}); a.once = true; a.effects = {{i, true, 1}};
            m.actions.push_back(a);
        }
        auto exit = act("exit", b.find('G')); exit.goal = true;
        for (int i = 0; i < 24; ++i) exit.needs.push_back({i, SoftlockCmp::Ge, 1});
        m.actions.push_back(exit);
        auto r = checkSoftlock(m);
        NEMI_TEST_CHECK(r.status == SoftlockStatus::Safe && r.states < 40);
        SoftlockOptions o; o.reduce = false; o.budget = 5000;
        NEMI_TEST_CHECK(checkSoftlock(m, o).status == SoftlockStatus::BudgetExceeded);
        m.starts.clear();
        NEMI_TEST_CHECK(checkSoftlock(m).status == SoftlockStatus::Invalid);
    }
}

// Usage: softlock_check_test [first seed] [last seed]
void randomMaps(uint64_t firstSeed, uint64_t lastSeed) {
    int seen[5] = {};
    size_t with = 0, without = 0;
    for (uint64_t seed = firstSeed; seed <= lastSeed; ++seed) {
        Rng rng{seed * 0x9E3779B97F4A7C15ull | 1};
        const int w = 5 + int(rng(3)), h = 3 + int(rng(2));
        std::vector<std::string> rows(size_t(h), std::string(size_t(w), '.'));
        for (auto& r : rows) for (char& c : r) if (rng(100) < 28) c = '#';
        rows[0][0] = 'S';
        Board b(rows);
        auto m = b.map();
        std::vector<int> free;
        for (int i = 0; i < m.cells; ++i) if (m.walkable[size_t(i)]) free.push_back(i);
        const auto cell = [&] { return free[rng(uint32_t(free.size()))]; };
        m.vars = {{"a"}, {"b", int64_t(rng(2)), rng(2) == 0}};
        for (uint32_t g = 0, n = rng(4); g < n; ++g) { SoftlockGate gate{"g", {cell()}, rng(3) == 0}; if (rng(3) == 0) gate.cells.push_back(cell()); m.gates.push_back(gate); }
        const auto need = [&] { return SoftlockNeed{int(rng(2)), rng(4) ? SoftlockCmp::Ge : SoftlockCmp(rng(6)), int64_t(rng(3))}; };
        for (uint32_t i = 0, n = 2 + rng(5); i < n; ++i) {
            auto a = act("x", {cell()}, rng(3) ? When::Choice : When::Enter);
            if (rng(8) == 0) { a.when = When::Rise; a.cells.clear(); a.rise = need(); }
            if (rng(12) == 0) { a.when = When::Start; a.cells.clear(); }
            a.once = rng(4) != 0;
            if (rng(2)) a.needs.push_back(need());
            if (rng(3)) { int v = int(rng(2)); int64_t d = rng(4) ? 1 : -1; if (d < 0) { a.needs.push_back({v, SoftlockCmp::Ge, 1}); a.once = true; } a.effects.push_back({v, a.once && rng(4) != 0, d < 0 ? (a.once ? -1 : 0) : 1}); if (!a.effects[0].add && a.effects[0].value < 0) a.effects[0].value = 0; }
            if (!m.gates.empty() && rng(2)) (rng(4) ? a.opens : a.closes).push_back(int(rng(uint32_t(m.gates.size()))));
            if (rng(25) == 0) a.lose = true;
            if (rng(15) == 0) a.possible = false;
            m.actions.push_back(a);
        }
        if (rng(5)) { auto g = act("goal", {cell()}, rng(2) ? When::Choice : When::Enter); g.goal = true; if (rng(3) == 0) g.needs.push_back(need()); m.actions.push_back(g); }
        for (uint32_t i = 0, n = rng(4); i < n; ++i) { SoftlockLink l{"l", {cell()}, cell(), {}}; if (rng(4) == 0) l.needs.push_back(need()); m.links.push_back(l); }
        const auto truth = Naive{m}.run();
        SoftlockOptions full; full.reduce = false;
        const auto a = checkSoftlock(m), c = checkSoftlock(m, full);
        if (a.status != truth || c.status != truth) {
            std::printf("seed %llu: truth %s, reduced %s, full %s\n", (unsigned long long)seed, softlockStatusName(truth), softlockStatusName(a.status), softlockStatusName(c.status));
            for (auto& r : rows) std::printf("  %s\n", r.c_str());
            for (auto& x : m.gates) { std::printf("  gate open=%d cells", x.open); for (int k : x.cells) std::printf(" %d", k); std::puts(""); }
            for (auto& x : m.actions) {
                std::printf("  action when=%d cell=%d once=%d goal=%d lose=%d possible=%d", int(x.when), x.cells.empty() ? -1 : x.cells[0], x.once, x.goal, x.lose, x.possible);
                if (x.when == When::Rise) std::printf(" rise(%d %d %d)", x.rise.var, int(x.rise.cmp), int(x.rise.value));
                for (auto& n : x.needs) std::printf(" need(%d %d %d)", n.var, int(n.cmp), int(n.value));
                for (auto& e : x.effects) std::printf(" effect(%d add=%d %d)", e.var, e.add, int(e.value));
                for (int g : x.opens) std::printf(" opens %d", g);
                for (int g : x.closes) std::printf(" closes %d", g);
                std::puts("");
            }
            for (auto& l : m.links) { std::printf("  link %d -> %d", l.from[0], l.to); for (auto& n : l.needs) std::printf(" need(%d %d %d)", n.var, int(n.cmp), int(n.value)); std::puts(""); }
            for (auto& v : m.vars) std::printf("  variable starts at %d%s\n", int(v.initial), v.floorZero ? ", never below 0" : "");
            if (!c.findings.empty()) { std::printf("  way:"); for (auto& x : c.findings[0].way) std::printf(" (%d %d at %d)", int(x.kind), x.index, x.cell); std::puts(""); }
            std::fflush(stdout);
            NEMI_TEST_CHECK(false);
        }
        NEMI_TEST_CHECK(a.states <= c.states);
        with += a.states; without += c.states;
        ++seen[int(truth)];
        for (auto& f : a.findings) { NEMI_TEST_CHECK(!f.way.empty() && f.way.front().kind == SoftlockMove::Kind::Start && !f.area.empty()); }
    }
    NEMI_TEST_CHECK(lastSeed - firstSeed < 10000 || (seen[0] > 300 && seen[1] > 300 && seen[2] > 300));
    std::printf("random maps: safe %d, stuck %d, no goal %d; states %zu with the reduction, %zu without\n", seen[0], seen[1], seen[2], with, without);
}
} // namespace

int main(int argc, char** argv) {
    known();
    randomMaps(argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 1, argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 20000);
    std::puts("softlock_check_test: OK");
}
