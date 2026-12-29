// Puzzles over puzzles.fdg and puzzle_*.fdg: random levels, solvers, bots and moves. The digests come from the C++ that they took the place of.
#include "nemilib/bots/PuzzleBot.h"
#include "nemilib/strategy/PuzzleMachine.h"
#include <algorithm>
#include <cstdio>

using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
using namespace nemi::lib::bots;

namespace {

uint64_t sum, state;
int number = 0; // of the case
PuzzleBotSkill skill;

void add(int64_t v) {
    sum = (sum ^ uint64_t(v)) * 1099511628211ull;
    sum ^= sum >> 29;
}
template <class T> void addAll(const std::vector<T>& list) {
    add(int64_t(list.size()));
    for (const T v : list) add(int64_t(v));
}
void add(const Random& rng) { add(int64_t(rng.state())); }
uint32_t pick(size_t n) {
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return uint32_t((state >> 20) % n);
}
void add(const Match3State& s) {
    for (const auto& t : s.tiles) {
        add(t.color);
        add(int(t.special));
    }
    addAll(s.collected);
    add(s.score);
    add(s.moves);
    add(s.lastMove);
    add(s.shuffles);
    add(s.maxChain);
    add(int(s.status));
}

void match3() {
    Match3Level l;
    auto& r = l.rules;
    r.width = 3 + pick(8);
    r.height = 3 + pick(8);
    r.colors = uint8_t(3 + pick(6));
    if (pick(2)) {
        r.holes.assign(size_t(r.width * r.height), 0);
        for (int k = pick(6); k > 0; --k) r.holes[pick(r.holes.size())] = 1;
    }
    for (int k = pick(5); k > 0; --k) r.specials.push_back({Match3Shape(1 + pick(3)), Match3Special(1 + pick(4)), pick(2) == 0});
    r.colorBombSwap = pick(3) != 0;
    r.tileScore = pick(50);
    r.shuffleAttempts = pick(20);
    r.autoShuffle = pick(5) != 0;
    l.goals.moveLimit = 10 + pick(30);
    l.goals.targetScore = pick(2) ? pick(20000) : 0;
    for (int k = 1; k <= r.colors; ++k)
        if (pick(3) == 0) l.goals.collect.push_back({uint8_t(k), pick(40)});
    add(valid(l));
    Random g(number, 7);
    auto s = match3Begin(l, g);
    add(bool(s));
    add(g);
    if (s) {
        add(*s);
        for (int m = 0; m < 30; ++m) {
            auto mv = match3Moves(r, s->tiles);
            for (auto [a, b] : mv) {
                add(a);
                add(b);
            }
            auto q = s->tiles;
            for (int k = 0; k < 8; ++k) q[pick(q.size())].color = uint8_t(1 + pick(3));
            for (size_t i = 0; i < q.size(); ++i)
                if (!r.holes.empty() && r.holes[i]) q[i] = {kMatch3Blocked, Match3Special::None};
            for (auto& gr : match3Groups(r, q)) {
                add(gr.color);
                addAll(gr.cells);
                add(int(gr.shape));
                add(gr.horizontal);
                add(gr.crossing);
            }
            auto hi = match3Hint(l, *s, skill.match3);
            add(hi ? hi->first * 1000 + hi->second : -1);
            auto w = puzzleBotMatch3(l, *s, skill, g);
            add(g);
            if (!w) break;
            add(w->from);
            add(w->to);
            Match3Swap odd{uint32_t(pick(3)), int32_t(pick(90)) - 5, int32_t(pick(90)) - 5};
            auto o = match3Apply(l, *s, odd, g);
            add(bool(o));
            auto rep = match3Apply(l, *s, *w, g);
            add(bool(rep));
            if (rep) {
                add(rep->chains);
                add(rep->cleared);
                add(rep->score);
                add(rep->shuffled);
                add(int(rep->status));
                for (auto [a, b] : rep->created) {
                    add(a);
                    add(int(b));
                }
            }
            add(*s);
            add(g);
            add(match3GoalsMet(l.goals, *s));
            add(match3Compatible(r, *s));
        }
        auto t = s->tiles;
        add(match3Shuffle(r, t, g));
        for (auto& x : t) {
            add(x.color);
            add(int(x.special));
        }
        add(g);
    }
}
void flood() {
    PuzzleFloodLevel l;
    l.width = 1 + pick(7);
    l.height = 1 + pick(7);
    l.colors = uint8_t(2 + pick(5));
    for (int i = 0; i < l.width * l.height; ++i) l.cells.push_back(uint8_t(1 + pick(l.colors)));
    l.origin = pick(l.cells.size());
    l.moveLimit = 1 + pick(20);
    auto s = puzzleFloodBegin(l);
    Random g(number, 3);
    addAll(puzzleFloodRegion(l, l.cells));
    auto sol = puzzleFloodSolve(l, s, {skill.budget, 0});
    add(int(sol.status));
    addAll(sol.colors);
    add(sol.nodes);
    for (int m = 0; m < 20; ++m) {
        auto p = puzzleBotFlood(l, s, skill, g);
        add(g);
        if (!p) break;
        add(p->color);
        auto a = puzzleFloodApply(l, s, *p);
        add(a ? int(*a) : -1);
        addAll(s.cells);
        add(s.moves);
        add(int(s.status));
        add(puzzleFloodCompatible(l, s));
    }
}
void pipes() {
    PuzzlePipeLevel l;
    l.width = 1 + pick(5);
    l.height = 1 + pick(5);
    l.noLeaks = pick(2);
    int n = l.width * l.height;
    // build a consistent net, then turn
    l.masks.assign(n, 0);
    l.flags.assign(n, 1);
    for (int i = 0; i < n; ++i) {
        if (i % l.width + 1 < l.width && pick(3)) {
            l.masks[i] |= 2;
            l.masks[i + 1] |= 1;
        }
        if (i + l.width < n && pick(3)) {
            l.masks[i] |= 8;
            l.masks[i + l.width] |= 4;
        }
    }
    for (auto& m : l.masks) m = puzzlePipeTurn(m, pick(4));
    l.flags[pick(n)] |= 2;
    l.flags[pick(n)] |= 4;
    if (pick(3) == 0) l.flags[pick(n)] &= 6;
    Random g(number, 3);
    auto s = puzzlePipeBegin(l);
    add(s.solved);
    addAll(puzzlePipeReach(l, s.rotation));
    auto sol = puzzlePipeSolve(l, {skill.budget * 4, 0});
    add(int(sol.status));
    addAll(sol.rotation);
    add(sol.nodes);
    for (int m = 0; m < 20; ++m) {
        auto p = puzzleBotPipes(l, s, skill, g);
        add(g);
        if (!p) break;
        add(p->cell);
        add(p->turns);
        add(puzzlePipeApply(l, s, *p));
        addAll(s.rotation);
        add(s.moves);
        add(s.solved);
        add(puzzlePipeCompatible(l, s));
    }
}
void tiles() {
    int w = 2 + pick(3), e = 2 + pick(3);
    Random g(number, 3);
    auto t = puzzleTilesShuffle(w, e, g);
    addAll(t);
    add(g);
    auto s = *puzzleTilesBegin(w, e, t);
    if (w * e > 9) {
        for (int i = 0; i < w * e; ++i) s.tiles[i] = uint16_t((i + 1) % (w * e));
        for (int k = 0; k < 60; ++k) {
            int b = int(std::find(s.tiles.begin(), s.tiles.end(), 0) - s.tiles.begin());
            int d = pick(4);
            int x = b % w + (d == 0 ? -1 : d == 1), y = b / w + (d == 2 ? -1 : d == 3);
            if (x >= 0 && y >= 0 && x < w && y < e) std::swap(s.tiles[b], s.tiles[y * w + x]);
        }
    }
    auto sol = puzzleTilesSolve(s, {skill.budget * 20, 0});
    add(int(sol.status));
    addAll(sol.cells);
    add(sol.nodes);
    auto un = t;
    std::swap(un[0], un[1]);
    add(puzzleTilesSolvable(w, e, un));
    for (int m = 0; m < 20; ++m) {
        auto p = puzzleBotTiles(s, skill, g);
        add(g);
        if (!p) break;
        add(p->cell);
        add(puzzleTilesApply(s, *p));
        addAll(s.tiles);
        add(s.moves);
        add(s.solved);
    }
}
void blocks() {
    PuzzleBlocksLevel l;
    l.width = 2 + pick(4);
    l.height = 2 + pick(4);
    l.walls.assign(l.width * l.height, 0);
    if (pick(2)) l.walls[pick(l.walls.size())] = 1;
    auto o = l.walls;
    for (int k = 0; k < 12; ++k) {
        int bw = 1 + pick(2), bh = 1 + pick(2), x = pick(l.width), y = pick(l.height);
        bool ok = x + bw <= l.width && y + bh <= l.height;
        for (int j = 0; ok && j < bh; ++j)
            for (int i = 0; i < bw; ++i)
                if (o[(y + j) * l.width + x + i]) ok = false;
        if (!ok || l.blocks.size() > 5) continue;
        for (int j = 0; j < bh; ++j)
            for (int i = 0; i < bw; ++i) o[(y + j) * l.width + x + i] = 1;
        l.blocks.push_back({bw, bh, pick(4) != 0});
        l.start.push_back(y * l.width + x);
    }
    l.goal = pick(l.walls.size());
    if (!l.blocks.empty()) l.target = pick(l.blocks.size());
    add(valid(l));
    Random g(number, 3);
    auto s = puzzleBlocksBegin(l);
    auto sol = puzzleBlocksSolve(l, s.positions, {skill.budget, 0});
    add(int(sol.status));
    for (auto [a, b] : sol.moves) {
        add(a);
        add(b);
    }
    add(sol.nodes);
    for (int m = 0; m < 10; ++m) {
        auto p = puzzleBotBlocks(l, s, skill, g);
        add(g);
        if (!p) break;
        add(p->block);
        add(p->direction);
        add(puzzleBlocksApply(l, s, *p));
        addAll(s.positions);
        add(s.moves);
        add(s.solved);
    }
}
void pack() {
    PuzzlePackLevel l;
    l.width = 2 + pick(5);
    l.height = 2 + pick(4);
    l.target.assign(l.width * l.height, 1);
    std::vector<int> own(l.target.size(), 0);
    int id = 0;
    for (size_t c = 0; c < own.size(); ++c)
        if (!own[c]) {
            ++id;
            std::vector<int> cs{int(c)};
            own[c] = id;
            for (int k = pick(5); k > 0; --k) {
                int f = cs[pick(cs.size())];
                int d = pick(4);
                int x = f % l.width + (d == 0 ? -1 : d == 1), y = f / l.width + (d == 2 ? -1 : d == 3);
                if (x < 0 || y < 0 || x >= l.width || y >= l.height || own[y * l.width + x]) continue;
                own[y * l.width + x] = id;
                cs.push_back(y * l.width + x);
            }
            PuzzlePieceDef p;
            int mx = 99, my = 99;
            for (int q : cs) {
                mx = std::min(mx, q % l.width);
                my = std::min(my, q / l.width);
            }
            for (int q : cs) p.cells.push_back({q % l.width - mx, q / l.width - my});
            p.rotate = pick(4);
            p.flip = pick(2);
            l.pieces.push_back(p);
        }
    if (pick(4) == 0) {
        l.useAll = false;
        l.pieces.push_back({{{0, 0}}, true, false});
    }
    add(valid(l));
    for (auto& p : l.pieces)
        for (auto& f : puzzlePieceOrientations(p)) {
            add(f.size());
            for (auto& q : f) {
                add(q[0]);
                add(q[1]);
            }
        }
    for (uint32_t lim : {1u, 2u, 50u}) {
        auto sol = puzzlePackSolve(l, {}, lim, {skill.budget, 0});
        add(int(sol.status));
        add(sol.count);
        add(sol.nodes);
        for (auto& p : sol.placements) {
            add(p.piece);
            add(p.orientation);
            add(p.x);
            add(p.y);
        }
    }
    Random g(number, 3);
    PuzzlePackState s;
    for (int m = 0; m < 20; ++m) {
        auto p = puzzleBotPack(l, s, skill, g);
        add(g);
        if (!p) break;
        add(int(p->action));
        add(p->placement.piece);
        add(p->placement.orientation);
        add(p->placement.x);
        add(p->placement.y);
        add(puzzlePackApply(l, s, *p));
        add(s.placed.size());
        add(s.moves);
        add(s.solved);
    }
}
void laws() {
    std::optional<PuzzleCsp> p;
    int kind = pick(3);
    if (kind == 0) {
        int bw = 2 + pick(2), bh = 2 + pick(2), n = bw * bh;
        std::vector<int8_t> gv(n * n, 0);
        std::vector<int> pm(n);
        for (int i = 0; i < n; ++i) pm[i] = i + 1;
        for (int i = n; i > 1; --i) std::swap(pm[i - 1], pm[pick(i)]);
        int keep = 45 + pick(30);
        for (int y = 0; y < n; ++y)
            for (int x = 0; x < n; ++x)
                if (int(pick(100)) < keep) gv[y * n + x] = int8_t(pm[((y % bh) * bw + y / bh + x) % n]);
        if (pick(8) == 0) gv[pick(gv.size())] = int8_t(1 + pick(n));
        p = puzzleSudokuCsp(bw, bh, gv);
    } else if (kind == 1) {
        int w = 2 + pick(9), e = 2 + pick(9);
        std::vector<uint8_t> pic(w * e);
        for (auto& x : pic) x = pick(5) < 3;
        auto runs = [&](int a, int n, int st) {
            std::vector<int32_t> o;
            int k = 0;
            for (int i = 0; i < n; ++i) {
                if (pic[a + i * st]) ++k;
                else if (k) {
                    o.push_back(k);
                    k = 0;
                }
            }
            if (k) o.push_back(k);
            return o;
        };
        std::vector<std::vector<int32_t>> R, C;
        for (int y = 0; y < e; ++y) R.push_back(runs(y * w, w, 1));
        for (int x = 0; x < w; ++x) C.push_back(runs(x, e, w));
        p = puzzleNonogramCsp(R, C);
    } else {
        PuzzleCsp q;
        q.width = 2 + pick(4);
        q.height = 2 + pick(3);
        int n = q.width * q.height;
        q.domains.assign(n, 0);
        for (auto& d : q.domains) d = (2u << (2 + pick(4))) - 1;
        for (int k = 2 + pick(5); k > 0; --k) {
            PuzzleConstraint cc;
            cc.kind = PuzzleConstraintKind(pick(4));
            for (int i = 0; i < n; ++i)
                if (pick(2)) cc.cells.push_back(i);
            cc.value = cc.kind == PuzzleConstraintKind::Sum ? pick(20) : pick(4);
            cc.count = pick(4);
            if (cc.kind == PuzzleConstraintKind::Runs) cc.runs = {1, int(1 + pick(2))};
            q.constraints.push_back(cc);
        }
        p = q;
    }
    add(bool(p));
    if (p) {
        add(valid(*p));
        add(p->domains.size());
        add(p->constraints.size());
        for (auto& x : p->constraints) {
            add(int(x.kind));
            addAll(x.cells);
            addAll(x.runs);
            add(x.value);
            add(x.count);
        }
        for (uint32_t lim : {1u, 2u}) {
            auto sol = puzzleCspSolve(*p, {}, lim, {skill.budget * 4, 0});
            add(int(sol.status));
            add(sol.count);
            add(sol.nodes);
            addAll(sol.values);
        }
        Random g(number, 3);
        auto s = puzzleCspBegin(*p);
        addAll(s.values);
        add(s.solved);
        if (valid(*p))
            for (int m = 0; m < 30; ++m) {
                auto a = puzzleBotCsp(*p, s, skill, g);
                add(g);
                if (!a) break;
                add(a->cell);
                add(a->value);
                add(puzzleCspApply(*p, s, *a));
                addAll(s.values);
                add(s.solved);
                addAll(puzzleCspViolations(*p, s.values));
            }
    }
}
void boxes() {
    PuzzleSokobanLevel l;
    auto& b = l.board;
    b.width = 5 + pick(4);
    b.height = 5 + pick(3);
    b.walls.assign(b.width * b.height, 0);
    for (int y = 0; y < b.height; ++y)
        for (int x = 0; x < b.width; ++x)
            if (!x || !y || x == b.width - 1 || y == b.height - 1 || pick(9) == 0) b.walls[y * b.width + x] = 1;
    std::vector<int32_t> fr;
    for (size_t i = 0; i < b.walls.size(); ++i)
        if (!b.walls[i]) fr.push_back(i);
    int k = 1 + pick(3);
    const auto place = [&] {
        int i = pick(fr.size());
        int c = fr[i];
        return c;
    };
    while (int(b.goals.size()) < k) {
        int c = place();
        if (std::find(b.goals.begin(), b.goals.end(), c) == b.goals.end()) b.goals.push_back(c);
    }
    while (int(l.start.boxes.size()) < k) {
        int c = place();
        if (std::find(l.start.boxes.begin(), l.start.boxes.end(), c) == l.start.boxes.end()) l.start.boxes.push_back(c);
    }
    std::sort(l.start.boxes.begin(), l.start.boxes.end());
    do l.start.player = place();
    while (std::binary_search(l.start.boxes.begin(), l.start.boxes.end(), l.start.player));
    l.undoCapacity = 3 + pick(10);
    add(valid(l));
    addAll(strategy::pushDeadCells(b));
    add(strategy::pushDeadlocked(b, l.start));
    auto a = puzzleSokobanSolve(l, l.start, {skill.budget * 4, 0});
    add(int(a.status));
    addAll(a.directions);
    add(a.nodes);
    auto w = strategy::solvePush(b, l.start, skill.budget * 4);
    add(int(w.status));
    addAll(w.moves);
    add(w.expanded);
    Random g(number, 3);
    auto s = puzzleSokobanBegin(l);
    for (int m = 0; m < 30; ++m) {
        auto p = puzzleBotSokoban(l, s, skill, g);
        add(g);
        if (!p) break;
        add(int(p->action));
        add(p->direction);
        if (pick(6) == 0) { p->action = PuzzleSokobanAction(pick(3)); }
        add(puzzleSokobanApply(l, s, *p));
        addAll(s.history.current.boxes);
        add(s.history.current.player);
        add(s.pushes);
        add(s.undos);
        add(s.moves);
        add(s.solved);
        add(s.history.past.size());
        add(s.history.future.size());
    }
}
void machine() {
    strategy::PuzzleProgram p;
    int n = 4 + pick(20);
    p.memoryWords = 1 + pick(16);
    for (int i = 0; i < n; ++i) {
        auto op = strategy::PuzzleOp(pick(14));
        if (op == strategy::PuzzleOp::Halt && pick(4)) op = strategy::PuzzleOp::Add;
        int im = op == strategy::PuzzleOp::Jump || op == strategy::PuzzleOp::JumpZero ? pick(n) : pick(8) ? pick(12) : int(pick(2000000000));
        p.code.push_back({op, uint8_t(pick(8)), uint8_t(pick(8)), im});
    }
    auto s = strategy::beginMachine(p);
    std::vector<int32_t> in;
    for (int i = 0; i < 6; ++i) in.push_back(pick(9) - 4);
    for (int i = 0; i < 12; ++i) {
        if (i % 3 == 0) add(strategy::machineInput(s, in));
        uint32_t bud = 1 + pick(400);
        add(int(strategy::runMachine(p, s, bud)));
        add(s.pc);
        add(s.steps);
        add(s.inputCursor);
        add(int(s.fault));
        add(s.halted);
        addAll(s.memory);
        addAll(s.output);
        for (auto x : s.registers) add(x);
    }
}

struct Part {
    const char* name;
    void (*run)();
    uint64_t expected;
};
const Part parts[] = {
    {"match3", match3, 0x0ull},   // match3
    {"flood", flood, 0x0ull},     // flood
    {"pipes", pipes, 0x0ull},     // pipes
    {"tiles", tiles, 0x0ull},     // tiles
    {"blocks", blocks, 0x0ull},   // blocks
    {"pack", pack, 0x0ull},       // pack
    {"rules", laws, 0x0ull},      // rules
    {"boxes", boxes, 0x0ull},     // boxes
    {"machine", machine, 0x0ull}, // machine
};

} // namespace

int main() {
    int failures = 0;
    for (const Part& part : parts) {
        sum = 14695981039346656037ull;
        for (number = 0; number < 40; ++number) {
            state = 88172645463325252ull + uint64_t(number) * 7919 * 104729;
            for (int i = 0; i < 5; ++i) pick(9);
            skill.budget = 200 + pick(3000);
            skill.mistakeMilli = pick(4) == 0 ? 1000 : pick(500);
            skill.match3 = pick(2) ? Match3HintMode::Best : Match3HintMode::First;
            part.run();
        }
        if (sum == part.expected) continue;
        std::printf("%s: 0x%llxull\n", part.name, static_cast<unsigned long long>(sum));
        ++failures;
    }
    if (!failures) std::puts("puzzles: ok");
    return failures;
}
