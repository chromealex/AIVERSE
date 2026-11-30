// SceneStreamingCells: distance/portal residency with hysteresis over SceneResourceBackend.
#include "engine/scene/SceneStreamingCells.h"
#include "tests/AlwaysCheck.h"
#include <chrono>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <thread>

namespace sc = aiverse::scene;

namespace {
struct Fixture {
    // Declared before the backend: its destructor retires still-published keys through the hooks.
    std::map<std::string, int> published, retired;
    std::map<std::string, size_t> live;   // bytes "allocated" by publish, freed by retire
    std::string failKey;
    sc::SceneResourceBackend backend{{.stagingBytes = 1 << 20, .residentBytes = 1 << 20, .maxConcurrent = 4, .maxEntries = 64}};
    Fixture() {
        sc::SceneResourceHooks hooks;
        hooks.prepare = [this](const std::string& key, std::string& error) -> sc::ScenePreparedResource {
            if(key == failKey) { error = "broken asset"; return {}; }
            return std::make_shared<std::string>(key);
        };
        hooks.publish = [this](const std::string& key, const sc::ScenePreparedResource&, std::string&) {
            ++published[key]; live[key] = 1000; return true;
        };
        hooks.retire = [this](const std::string& key) { ++retired[key]; live.erase(key); };
        AIVERSE_TEST_CHECK(backend.registerKind(sc::SceneResourceKind::Render, hooks));
        for(const char* key : {"hall/a", "hall/b", "hall/shared", "hall/broken"})
            AIVERSE_TEST_CHECK(backend.define(key, {sc::SceneResourceKind::Render, 1000, 1000, 1000}));
    }
    // Run the backend until no worker is busy (prepare is quick in this fixture).
    void pump() {
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
        while(std::chrono::steady_clock::now() < deadline) {
            backend.update(8, 8, 1 << 20);
            const auto s = backend.status();
            if(s.pending == 0 && s.preparing == 0 && s.prepared == 0) return;
            std::this_thread::yield();
        }
        AIVERSE_TEST_CHECK(false && "backend did not settle");
    }
};
sc::StreamingCellDesc cell(const char* id, float x0, float x1, std::vector<std::string> keys) {
    sc::StreamingCellDesc d;
    d.id = id;
    d.boundsMin = {x0, 0, -5};
    d.boundsMax = {x1, 4, 5};
    d.prefetchDistance = 10;
    d.unloadDistance = 15;
    d.minResidentSeconds = 1;
    d.retrySeconds = 2;
    d.resources = std::move(keys);
    return d;
}
std::vector<sc::StreamingObserver> at(float x, float vx = 0, float lookahead = 0) {
    sc::StreamingObserver o;
    o.position = {x, 1.6f, 0};
    o.velocity = {vx, 0, 0};
    o.lookaheadSeconds = lookahead;
    return {o};
}
// One host frame: decide, then let the backend prepare/publish, then observe.
void frame(Fixture& f, sc::SceneStreamingCells& cells, float x, double t, float vx = 0, float lookahead = 0) {
    auto observers = at(x, vx, lookahead);
    cells.update(f.backend, observers, t);
    f.pump();
    cells.update(f.backend, observers, t);
}
} // namespace

static void testValidation() {
    sc::SceneStreamingCells cells;
    std::string error;
    auto bad = cell("a", 10, 20, {"hall/a"});
    bad.unloadDistance = bad.prefetchDistance;   // no hysteresis band
    AIVERSE_TEST_CHECK(!cells.add(bad, &error) && !error.empty());
    bad = cell("a", 20, 10, {"hall/a"});
    AIVERSE_TEST_CHECK(!cells.add(bad));
    bad = cell("../a", 10, 20, {"hall/a"});
    AIVERSE_TEST_CHECK(!cells.add(bad));
    bad = cell("a", 10, 20, {});
    AIVERSE_TEST_CHECK(!cells.add(bad));
    bad = cell("a", 10, 20, {"hall/a"});
    bad.portal.enabled = true;   // zero normal
    AIVERSE_TEST_CHECK(!cells.add(bad));
    AIVERSE_TEST_CHECK(cells.add(cell("a", 10, 20, {"hall/a"})));
    AIVERSE_TEST_CHECK(!cells.add(cell("a", 30, 40, {"hall/b"})));   // duplicate id
    AIVERSE_TEST_CHECK(sc::SceneStreamingCells::boxDistance({15, 1, 0}, {10, 0, -5}, {20, 4, 5}) == 0);
    AIVERSE_TEST_CHECK(std::abs(sc::SceneStreamingCells::boxDistance({7, 1, 0}, {10, 0, -5}, {20, 4, 5}) - 3) < 1e-6f);
}

