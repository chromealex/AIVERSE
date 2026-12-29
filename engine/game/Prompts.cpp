// Prompts: script-driven choice menus (see Prompts.h, docs/prompts.md), with the `prompt` Lua table.
#include "Prompts.h"
#include <algorithm>
#include "Systems.h"

namespace nemi::game {

PromptStore* promptStore(Simulation& sim) { return sim.world().resource<PromptStore>(); }

void setupPrompts(Simulation& sim, const Json& rulesJson) {
    if (!rulesJson.getBool("prompts", false)) { sim.world().eraseResource<PromptStore>(); return; }
    sim.world().setResource<PromptStore>();
    assignSides<SidePrompt>(sim.world(), SidePrompt{});
}

const Prompt* promptOf(Simulation& sim, uint8_t player) {
    auto* st = promptStore(sim);
    World& w = sim.world();
    return st && player < sideCount<SidePrompt>(w) && sideOf<SidePrompt>(w, player).prompt.open() ? &sideOf<SidePrompt>(w, player).prompt : nullptr;
}

std::vector<PromptPick> promptPicks(Simulation& sim) {
    std::vector<PromptPick> out;
    if (auto* st = promptStore(sim))
        for (auto& k : st->picks) if (k.tick == sim.tick()) out.push_back(k);
    return out;
}

bool showPrompt(Simulation& sim, uint8_t player, Prompt p) {
    auto* st = promptStore(sim);
    World& w = sim.world();
    if (!st || player == 0 || player >= sideCount<SidePrompt>(w) || p.id.empty() || p.id.find(':') != std::string::npos) return false;
    if (p.options.empty() || p.options.size() > 9 || p.lines.size() > 8) return false;
    sideOf<SidePrompt>(w, player).prompt = std::move(p);
    return true;
}

void closePrompt(Simulation& sim, uint8_t player) {
    auto* st = promptStore(sim);
    if (st && player < sideCount<SidePrompt>(sim.world())) sideOf<SidePrompt>(sim.world(), player).prompt = {};
}

SystemAccess promptCommandAccess() {
    return SystemAccess::named("commands").readResource<SideRoster, NeutralSideOf<SidePrompt>>()
        .write<SidePrompt>().writeResource<PromptStore>().hasOrderedEffects();
}

void hashPrompts(Simulation& sim, Hasher& h) {
    auto* st = promptStore(sim);
    if (!st) return;
    for (size_t s = 0; s < sideCount<SidePrompt>(sim.world()); ++s) {
        const Prompt& p = sideOf<SidePrompt>(static_cast<const World&>(sim.world()), s).prompt;
        h.str(p.id); h.str(p.title);
        h.u32(uint32_t(p.lines.size())); for (auto& s : p.lines) h.str(s);
        h.u32(uint32_t(p.options.size())); for (auto& s : p.options) h.str(s);
    }
    for (auto& k : st->picks) { h.u32(k.tick); h.u32(k.player); h.str(k.id); h.i32(k.option); }
}

void ioPrompts(Simulation& sim, Archive& a) {
    auto* st = promptStore(sim);
    if (!st) return;
    World& w = sim.world();
    uint32_t n = uint32_t(sideCount<SidePrompt>(w));
    a(n);
    if (!a.writing() && n != sideCount<SidePrompt>(w)) { a.fail(); return; }
    for (size_t s = 0; s < n; ++s) { Prompt& p = sideOf<SidePrompt>(w, s).prompt; a(p.id, p.title, p.lines, p.options); }
    uint32_t np = uint32_t(st->picks.size());
    a(np);
    if (!a.writing()) { if (np > 100000) { a.fail(); return; } st->picks.assign(np, {}); }
    for (auto& k : st->picks) a(k.tick, k.player, k.id, k.option);
}

} // namespace nemi::game
