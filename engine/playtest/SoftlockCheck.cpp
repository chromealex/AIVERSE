// The prover behind SoftlockCheck.h (docs/softlock-check.md).
// GPU-TWIN: exempt — an on-demand authoring check: explicit-state search over a hash table with string-sized keys, run by
// an editor operation or a test, never in a frame or a tick (row playtest.softlock in ComputeTwinCatalog.h).
#include "SoftlockCheck.h"
#include <algorithm>
#include <map>
#include <string_view>
#include <unordered_map>

namespace aiverse::playtest {

const char* softlockStatusName(SoftlockStatus s) {
    switch (s) {
        case SoftlockStatus::Safe: return "safe";
        case SoftlockStatus::Stuck: return "stuck";
        case SoftlockStatus::NoGoal: return "no-goal";
        case SoftlockStatus::BudgetExceeded: return "budget-exceeded";
        case SoftlockStatus::Invalid: return "invalid";
    }
    return "?";
}

namespace {
using Kind = SoftlockMove::Kind;
using When = SoftlockAction::When;

bool holds(int64_t a, SoftlockCmp c, int64_t b) {
    switch (c) {
        case SoftlockCmp::Ge: return a >= b;
        case SoftlockCmp::Gt: return a > b;
        case SoftlockCmp::Le: return a <= b;
        case SoftlockCmp::Lt: return a < b;
        case SoftlockCmp::Eq: return a == b;
        case SoftlockCmp::Ne: return a != b;
    }
    return false;
}

struct State {
    int node = 0;
    uint8_t end = 0;                 // 0 playing, 1 goal, 2 lost
    std::vector<uint8_t> gates, used;
    std::vector<int64_t> vars;
};
struct Edge { int to; std::vector<int> gates; };          // gates that must be open
struct Node { std::vector<int> cells, gates, enter; std::vector<Edge> edges; };

class Prover {
public:
    Prover(const SoftlockMap& m, const SoftlockOptions& o, SoftlockResult& r) : m_(m), o_(o), r_(r) {}

    void run() {
        r_.error = invalid();
        if (!r_.error.empty()) return;
        buildNodes();
        analyse();
        r_.regions = int(nodes_.size());
        actionUsed_.assign(m_.actions.size(), 0);
        for (size_t i = 0; i < m_.actions.size(); ++i) if (!m_.actions[i].possible) r_.impossible.push_back(int(i));
        r_.returnOnly = std::none_of(m_.actions.begin(), m_.actions.end(), [](auto& a) { return a.goal; });
        r_.status = SoftlockStatus::Safe;
        for (size_t s = 0; s < m_.starts.size(); ++s) {
            const auto st = explore(int(s));
            // the most serious verdict wins: a proven dead end stands even when another start ran out of budget
            auto rank = [](SoftlockStatus v) { return v == SoftlockStatus::Stuck ? 3 : v == SoftlockStatus::NoGoal ? 2 : v == SoftlockStatus::BudgetExceeded ? 1 : 0; };
            if (rank(st) > rank(r_.status)) r_.status = st;
        }
        std::stable_sort(r_.findings.begin(), r_.findings.end(), [](auto& a, auto& b) { return a.way.size() < b.way.size(); });
        if (r_.findings.size() > o_.maxFindings) r_.findings.resize(o_.maxFindings);
        for (size_t i = 0; i < m_.actions.size(); ++i) if (!actionUsed_[i] && m_.actions[i].possible) r_.neverUsed.push_back(int(i));
    }

private:
    // ------------------------------------------------------------------ model
    std::string invalid() const {
        const auto cell = [&](int c) { return c >= 0 && c < m_.cells; };
        const auto cells = [&](const std::vector<int>& v) { return std::all_of(v.begin(), v.end(), cell); };
        const auto var = [&](int v) { return v >= 0 && size_t(v) < m_.vars.size(); };
        const auto needs = [&](const std::vector<SoftlockNeed>& v) { return std::all_of(v.begin(), v.end(), [&](auto& n) { return var(n.var); }); };
        const auto gates = [&](const std::vector<int>& v) { return std::all_of(v.begin(), v.end(), [&](int g) { return g >= 0 && size_t(g) < m_.gates.size(); }); };
        if (m_.cells <= 0 || m_.walkable.size() != size_t(m_.cells) || !m_.steps) return "the map has no cells";
        if (o_.budget == 0) return "budget must be positive";
        if (m_.starts.empty()) return "no start";
        for (int s : m_.starts) if (!cell(s) || !m_.walkable[size_t(s)]) return "a start is not on a walkable cell";
        for (auto& g : m_.gates) if (!cells(g.cells)) return "gate '" + g.name + "': cell outside the map";
        for (auto& a : m_.actions) {
            if (!cells(a.cells)) return "action '" + a.name + "': cell outside the map";
            if (!needs(a.needs) || (a.when == When::Rise && !var(a.rise.var))) return "action '" + a.name + "': unknown variable";
            for (auto& e : a.effects) if (!var(e.var)) return "action '" + a.name + "': unknown variable";
            if (!gates(a.opens) || !gates(a.closes)) return "action '" + a.name + "': unknown gate";
            if (a.when == When::Enter && a.cells.empty()) return "action '" + a.name + "': needs cells to step into";
        }
        for (auto& l : m_.links) {
            if (!cells(l.from) || !cell(l.to) || l.from.empty()) return "link '" + l.name + "': cell outside the map";
            if (!m_.walkable[size_t(l.to)]) return "link '" + l.name + "': does not end on a walkable cell";
            if (!needs(l.needs)) return "link '" + l.name + "': unknown variable";
        }
        return {};
    }