// Prefetch at prefetchDistance, stay through the band, unload beyond unloadDistance, memory freed.
static void testPrefetchHysteresisAndUnload() {
    Fixture f;
    sc::SceneStreamingCells cells;
    AIVERSE_TEST_CHECK(cells.add(cell("a", 20, 30, {"hall/a"})));   // box starts at x = 20
    frame(f, cells, 0, 0);           // 20 m away: not requested
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Unloaded);
    AIVERSE_TEST_CHECK(f.published.empty());
    frame(f, cells, 10.5f, 1);       // 9.5 m: prefetch
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    AIVERSE_TEST_CHECK(f.published["hall/a"] == 1 && f.live.count("hall/a"));
    AIVERSE_TEST_CHECK(cells.find("a")->loads == 1);
    frame(f, cells, 6, 3);           // 14 m: inside the band, stays
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    frame(f, cells, 4, 4);           // 16 m: released, retire frees the resource
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Unloaded);
    AIVERSE_TEST_CHECK(f.retired["hall/a"] == 1 && f.live.empty());
    AIVERSE_TEST_CHECK(f.backend.status().residentReserved == 0);
    AIVERSE_TEST_CHECK(f.backend.phase("hall/a") == sc::SceneResourcePhase::Unknown);
    auto events = cells.takeEvents();
    AIVERSE_TEST_CHECK(events.size() == 3);
    AIVERSE_TEST_CHECK(events[0].kind == sc::StreamingEventKind::Requested);
    AIVERSE_TEST_CHECK(events[1].kind == sc::StreamingEventKind::Resident && events[1].loadSeconds >= 0);
    AIVERSE_TEST_CHECK(events[2].kind == sc::StreamingEventKind::Released);
    AIVERSE_TEST_CHECK(cells.takeEvents().empty());
}

// An observer oscillating around one threshold never thrashes; the dwell time bounds churn.
static void testNoThrash() {
    Fixture f;
    sc::SceneStreamingCells cells;
    AIVERSE_TEST_CHECK(cells.add(cell("a", 20, 30, {"hall/a"})));
    double t = 0;
    for(int i = 0; i < 200; ++i, t += 1.0 / 60) frame(f, cells, i % 2 ? 9.9f : 10.1f, t);   // 10.1 / 9.9 m
    AIVERSE_TEST_CHECK(f.published["hall/a"] == 1 && f.retired["hall/a"] == 0);
    for(int i = 0; i < 200; ++i, t += 1.0 / 60) frame(f, cells, i % 2 ? 4.9f : 5.1f, t);    // around unloadDistance
    AIVERSE_TEST_CHECK(f.published["hall/a"] == 1 && f.retired["hall/a"] == 1);
    // Min resident time: a fly-by in and out within the dwell keeps the content.
    frame(f, cells, 12, t);               // request again
    frame(f, cells, -20, t + 0.5);        // far, but only 0.5 s after the request
    AIVERSE_TEST_CHECK(cells.find("a")->wanted);
    frame(f, cells, -20, t + 1.1);
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted && f.retired["hall/a"] == 2);
}

// Velocity lookahead requests a cell before the observer itself is within range.
static void testLookahead() {
    Fixture f;
    sc::SceneStreamingCells cells;
    AIVERSE_TEST_CHECK(cells.add(cell("a", 20, 30, {"hall/a"})));
    frame(f, cells, 0, 0, 6.5f, 0);       // 20 m, no lookahead
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted);
    frame(f, cells, 0, 0.1, 6.5f, 2);     // predicted at 13 m -> 7 m away
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
}

