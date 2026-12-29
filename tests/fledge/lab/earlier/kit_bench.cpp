#include "engine/mechanics/AiTreatyPolicy.h"
#include "engine/mechanics/EncounterPacing.h"
#include "engine/mechanics/Polaris.h"
#include "engine/mechanics/VehicleDrive.h"
#include "engine/mechanics/Weapons.h"
#include "engine/toolkit/Reservations.h"
#include "nemilib/bots/SensesPerception.h"
#include "nemilib/systems/Interactions.h"
#include "nemilib/systems/Perception.h"
#include "nemilib/systems/Sequence.h"
#include <chrono>
#include <cstdio>
using namespace nemi; using namespace nemi::lib; using namespace nemi::lib::mechanics;
template <class F> static void time(const char* n, int k, F f) { double best = 1e30; for (int r = 0; r < 7; ++r) { auto a = std::chrono::steady_clock::now(); for (int i = 0; i < k; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / k); } printf("%s %.0f  ", n, best); }
int main() {
    volatile int64_t sink = 0; const Real t = Real::fromRatio(1, 60);
    RecoilState r; time("kick", 100000, [&](int i) { sink = sink + stepRecoil({}, r, i % 5 == 0); });
    Random rng(5); time("spread", 100000, [&](int) { sink = sink + sampleSpread(rng, Real::fromRatio(1, 100)).has_value(); });
    world::SpatialWorld w; w.add({9, {{-200_fx, -12_fx, -200_fx}, {200_fx, -9_fx, 200_fx}}});
    ProjectileState p; time("shot", 50000, [&](int i) { if (i % 50 == 0) { p = {}; p.velocity = {5_fx, 5_fx, 5_fx}; } sink = sink + stepProjectile({}, p, w, t).accepted; });
    VehicleState car; time("stick", 100000, [&](int i) { sink = sink + q16(vehicleInputFromStick(DriveStick::Steer, {Real::fromRatio(i % 7, 9), Real::fromRatio(1, 2), false}, car).steer); });
    using namespace systems;
    ReservationBook book; Quantities stock{{1, 1000}, {2, 1000}, {3, 1000}}; for (int i = 1; i <= 20; ++i) reserve(book, stock, i, 1, {{1, 5}, {2, 6}});
    time("can20", 20000, [&](int) { sink = sink + canReserve(book, stock, {{1, 5}, {3, 6}}); });
    time("keep+take20", 20000, [&](int) { reserve(book, stock, 99, 1, {{1, 1}}); release(book, 99, 1); });
    PerceptionMemory m; time("observe16", 20000, [&](int i) { sink = sink + observe(m, {16, 200}, {i % 16 + 1, 0, 0, 0, i % 5, uint64_t(i) + uint64_t(1e6)}); m.known.begin()->second.seenAt = 0; for (auto& [k, v] : m.known) v.seenAt = 0; });
    time("worst16", 20000, [&](int) { sink = sink + highestThreat(m, 5, {16, 200})->entity; });
    std::vector<ActionStage> plan{{1, 3, 0}, {2, 2, 0}}; SequenceState s; uint64_t tick = 0;
    time("sequence", 50000, [&](int) { if (s.phase == SequencePhase::Complete) s = {}; advanceSequence(plan, s, ++tick, [](int64_t) { return true; }, [](int64_t) { return StageResult::Complete; }, [](int64_t, bool) {}); });
    std::vector<Interaction> menu; for (int i = 1; i <= 8; ++i) menu.push_back({i, i % 3, {0, 0, 0}}); time("menu8", 20000, [&](int) { sink = sink + int64_t(interactions(std::span<const Interaction>(menu), 1, [](int64_t) { return gameplay::Decision{}; }).size()); });
    DiplomacyState d; std::map<int64_t, FactionFacts> facts; for (int i = 1; i <= 8; ++i) { d.factions.insert(i); facts[i] = {i, 100, 5, 5, true}; for (int j = 1; j < i; ++j) d.pairs[{j, i}].modifiers.push_back({1, 200, 0, 0}); }
    std::vector<AiTreatyOffer> offers{{1, 1, 2, Treaty::TradePact}, {2, 1, 2, Treaty::OpenBorders}, {3, 1, 2, Treaty::NonAggression}};
    time("treaties3", 5000, [&](int) { sink = sink + int64_t(quoteAiTreaties(d, {}, facts, 1, 2, 0, 0, std::span<const AiTreatyOffer>(offers), 10, [](const auto&) { return true; })->offers.size()); });
    static WavePacingState rests; rests.maxRestTicks = 100; time("rest", 20000, [&](int i) { sink = sink + beginWaveRest(rests, 3, uint32_t(i * 200), 50); rests.rests[3] = {}; });
    polaris::Magnet a{polaris::Pole::North, 1_fx, 5_fx, 9_fx}, b{polaris::Pole::South, 1_fx, 5_fx, 9_fx}; time("magnet", 100000, [&](int i) { sink = sink + q16(polaris::force(a, b, {Real::fromRatio(i % 9, 4), {}, {}}).x); });
    std::vector<mechanics::PerceivedTarget> list(12); for (int i = 0; i < 12; ++i) { list[size_t(i)].observer = 1; list[size_t(i)].target = 13 - i; list[size_t(i)].level = Awareness::Alert; list[size_t(i)].visibleNow = true; }
    time("bot12", 20000, [&](int) { sink = sink + int64_t(bots::perceivedFromSenses(std::span<const mechanics::PerceivedTarget>(list), 1, [](int64_t) -> std::optional<bots::TargetFacts> { return bots::TargetFacts{}; }).size()); });
    puts("");
}