    // Walkable cells covered by the same gates and entry actions, connected by steps, become one node.
    void buildNodes() {
        const size_t n = size_t(m_.cells);
        std::vector<int> cls(n, 0);
        std::vector<std::pair<std::vector<int>, std::vector<int>>> classes(1);   // class -> gates, entry actions
        {
            std::map<int, std::pair<std::vector<int>, std::vector<int>>> marked;
            for (size_t g = 0; g < m_.gates.size(); ++g) for (int c : m_.gates[g].cells) {
                auto& v = marked[c].first;
                if (v.empty() || v.back() != int(g)) v.push_back(int(g));
            }
            for (size_t a = 0; a < m_.actions.size(); ++a) if (m_.actions[a].when == When::Enter && m_.actions[a].possible)
                for (int c : m_.actions[a].cells) {
                    auto& v = marked[c].second;
                    if (v.empty() || v.back() != int(a)) v.push_back(int(a));
                }
            std::map<std::pair<std::vector<int>, std::vector<int>>, int> ids{{{}, 0}};
            for (auto& [c, key] : marked) {
                auto [it, fresh] = ids.emplace(key, int(classes.size()));
                if (fresh) classes.push_back(key);
                cls[size_t(c)] = it->second;
            }
        }
        nodeOf_.assign(n, -1);
        std::vector<int> stack;
        std::vector<SoftlockStep> steps;
        for (int c = 0; c < m_.cells; ++c) {
            if (!m_.walkable[size_t(c)] || nodeOf_[size_t(c)] >= 0) continue;
            const int id = int(nodes_.size()), k = cls[size_t(c)];
            Node node;
            node.gates = classes[size_t(k)].first;
            node.enter = classes[size_t(k)].second;
            nodeOf_[size_t(c)] = id;
            stack.push_back(c);
            while (!stack.empty()) {
                const int cur = stack.back(); stack.pop_back();
                node.cells.push_back(cur);
                steps.clear();
                m_.steps(cur, steps);
                for (auto& s : steps) {
                    if (cls[size_t(s.cell)] != k || nodeOf_[size_t(s.cell)] >= 0) continue;
                    if ((s.cornerA >= 0 && cls[size_t(s.cornerA)] != k) || (s.cornerB >= 0 && cls[size_t(s.cornerB)] != k)) continue;
                    nodeOf_[size_t(s.cell)] = id;
                    stack.push_back(s.cell);
                }
            }
            std::sort(node.cells.begin(), node.cells.end());
            nodes_.push_back(std::move(node));
        }
        // only cells next to a differently marked cell carry edges to other nodes
        for (size_t i = 0; i < nodes_.size(); ++i) {
            std::map<std::pair<int, std::vector<int>>, bool> seen;
            for (int c : nodes_[i].cells) {
                steps.clear();
                m_.steps(c, steps);
                for (auto& s : steps) {
                    const int to = nodeOf_[size_t(s.cell)];
                    if (to < 0 || to == int(i)) continue;
                    std::vector<int> gates;
                    for (int x : {c, s.cell, s.cornerA, s.cornerB}) if (x >= 0) {
                        auto& g = classes[size_t(cls[size_t(x)])].first;
                        gates.insert(gates.end(), g.begin(), g.end());
                    }
                    std::sort(gates.begin(), gates.end());
                    gates.erase(std::unique(gates.begin(), gates.end()), gates.end());
                    if (seen.emplace(std::make_pair(to, gates), true).second) nodes_[i].edges.push_back({to, gates});
                }
            }
        }
        choiceAt_.assign(nodes_.size(), {});
        linkAt_.assign(nodes_.size(), {});
        const auto place = [&](const std::vector<int>& cells, std::vector<std::vector<int>>& out, int index) {
            for (int c : cells) if (int k = nodeOf_[size_t(c)]; k >= 0 && (out[size_t(k)].empty() || out[size_t(k)].back() != index)) out[size_t(k)].push_back(index);
        };
        for (size_t a = 0; a < m_.actions.size(); ++a) {
            if (m_.actions[a].when != When::Choice || !m_.actions[a].possible) continue;
            if (m_.actions[a].cells.empty()) anywhere_.push_back(int(a)); else place(m_.actions[a].cells, choiceAt_, int(a));
        }
        for (size_t l = 0; l < m_.links.size(); ++l) place(m_.links[l].from, linkAt_, int(l));
    }

