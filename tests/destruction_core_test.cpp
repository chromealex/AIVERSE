// SHATTER D1: damage inbox, hierarchical chunks, pending bonds, FRACTURE cascade, events, dirty region,
// save/load, rollback and checksums.
#include "engine/destruction/Destruction.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <memory>
#include <string>

using namespace aiverse;
namespace ds = aiverse::destruction;
namespace fr = aiverse::fracture;

static world::Bounds box(int x0, int y0, int x1, int y1) {
    return {{Real::fromInt(x0), Real::fromInt(y0), Real{}}, {Real::fromInt(x1), Real::fromInt(y1), Real::fromInt(1)}};
}

// A wall: anchor A (anchored) - B. B splits into B1, B2 when it breaks: A-B1, B1-B2 are pending bonds.
struct WallHost final : GameModule {
    Entity wall = kNullEntity, a = kNullEntity, b = kNullEntity, b1 = kNullEntity, b2 = kNullEntity;
    std::string name() const override { return "destruction-wall-host"; }
    void setup(Simulation& sim, const Json&, const Json&) override {
        ds::install(sim);
        auto& w = sim.world();
        wall = ds::createDestructible(w, {7, 3, ds::DebrisMode::Gameplay});
        a = ds::addChunk(w, wall, {kNullEntity, 1000, 0, true, box(0, 0, 1, 4)});
        b = ds::addChunk(w, wall, {kNullEntity, 100, 10, false, box(1, 0, 3, 4)});
        b1 = ds::addChunk(w, wall, {b, 50, 0, false, box(1, 0, 2, 4)});
        b2 = ds::addChunk(w, wall, {b, 50, 0, false, box(2, 0, 3, 4)});
        ds::addBond(w, a, b, 100);
        ds::addBond(w, a, b1, 100);
        ds::addBond(w, b1, b2, 100);
    }
    void applyCommand(Simulation&, const Command&) override {}
    void hashState(Simulation&, Hasher&) override {}
    int result(Simulation&) override { return 0; }
    bool serializeState(Simulation&, Archive& ar) override { return ar.ok(); }
};
static std::unique_ptr<Simulation> make(bool cow = false) {
    auto sim = std::make_unique<Simulation>(SimConfig{42, 20, 0, true}, std::make_unique<WallHost>());
    sim->setup(Json::object(), Json::object());
    if (cow) sim->world().enableCowSnapshots();
    return sim;
}
static WallHost& host(Simulation& s) { return static_cast<WallHost&>(s.module()); }