// Portal: behind the opening's plane (outside the box) the cell is invisible -> released,
// with plane hysteresis; inside the box always resident.
static void testPortal() {
    Fixture f;
    sc::SceneStreamingCells cells;
    auto d = cell("a", 20, 30, {"hall/a"});
    d.boundsMin.y = 5; d.boundsMax.y = 9;   // a hall above the observer's floor
    d.portal.enabled = true;
    d.portal.point = {20, 5, 0};
    d.portal.normal = {-1, 0, 0};          // door faces -x
    d.minResidentSeconds = 0;
    AIVERSE_TEST_CHECK(cells.add(d));
    frame(f, cells, 15, 0);                // in front, ~5.7 m: resident
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    frame(f, cells, 21, 1);                // 1 m behind the plane, below the hall: within exitMargin
    AIVERSE_TEST_CHECK(cells.find("a")->wanted);
    frame(f, cells, 25, 2);                // 5 m behind, under the hall (3.4 m away): invisible
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted && cells.find("a")->behindPortal);
    AIVERSE_TEST_CHECK(f.retired["hall/a"] == 1);
    frame(f, cells, 20.8f, 3);             // 0.8 m behind: still hidden (enterMargin 0.5)
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted);
    frame(f, cells, 20.3f, 4);             // 0.3 m behind: visible again
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    // Inside the box: distance 0 regardless of the plane.
    sc::StreamingObserver inside; inside.position = {25, 6, 0};
    std::vector<sc::StreamingObserver> v{inside};
    cells.update(f.backend, v, 5);
    AIVERSE_TEST_CHECK(cells.find("a")->distance == 0 && cells.find("a")->wanted);
}

// Shared keys are reference-counted across cells; a failed load is reported and retried later.
static void testSharedAndFailure() {
    Fixture f;
    f.failKey = "hall/broken";
    sc::SceneStreamingCells cells;
    AIVERSE_TEST_CHECK(cells.add(cell("a", 20, 30, {"hall/a", "hall/shared"})));
    AIVERSE_TEST_CHECK(cells.add(cell("b", 40, 50, {"hall/b", "hall/shared"})));
    AIVERSE_TEST_CHECK(cells.add(cell("c", -30, -20, {"hall/broken"})));
    frame(f, cells, 35, 0);                // both a and b within 10 m
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    AIVERSE_TEST_CHECK(cells.find("b")->state == sc::StreamingCellState::Resident);
    AIVERSE_TEST_CHECK(f.published["hall/shared"] == 1);
    frame(f, cells, 58, 2);                // a released (28 m), b kept: shared stays
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted && cells.find("b")->wanted);
    AIVERSE_TEST_CHECK(f.retired["hall/a"] == 1 && f.retired["hall/shared"] == 0 && f.live.count("hall/shared"));
    frame(f, cells, -15, 4);               // a and b far; c requested and fails
    AIVERSE_TEST_CHECK(f.retired["hall/shared"] == 1 && f.live.empty());
    AIVERSE_TEST_CHECK(cells.find("c")->state == sc::StreamingCellState::Failed);
    AIVERSE_TEST_CHECK(cells.find("c")->failures == 1 && !cells.find("c")->wanted);
    frame(f, cells, -15, 5);               // within retrySeconds: no new attempt
    AIVERSE_TEST_CHECK(cells.find("c")->failures == 1);
    frame(f, cells, -15, 6.5);             // retried, fails again
    AIVERSE_TEST_CHECK(cells.find("c")->failures == 2);
    bool sawFailure = false;
    for(const auto& e : cells.takeEvents()) sawFailure |= e.kind == sc::StreamingEventKind::Failed && !e.error.empty();
    AIVERSE_TEST_CHECK(sawFailure);
    cells.releaseAll(f.backend, 7);
    AIVERSE_TEST_CHECK(f.backend.status().residentReserved == 0 && f.live.empty());
}

// Unpinning while a worker still prepares cancels cleanly; nothing is published or leaked.
static void testCancelWhileLoading() {
    Fixture f;
    sc::SceneStreamingCells cells;
    auto d = cell("a", 20, 30, {"hall/a"});
    d.minResidentSeconds = 0;
    AIVERSE_TEST_CHECK(cells.add(d));
    auto near = at(15), far = at(-10);
    cells.update(f.backend, near, 0);
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Loading);
    cells.update(f.backend, far, 0.1);     // released before the backend ran
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted);
    f.pump();
    AIVERSE_TEST_CHECK(f.published["hall/a"] == 0 && f.live.empty());
    AIVERSE_TEST_CHECK(f.backend.phase("hall/a") == sc::SceneResourcePhase::Unknown);
    AIVERSE_TEST_CHECK(cells.settled(f.backend));
}