    // ------------------------------------------------------------------ which pickups may be taken first
    // `benign_[a]`: doing a only ever helps. `cap_[v]`: values above it are indistinguishable, so repeatable pickups
    // keep the search finite.
    void analyse() {
        const size_t V = m_.vars.size(), A = m_.actions.size();
        cap_.assign(V, 0);
        std::vector<int64_t> spend(V, 0);
        std::vector<uint8_t> spentAgain(V, 0);
        const auto each = [&](auto&& f) {
            for (auto& a : m_.actions) { for (auto& n : a.needs) f(n); if (a.when == When::Rise) f(a.rise); }
            for (auto& l : m_.links) for (auto& n : l.needs) f(n);
        };
        each([&](const SoftlockNeed& n) { cap_[size_t(n.var)] = std::max(cap_[size_t(n.var)], n.value + 1); });
        for (auto& a : m_.actions) for (auto& e : a.effects) if (e.add && e.value < 0) {
            spend[size_t(e.var)] -= e.value;
            if (!a.once) spentAgain[size_t(e.var)] = 1;
        }
        for (size_t v = 0; v < V; ++v) {
            cap_[v] = std::max(cap_[v] + spend[v], m_.vars[v].initial);
            if (spentAgain[v]) for (auto& a : m_.actions) for (auto& e : a.effects) if (size_t(e.var) == v && e.value > 0) cap_[v] += e.value;
        }

        std::vector<uint8_t> varOk(V, 1);
        for (size_t v = 0; v < V; ++v) {
            bool sets = false, adds = false; int64_t setTo = 0;
            for (auto& a : m_.actions) for (auto& e : a.effects) if (size_t(e.var) == v) {
                if (e.add) {
                    adds = true;
                    if (e.value < 0 && std::none_of(a.needs.begin(), a.needs.end(), [&](auto& n) {   // may stop at the floor
                            return size_t(n.var) == v && n.cmp == SoftlockCmp::Ge && n.value >= -e.value; })) varOk[v] = 0;
                } else { if (sets && setTo != e.value) varOk[v] = 0; sets = true; setTo = e.value; }
            }
            if ((sets && adds) || (sets && setTo < m_.vars[v].initial) || spentAgain[v]) varOk[v] = 0;
        }
        each([&](const SoftlockNeed& n) { if (n.cmp != SoftlockCmp::Ge && n.cmp != SoftlockCmp::Gt) varOk[size_t(n.var)] = 0; });
        std::vector<uint8_t> closable(m_.gates.size(), 0), fixedOpen(m_.gates.size(), 0);
        for (auto& a : m_.actions) if (a.possible) for (int g : a.closes) closable[size_t(g)] = 1;
        for (size_t g = 0; g < m_.gates.size(); ++g) fixedOpen[g] = m_.gates[g].open && !closable[g];
        // Crossing a threshold happens once: what it does depends on the order whenever it has further conditions or the
        // variable can fall again.
        for (auto& a : m_.actions) if (a.when == When::Rise && a.possible && (!a.needs.empty() || spend[size_t(a.rise.var)] > 0)) {
            varOk[size_t(a.rise.var)] = 0;
            for (auto& n : a.needs) varOk[size_t(n.var)] = 0;
        }
        benign_.assign(A, 1);
        for (size_t i = 0; i < A; ++i) {
            auto& a = m_.actions[i];
            if (std::any_of(a.opens.begin(), a.opens.end(), [&](int g) { return closable[size_t(g)]; })) benign_[i] = 0;   // the order matters
            if (!a.closes.empty() || a.goal || a.lose || !a.possible) benign_[i] = 0;
            for (auto& e : a.effects) if (e.add && e.value < 0) benign_[i] = 0;
        }
        for (bool changed = true; changed;) {
            changed = false;
            // Reaching an exit by itself ends the game before the player can do something harmful behind it, so it only
            // counts as harmless while nothing harmful exists.
            bool harm = false;
            for (size_t i = 0; i < A; ++i) harm = harm || (!benign_[i] && m_.actions[i].possible && !m_.actions[i].goal);
            for (size_t i = 0; i < A; ++i) {
                auto& a = m_.actions[i];
                if (benign_[i] && std::any_of(a.effects.begin(), a.effects.end(), [&](auto& e) { return !varOk[size_t(e.var)]; })) { benign_[i] = 0; changed = true; }
                // more of a variable must not set off something harmful by itself
                if (!benign_[i] && a.possible && a.when != When::Choice && (!a.goal || harm)) {
                    const auto spoil = [&](const SoftlockNeed& n) { if (varOk[size_t(n.var)]) { varOk[size_t(n.var)] = 0; changed = true; } };
                    for (auto& n : a.needs) spoil(n);
                    if (a.when == When::Rise) spoil(a.rise);
                }
            }
        }

        // lasting_[a]: once possible, a stays possible, so putting it off cannot lose it
        lasting_ = benign_;
        for (size_t i = 0; i < A; ++i) for (auto& n : m_.actions[i].needs) if (!varOk[size_t(n.var)] || spend[size_t(n.var)] > 0) lasting_[i] = 0;

        // keep_[node]: whoever is here can come back whatever they do elsewhere in between
        const size_t N = nodes_.size();
        std::vector<int> comp(N, -1), whole(N, -1);
        const auto flood = [&](std::vector<int>& id, auto&& pass) {
            int count = 0;
            std::vector<int> stack;
            for (size_t i = 0; i < N; ++i) if (id[i] < 0) {
                id[i] = count; stack.push_back(int(i));
                while (!stack.empty()) {
                    const int u = stack.back(); stack.pop_back();
                    for (auto& e : nodes_[size_t(u)].edges) if (id[size_t(e.to)] < 0 && pass(e)) { id[size_t(e.to)] = count; stack.push_back(e.to); }
                }
                ++count;
            }
            return count;
        };
        const int fixed = flood(comp, [&](const Edge& e) { return std::all_of(e.gates.begin(), e.gates.end(), [&](int g) { return fixedOpen[size_t(g)]; }); });
        const int all = flood(whole, [](const Edge&) { return true; });
        std::vector<uint8_t> bad(size_t(all), 0);
        for (size_t i = 0; i < N; ++i) {
            for (int g : nodes_[i].gates) if (closable[size_t(g)]) bad[size_t(whole[i])] = 1;
            for (int a : nodes_[i].enter) if (m_.actions[size_t(a)].lose) bad[size_t(whole[i])] = 1;   // deadly ground may arm itself later
        }
        // links: the landing place must lead back to the component over always-open ground and unconditional links
        std::vector<std::vector<int>> free(static_cast<size_t>(fixed)), out(static_cast<size_t>(all));
        for (size_t l = 0; l < m_.links.size(); ++l) {
            const int to = nodeOf_[size_t(m_.links[l].to)];
            const auto& cover = nodes_[size_t(to)].gates;
            const bool always = m_.links[l].needs.empty() && std::all_of(cover.begin(), cover.end(), [&](int g) { return fixedOpen[size_t(g)]; });
            for (int c : m_.links[l].from) if (int u = nodeOf_[size_t(c)]; u >= 0) {
                if (always) free[size_t(comp[size_t(u)])].push_back(comp[size_t(to)]);
                out[size_t(whole[size_t(u)])].push_back(to);
            }
        }
        keep_.assign(N, 0);
        std::map<int, uint8_t> keepOf;   // per always-open component
        const auto reach = [&](int from, int to) {
            std::vector<uint8_t> seen(static_cast<size_t>(fixed), 0);
            std::vector<int> stack{from};
            seen[size_t(from)] = 1;
            while (!stack.empty()) {
                const int u = stack.back(); stack.pop_back();
                if (u == to) return true;
                for (int v : free[size_t(u)]) if (!seen[size_t(v)]) { seen[size_t(v)] = 1; stack.push_back(v); }
            }
            return false;
        };
        for (size_t i = 0; i < N; ++i) {
            auto [it, fresh] = keepOf.emplace(comp[i], uint8_t(1));
            if (fresh) {
                std::vector<uint8_t> seen(static_cast<size_t>(all), 0);
                std::vector<int> stack{whole[i]};
                seen[size_t(whole[i])] = 1;
                while (!stack.empty() && it->second) {
                    const int u = stack.back(); stack.pop_back();
                    if (bad[size_t(u)]) { it->second = 0; break; }
                    for (int to : out[size_t(u)]) {
                        if (!reach(comp[size_t(to)], comp[i])) { it->second = 0; break; }
                        if (int v = whole[size_t(to)]; !seen[size_t(v)]) { seen[size_t(v)] = 1; stack.push_back(v); }
                    }
                }
            }
            keep_[i] = it->second;
        }
    }