int main() {
    auto sim = make();
    auto& h = host(*sim);
    auto& w = sim->world();
    AIVERSE_TEST_CHECK(h.a.valid() && h.b.valid() && h.b1.valid() && h.b2.valid());
    auto st = ds::stats(w);
    AIVERSE_TEST_CHECK(st.chunks == 4 && st.active == 2 && st.dormant == 2 && st.pendingBonds == 2);
    // Invalid authoring: parent of another destructible, bond across destructibles, zero health.
    const Entity other = ds::createDestructible(w);
    AIVERSE_TEST_CHECK(!ds::addChunk(w, other, {h.b, 10, 0, false, box(0, 0, 1, 1)}).valid());
    AIVERSE_TEST_CHECK(!ds::addChunk(w, other, {kNullEntity, 0, 0, false, box(0, 0, 1, 1)}).valid());
    const Entity lone = ds::addChunk(w, other, {kNullEntity, 10, 0, true, box(9, 0, 10, 1)});
    AIVERSE_TEST_CHECK(lone.valid() && !ds::addBond(w, lone, h.a, 10).valid());

    sim->step();
    AIVERSE_TEST_CHECK(ds::pending(w).empty() && !ds::dirtyRegion(w));

    // Armor 10: a 40 hit takes 30. Keys must grow; a dormant target is ignored.
    AIVERSE_TEST_CHECK(ds::applyDamage(w, {10, h.b, 40}));
    AIVERSE_TEST_CHECK(!ds::applyDamage(w, {10, h.b, 40}));
    AIVERSE_TEST_CHECK(!ds::applyDamage(w, {0, h.b, 40}));
    AIVERSE_TEST_CHECK(!ds::applyDamage(w, {11, h.b, 0}));
    AIVERSE_TEST_CHECK(ds::applyDamage(w, {12, h.b1, 999}));
    sim->step();
    AIVERSE_TEST_CHECK(w.tryGetConst<ds::Chunk>(h.b)->health == 70);
    AIVERSE_TEST_CHECK(w.tryGetConst<ds::Chunk>(h.b1)->health == 50);
    AIVERSE_TEST_CHECK(!ds::applyDamage(w, {12, h.b, 40}));  // not above the last processed key

    // Break B: children wake, pending bonds enable, nothing detaches (B1 holds on A, B2 on B1).
    AIVERSE_TEST_CHECK(ds::applyDamage(w, {20, h.b, 100}));
    sim->step();
    st = ds::stats(w);
    AIVERSE_TEST_CHECK(st.broken == 1 && st.dormant == 0 && st.pendingBonds == 0);
    AIVERSE_TEST_CHECK(!w.tryGetConst<fr::Member>(h.b1)->detached && !w.tryGetConst<fr::Member>(h.b2)->detached);
    auto ev = ds::pending(w);
    // B is broken and, being broken, detached by FRACTURE in the same tick.
    AIVERSE_TEST_CHECK(ev.size() == 2 && ev[0].kind == ds::EventKind::Broken && ev[0].chunk == h.b &&
                       ev[1].kind == ds::EventKind::Detached && ev[1].chunk == h.b);
    auto dirty = ds::dirtyRegion(w);
    AIVERSE_TEST_CHECK(dirty && dirty->min.x == Real::fromInt(1) && dirty->max.x == Real::fromInt(3));
    AIVERSE_TEST_CHECK(ds::acknowledge(w, ev[0]) && !ds::acknowledge(w, ev[0]));
    AIVERSE_TEST_CHECK(ds::acknowledge(w, ev[1]));
    sim->step();
    AIVERSE_TEST_CHECK(ds::pending(w).empty() && !ds::dirtyRegion(w));

    // Rollback: save, break B1 (B2 loses support), restore, the cascade is undone.
    SimSnapshot base;
    sim->saveState(base);
    const auto before = sim->checksum();
    AIVERSE_TEST_CHECK(ds::applyDamage(w, {30, h.b1, 50}));
    sim->step();
    AIVERSE_TEST_CHECK(w.tryGetConst<fr::Member>(h.b2)->detached);
    ev = ds::pending(w);
    AIVERSE_TEST_CHECK(ev.size() == 3 && ev[0].chunk == h.b1 && ev[2].chunk == h.b2 &&
                       ev[2].kind == ds::EventKind::Detached);
    dirty = ds::dirtyRegion(w);
    AIVERSE_TEST_CHECK(dirty && dirty->min.x == Real::fromInt(1) && dirty->max.x == Real::fromInt(3));

    // Save mid-state, reload elsewhere: same checksum, same pending events.
    const std::string saved = sim->serialize();
    auto restored = make();
    std::string why;
    AIVERSE_TEST_CHECK(restored->deserialize(saved, &why));
    AIVERSE_TEST_CHECK(restored->checksum() == sim->checksum());
    AIVERSE_TEST_CHECK(ds::pending(restored->world()).size() == 3);

    sim->loadState(base);
    AIVERSE_TEST_CHECK(sim->checksum() == before);
    AIVERSE_TEST_CHECK(!w.tryGetConst<fr::Member>(h.b2)->detached && ds::pending(w).empty());

    // Two sims fed the same requests in a different call order agree bit for bit.
    auto p = make(), q = make();
    auto& hp = host(*p);
    auto& hq = host(*q);
    AIVERSE_TEST_CHECK(ds::applyDamage(p->world(), {5, hp.b, 60}) && ds::applyDamage(p->world(), {6, hp.b, 60}));
    AIVERSE_TEST_CHECK(ds::applyDamage(q->world(), {6, hq.b, 60}) && ds::applyDamage(q->world(), {5, hq.b, 60}));
    p->step();
    q->step();
    AIVERSE_TEST_CHECK(p->checksum() == q->checksum());
    AIVERSE_TEST_CHECK(ds::stats(p->world()).broken == 1);

    // COW snapshots.
    auto c = make(true);
    SimSnapshot cs;
    c->saveState(cs);
    AIVERSE_TEST_CHECK(ds::applyDamage(c->world(), {1, host(*c).b, 1000}));
    c->step();
    AIVERSE_TEST_CHECK(ds::stats(c->world()).broken == 1);
    c->loadState(cs);
    AIVERSE_TEST_CHECK(ds::stats(c->world()).broken == 0 && ds::stats(c->world()).queuedDamage == 0);

    std::cout << "PASS SHATTER D1 core: damage inbox, hierarchy, pending bonds, cascade, events, dirty region, "
                 "save, rollback, COW\n";
    return 0;
}