// releaseBehind = false: the plane blocks requests, but a resident cell behind it is released
// only by box distance (stacked halls sharing one door plane do not churn).
static void testPortalHold() {
    Fixture f;
    sc::SceneStreamingCells cells;
    auto d = cell("a", 20, 30, {"hall/a"});
    d.boundsMin.y = 5; d.boundsMax.y = 9;
    d.portal.enabled = true;
    d.portal.point = {20, 5, 0};
    d.portal.normal = {-1, 0, 0};
    d.portal.releaseBehind = false;
    d.minResidentSeconds = 0;
    AIVERSE_TEST_CHECK(cells.add(d));
    frame(f, cells, 15, 0);                // in front: resident
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    frame(f, cells, 25, 1);                // under the hall, behind the plane: kept
    AIVERSE_TEST_CHECK(cells.find("a")->wanted && cells.find("a")->behindPortal && f.retired["hall/a"] == 0);
    frame(f, cells, 46, 2);                // 16+ m from the box (unload 15): released
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted && f.retired["hall/a"] == 1);
    frame(f, cells, 25, 3);                // behind the plane again: not requested
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted);
    frame(f, cells, 18, 4);                // in front: requested
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident && f.published["hall/a"] == 2);
}

// The dwell time starts when the cell is resident: a load slower than minResidentSeconds
// is not released the moment it completes.
static void testDwellFromResident() {
    Fixture f;
    sc::SceneStreamingCells cells;
    AIVERSE_TEST_CHECK(cells.add(cell("a", 20, 30, {"hall/a"})));   // minResidentSeconds 1
    auto near = at(12);
    cells.update(f.backend, near, 0);      // requested at t=0, not yet prepared
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Loading);
    f.pump();
    cells.update(f.backend, near, 40);     // resident only at t=40 (a 40 s publish)
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident);
    frame(f, cells, -20, 40.5);            // far, 0.5 s after residency: kept
    AIVERSE_TEST_CHECK(cells.find("a")->wanted);
    frame(f, cells, -20, 41.1);
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted);
}

// releaseDelaySeconds: an observer that dips beyond unloadDistance (a turn, a lookahead spike, a
// walk along the threshold) and comes back inside the delay never releases the cell; only an
// unbroken stretch beyond the threshold does. Each such dip is counted as releasesAvoided.
static void testReleaseDelay() {
    Fixture f;
    sc::SceneStreamingCells cells;
    auto d = cell("a", 20, 30, {"hall/a"});
    d.minResidentSeconds = 0;
    d.releaseDelaySeconds = 2;
    AIVERSE_TEST_CHECK(cells.add(d));
    frame(f, cells, 12, 0);                       // 8 m: requested and resident
    AIVERSE_TEST_CHECK(cells.find("a")->state == sc::StreamingCellState::Resident && f.published["hall/a"] == 1);
    double t = 0;
    for(int i = 0; i < 200; ++i) {                // 200 frames: alternate 1.5 s beyond / 0.1 s inside
        t += 0.1;
        const bool beyond = (i % 16) < 15;
        frame(f, cells, beyond ? 4.f : 12.f, t);  // 4: 16 m > unload 15; 12: 8 m
        AIVERSE_TEST_CHECK(cells.find("a")->wanted);
    }
    AIVERSE_TEST_CHECK(f.published["hall/a"] == 1 && f.retired["hall/a"] == 0 && cells.find("a")->releases == 0);
    AIVERSE_TEST_CHECK(cells.find("a")->releasesAvoided >= 10);
    frame(f, cells, 12, t += 0.05);               // back inside: the current stretch ends
    frame(f, cells, 4, t + 0.1);                  // now beyond without a break
    frame(f, cells, 4, t + 2.0);
    AIVERSE_TEST_CHECK(cells.find("a")->wanted);
    frame(f, cells, 4, t + 2.2);
    AIVERSE_TEST_CHECK(!cells.find("a")->wanted && f.retired["hall/a"] == 1);
    std::string error;
    auto bad = cell("b", 20, 30, {"hall/b"});
    bad.releaseDelaySeconds = -1;
    AIVERSE_TEST_CHECK(!cells.add(bad, &error));
}

int main() {
    try {
        testValidation();
        testPrefetchHysteresisAndUnload();
        testNoThrash();
        testLookahead();
        testPortal();
        testPortalHold();
        testDwellFromResident();
        testReleaseDelay();
        testSharedAndFailure();
        testCancelWhileLoading();
    } catch(const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    std::cout << "PASS scene streaming cells: prefetch, hysteresis, dwell, lookahead, portal, portal hold, dwell from resident, release delay, shared keys, failure, cancel\n";
}