    // ------------------------------------------------------------------ rules of one state
    bool needsHold(const std::vector<SoftlockNeed>& needs, const State& s) const {
        return std::all_of(needs.begin(), needs.end(), [&](auto& n) { return holds(s.vars[size_t(n.var)], n.cmp, n.value); });
    }
    bool available(int a, const State& s) const {
        auto& act = m_.actions[size_t(a)];
        return act.possible && !(act.once && s.used[size_t(a)]) && needsHold(act.needs, s);
    }
    static bool same(const State& a, const State& b) { return a.end == b.end && a.gates == b.gates && a.used == b.used && a.vars == b.vars; }

    // The effects of one action, then everything they set off by themselves.
    void apply(int a, State& s, int depth = 0) const {
        auto& act = m_.actions[size_t(a)];
        const std::vector<int64_t> before = s.vars;
        if (act.once) s.used[size_t(a)] = 1;
        for (auto& e : act.effects) {
            auto& v = s.vars[size_t(e.var)];
            v = e.add ? v + e.value : e.value;
            if (m_.vars[size_t(e.var)].floorZero) v = std::max<int64_t>(v, 0);
            v = std::clamp(v, -cap_[size_t(e.var)] - 1, cap_[size_t(e.var)]);
        }
        for (int g : act.opens) s.gates[size_t(g)] = 1;
        for (int g : act.closes) s.gates[size_t(g)] = 0;
        if (act.goal && !s.end) s.end = 1;
        if (act.lose && !s.end) s.end = 2;
        if (depth > 32) return;      // triggers that keep setting each other off
        for (size_t i = 0; i < m_.actions.size() && !s.end; ++i) {
            auto& r = m_.actions[i];
            if (r.when != When::Rise || holds(before[size_t(r.rise.var)], r.rise.cmp, r.rise.value) ||
                !holds(s.vars[size_t(r.rise.var)], r.rise.cmp, r.rise.value) || !available(int(i), s)) continue;
            actionUsed_[i] = 1;
            apply(int(i), s, depth + 1);
        }
    }
    bool gatesOpen(const std::vector<int>& gates, const State& s) const {
        return std::all_of(gates.begin(), gates.end(), [&](int g) { return s.gates[size_t(g)]; });
    }
    // Stepping into a node sets off its entry actions; false when nothing happens (plain ground).
    bool enter(int node, State& s) const {
        auto& n = nodes_[size_t(node)];
        if (n.enter.empty()) return false;
        const State before = s;
        for (int a : n.enter) if (!s.end && available(a, s)) apply(a, s);
        return !same(before, s);
    }

    // True when the player could leave this node and come back with nothing changed.
    bool settled(const State& s) const {
        const auto& home = nodes_[size_t(s.node)];
        State t = s;
        return gatesOpen(home.gates, s) && !(!home.enter.empty() && enter(s.node, t));
    }
    // Nodes the player can stroll to and back without anything happening; noisy neighbours go to `doors`. From a node that
    // is not settled every neighbour is a door: leaving is a decision. `loose` ignores that (what is still walkable).
    void stroll(const State& s, std::vector<int>& area, std::vector<int>* doors, bool loose = false) {
        ++mark_;
        if (seen_.size() != nodes_.size()) seen_.assign(nodes_.size(), 0);
        area.assign(1, s.node);
        seen_[size_t(s.node)] = mark_;
        const bool stay = !loose && !settled(s);
        const bool shut = !gatesOpen(nodes_[size_t(s.node)].gates, s);   // a gate closed on the player: they may step out of it
        for (size_t i = 0; i < area.size(); ++i) {
            const int u = area[i];
            for (auto& e : nodes_[size_t(u)].edges) {
                if (seen_[size_t(e.to)] == mark_) continue;
                if (shut && u == s.node ? !gatesOpen(nodes_[size_t(e.to)].gates, s) : !gatesOpen(e.gates, s)) continue;
                seen_[size_t(e.to)] = mark_;
                if (stay) { if (doors) doors->push_back(e.to); continue; }
                if (!nodes_[size_t(e.to)].enter.empty()) {
                    State t = s;
                    if (enter(e.to, t)) { if (doors) doors->push_back(e.to); continue; }
                }
                area.push_back(e.to);
            }
        }
    }
    static void canonical(State& s, const std::vector<int>& area) { s.node = *std::min_element(area.begin(), area.end()); }
    static std::string key(const State& s) {
        std::string k;
        k.reserve(8 + s.gates.size() + s.used.size() + s.vars.size() * 4);
        const auto num = [&](int64_t v) { do { k.push_back(char(v & 0x7f)); v >>= 7; } while (v != 0 && v != -1); k.push_back(char(v == 0 ? 0x80 : 0x81)); };
        num(s.node); k.push_back(char(s.end));
        k.append(reinterpret_cast<const char*>(s.gates.data()), s.gates.size());
        k.append(reinterpret_cast<const char*>(s.used.data()), s.used.size());
        for (int64_t v : s.vars) num(v);
        return k;
    }

    // ------------------------------------------------------------------ search
    struct Visit { State s; int parent; SoftlockMove move; };

    SoftlockStatus explore(int startIndex) {
        const int startCell = m_.starts[size_t(startIndex)];
        State first;
        first.node = nodeOf_[size_t(startCell)];
        for (auto& g : m_.gates) first.gates.push_back(g.open);
        first.used.assign(m_.actions.size(), 0);
        for (auto& v : m_.vars) first.vars.push_back(v.initial);
        for (size_t a = 0; a < m_.actions.size(); ++a)
            if (m_.actions[a].when == When::Start && available(int(a), first)) { actionUsed_[a] = 1; apply(int(a), first); }
        for (int a : nodes_[size_t(first.node)].enter) if (available(a, first)) actionUsed_[size_t(a)] = 1;
        enter(first.node, first);

        std::vector<Visit> visits;
        struct From { int state; SoftlockMove move; };
        std::vector<std::vector<From>> back;
        std::unordered_map<std::string, int> ids;
        std::vector<int> area, doors;
        bool full = false;
        const auto add = [&](State s, int parent, SoftlockMove move) {
            if (!s.end) { std::vector<int> a; stroll(s, a, nullptr); canonical(s, a); }
            auto k = key(s);
            auto it = ids.find(k);
            int id;
            if (it == ids.end()) {
                if (visits.size() >= o_.budget) { full = true; return; }
                id = int(visits.size());
                ids.emplace(std::move(k), id);
                visits.push_back({std::move(s), parent, move});
                back.emplace_back();
            } else id = it->second;
            if (parent >= 0 && id != parent) back[size_t(id)].push_back({parent, move});
        };
        add(first, -1, {Kind::Start, -1, startCell, -1});
        std::vector<uint8_t> atStart;
        const int startNode = nodeOf_[size_t(startCell)];
        for (size_t cur = 0; cur < visits.size() && !full; ++cur) {
            atStart.push_back(0);
            if (visits[cur].s.end) continue;
            const State s = visits[cur].s;
            doors.clear();
            stroll(s, area, &doors);
            std::sort(area.begin(), area.end());
            std::sort(doors.begin(), doors.end());
            atStart[cur] = std::binary_search(area.begin(), area.end(), startNode);
            struct Try { State t; SoftlockMove move; bool eager; };
            std::vector<Try> tries;
            const auto choose = [&](int a, int node) {
                if (!available(a, s)) return;
                actionUsed_[size_t(a)] = 1;
                State t = s;
                t.node = node;       // where exactly matters when it closes a gate
                apply(a, t);
                if (same(s, t)) return;
                const bool grows = !t.end && lasting_[size_t(a)] && keep_[size_t(node)] && std::equal(s.vars.begin(), s.vars.end(), t.vars.begin(), [](auto x, auto y) { return x <= y; });
                tries.push_back({std::move(t), {Kind::Action, a, cellOf(m_.actions[size_t(a)].cells, node), -1}, grows});
            };
            for (int node : area) for (int a : choiceAt_[size_t(node)]) choose(a, node);
            for (int a : anywhere_) for (int node : area) choose(a, node);
            for (int node : doors) {
                State t = s;
                t.node = node;
                if (!enter(node, t)) { tries.push_back({std::move(t), {Kind::Step, -1, nodes_[size_t(node)].cells.front(), -1}, false}); continue; }
                bool good = keep_[size_t(node)];
                int cause = -1;
                for (int a : nodes_[size_t(node)].enter) if (available(a, s)) { actionUsed_[size_t(a)] = 1; good = good && lasting_[size_t(a)]; if (cause < 0) cause = a; }
                good = good && !t.end && std::equal(s.vars.begin(), s.vars.end(), t.vars.begin(), [](auto x, auto y) { return x <= y; });
                tries.push_back({std::move(t), {Kind::Enter, cause, nodes_[size_t(node)].cells.front(), -1}, good});
            }
            if (o_.reduce && settled(s)) {
                auto it = std::find_if(tries.begin(), tries.end(), [](auto& t) { return t.eager; });
                if (it != tries.end()) { add(std::move(it->t), int(cur), it->move); continue; }
            }
            for (auto& t : tries) add(std::move(t.t), int(cur), t.move);
            for (int node : area) for (int l : linkAt_[size_t(node)]) {
                auto& link = m_.links[size_t(l)];
                const int to = nodeOf_[size_t(link.to)];
                if (!needsHold(link.needs, s) || !gatesOpen(nodes_[size_t(to)].gates, s)) continue;
                State t = s;
                t.node = to;
                for (int a : nodes_[size_t(to)].enter) if (available(a, s)) actionUsed_[size_t(a)] = 1;
                enter(to, t);
                add(std::move(t), int(cur), {Kind::Link, l, cellOf(link.from, node), link.to});
            }
        }
        r_.states += visits.size();
        const auto wayTo = [&](int id) {
            std::vector<SoftlockMove> way;
            for (int at = id; at >= 0; at = visits[size_t(at)].parent) way.push_back(visits[size_t(at)].move);
            std::reverse(way.begin(), way.end());
            return way;
        };
        const auto good = [&](size_t i) { return r_.returnOnly ? i < atStart.size() && atStart[i] : visits[i].s.end == 1; };
        for (size_t i = 0; i < visits.size() && r_.solution.empty() && !r_.returnOnly; ++i) if (good(i)) r_.solution = wayTo(int(i));
        if (full) return SoftlockStatus::BudgetExceeded;

        std::vector<uint8_t> safe(visits.size(), 0);
        std::vector<int> stack;
        bool anyGoal = false;
        for (size_t i = 0; i < visits.size(); ++i) {
            if (good(i)) anyGoal = true;
            if (good(i) || visits[i].s.end == 2) { safe[i] = 1; stack.push_back(int(i)); }
        }
        if (anyGoal) while (!stack.empty()) {
            const int u = stack.back(); stack.pop_back();
            for (auto& p : back[size_t(u)]) if (!safe[size_t(p.state)]) { safe[size_t(p.state)] = 1; stack.push_back(p.state); }
        }
        if (!anyGoal || !safe[0]) {   // nobody can finish: show everything still walkable once all the free progress is made
            int far = 0; size_t most = 0;
            for (size_t i = 0; i < visits.size(); ++i) if (!visits[i].s.end) {
                stroll(visits[i].s, area, nullptr, true);
                size_t cells = 0;
                for (int n : area) cells += nodes_[size_t(n)].cells.size();
                if (cells > most) { most = cells; far = int(i); }
            }
            r_.findings.push_back(describe(startIndex, visits[size_t(far)].s, wayTo(far)));
            return SoftlockStatus::NoGoal;
        }
        // one finding per mistake: the first step from a state that can still finish into one that cannot
        std::map<std::pair<int, int>, SoftlockFinding> mistakes;
        for (size_t i = 0; i < visits.size(); ++i) {
            if (safe[i]) continue;
            for (auto& p : back[i]) {
                if (!safe[size_t(p.state)]) continue;
                auto way = wayTo(p.state);
                way.push_back(p.move);
                auto at = mistakes.find({int(p.move.kind), p.move.index});
                if (at != mistakes.end() && at->second.way.size() <= way.size()) continue;
                mistakes[{int(p.move.kind), p.move.index}] = describe(startIndex, visits[i].s, std::move(way));
            }
        }
        for (auto& [k, f] : mistakes) r_.findings.push_back(std::move(f));
        return !mistakes.empty() ? SoftlockStatus::Stuck : SoftlockStatus::Safe;
    }

    int cellOf(const std::vector<int>& cells, int node) const {
        for (int c : cells) if (nodeOf_[size_t(c)] == node) return c;
        return nodes_[size_t(node)].cells.front();
    }

    SoftlockFinding describe(int start, const State& s, std::vector<SoftlockMove> way) {
        SoftlockFinding f;
        f.start = start;
        f.way = std::move(way);
        f.vars = s.vars;
        std::vector<int> area;
        stroll(s, area, nullptr, true);
        for (int n : area) {
            auto& node = nodes_[size_t(n)];
            f.area.insert(f.area.end(), node.cells.begin(), node.cells.end());
            for (auto& e : node.edges) for (int g : e.gates) if (!s.gates[size_t(g)]) f.closedGates.push_back(g);
            for (int a : choiceAt_[size_t(n)]) if (!m_.actions[size_t(a)].once || !s.used[size_t(a)]) if (!available(a, s)) f.missed.push_back(a);
            for (int a : node.enter) if (!m_.actions[size_t(a)].once || !s.used[size_t(a)]) if (!available(a, s)) f.missed.push_back(a);
        }
        for (auto* v : {&f.area, &f.closedGates, &f.missed}) { std::sort(v->begin(), v->end()); v->erase(std::unique(v->begin(), v->end()), v->end()); }
        return f;
    }

    const SoftlockMap& m_;
    const SoftlockOptions& o_;
    SoftlockResult& r_;
    std::vector<int> nodeOf_;
    std::vector<Node> nodes_;
    std::vector<std::vector<int>> choiceAt_, linkAt_;
    std::vector<int> anywhere_;
    std::vector<int64_t> cap_;
    std::vector<uint8_t> benign_, lasting_, keep_;
    mutable std::vector<uint8_t> actionUsed_;
    std::vector<uint32_t> seen_;
    uint32_t mark_ = 0;
};
} // namespace

SoftlockResult checkSoftlock(const SoftlockMap& map, const SoftlockOptions& options) {
    SoftlockResult r;
    Prover(map, options, r).run();
    return r;
}

} // namespace aiverse::playtest
