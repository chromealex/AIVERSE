// the part of the lab for what a client sees of nature and for plants that fall
struct Seen {
    bool falls = false, pictures = false; int mask = 0;
    fx::ParticleSystem particles; audio::AudioEngine voices; world::WorldScene scenery; render::Prisma heaven;
    world::PhysisNatureRuntime runtime; world::PhysisNatureRuntime::Targets targets;
    world::PhysisWeatherPresentation eye; world::PhysisSkyBinding sky;
    physics::Scene scene; terraweave::FallenPlantPhysics bodies{&scene, {}, 0}; terraweave::TerraWeaveForestScene forest;
    world::NatureFallBox3DReconciler bridge{scene};
    std::vector<terraweave::AnchoredPlant> kinds; Bytes frame; world::NatureGroundSample last;
};
static float fl(double lo, double hi) { return float(lo + (hi - lo) * double(next() % 100001) / 100000.0); }
static void pf(Bytes& b, float v) { put(b, std::bit_cast<std::uint32_t>(v)); }
static void pd(Bytes& b, double v) { put(b, std::bit_cast<std::uint64_t>(v)); }
static float place(bool x) { return one(60) ? NAN : x ? fl((X0 - 1) * S, (X0 + W + 1) * S) : fl((Z0 - 1) * S, (Z0 + D + 1) * S); }
static render::PhysicalSkySettings someSky() {
    render::PhysicalSkySettings s; s.enabled = !one(3); s.coverage = fl(-0.2, 1.2); s.extinction = fl(0, 0.05); s.haze = fl(0, 0.001); s.windX = fl(-20, 20); s.windZ = fl(-20, 20); s.cloudScale = fl(50, 9000); s.sunRadiance = one(9) ? INFINITY : fl(0, 40); s.moonPhase = fl(0, 1); return s;
}
static void lookOut(Bytes& o, const world::NatureGroundSample& s) { for (float v : {s.fire, s.charred, s.wetness, s.snow, s.windX, s.windZ}) pf(o, v); put(o, s.valid); }
static void plantIn(Bytes& b, const terraweave::AnchoredPlant& p) {
    const auto& a = p.anchor; const auto& s = p.support; const auto& e = p.environment;
    put(b, a.plantKey, a.speciesId, a.xCm, a.zCm, a.plantedHeightCm, std::int32_t(a.roots.habit), a.roots.radiusCm, a.roots.depthCm, a.roots.exposureThresholdCm, a.roots.fallSupportPermille, a.roots.segmentCount);
    put(b, s.plantKey, s.speciesId, std::int32_t(s.habit), s.exposedCm, s.supportPermille, s.hasVisibleRoots, s.uprooted, s.fallDirectionXPermille, s.fallDirectionZPermille);
    put(b, e.ageTicks, e.matureTicks, e.lifespanTicks, e.lightPermille, e.waterPermille, e.nutrientsPermille, p.fallen);
}
static terraweave::AnchoredPlant somePlant(std::uint32_t species, std::uint64_t key) {
    terraweave::AnchoredPlant p; auto& a = p.anchor; a.plantKey = key; a.speciesId = species; a.xCm = upto(90000) - 45000; a.zCm = upto(90000) - 45000; a.plantedHeightCm = upto(900) - 90;
    a.roots = terraweave::defaultRootProfile(one(9) ? terraweave::PlantHabit::Grass : one(2) ? terraweave::PlantHabit::Tree : terraweave::PlantHabit::Shrub);
    if (!one(3)) { p.support.plantKey = key; p.support.speciesId = species; p.support.habit = a.roots.habit; p.support.plantedHeightCm = a.plantedHeightCm; p.support.supportPermille = upto(1001); p.support.exposedCm = upto(int(a.roots.depthCm) + 1); if (one(2)) { p.support.fallDirectionXPermille = upto(2001) - 1000; p.support.fallDirectionZPermille = upto(2001) - 1000; } }
    p.environment.ageTicks = upto(900); p.environment.lightPermille = upto(1001);
    return p;
}
static terraweave::AnchoredPlant wrong(terraweave::AnchoredPlant p) {
    switch (upto(8)) { case 0: p.anchor.xCm = 1000000001; break; case 1: p.anchor.roots.radiusCm = 10001; break; case 2: p.anchor.roots.segmentCount = 0; break; case 3: p.environment.lightPermille = 1001; break; case 4: p.support.supportPermille = 1001; p.support.plantKey = p.anchor.plantKey; p.support.speciesId = p.anchor.speciesId; p.support.habit = p.anchor.roots.habit; break;
        case 5: p.support.plantKey = p.anchor.plantKey + 1; p.support.speciesId = p.anchor.speciesId; break; case 6: p.fallen = true; break; default: p.support.exposedCm = p.anchor.roots.depthCm + 1; p.support.plantKey = p.anchor.plantKey; p.support.speciesId = p.anchor.speciesId; p.support.habit = p.anchor.roots.habit; }
    return p;
}
static std::string seenMap() {
    if (one(12)) return one(3) ? "{}" : one(2) ? "{\"physis\":{\"enabled\":false}}" : "{\"physis\":{\"presentation\":false}}";
    Obj q; q.wrong = 160;
    for (const char* k : {"fx", "audio", "vegetationWind", "waterWind", "sky", "tornado"}) if (one(5)) q.put(k, flag());
    if (!one(4)) q.put("weather", "true");
    if (one(2)) q.put("radiusMeters", dec(10, 300)); if (one(2)) q.put("maxRegionCells", in(2, 40)); if (one(2)) q.put("fxWindScale", dec(0, 4)); if (one(2)) q.put("windFieldNodes", in(0, 20));
    return "{\"physis\":{\"presentation\":" + q.end() + "}}";
}
static void landOut(Bytes& o, World& w) { const auto& t = *w.resourceConst<terraweave::TerraWeaveAuthorityResource>(); put(o, t.stateRevision); for (auto& p : t.rooted) put(o, p.fallen); }
static void damage(Bytes& b) { if (one(3) || b.empty()) return; if (one(3)) { b.resize(std::size_t(next() % b.size())); return; } for (int i = 1 + upto(3); i > 0; --i) b[std::size_t(next() % b.size())] = char(one(2) ? next() : one(2) ? 0 : 255); }
static std::size_t seenKinds[40], seenSizes[16];
// before the ticks
static void seenBegin(Seen& s, World& w, Bytes& in) {
    put(in, s.falls, s.pictures, std::int32_t(s.mask), std::int32_t(lab::own & lab::files), std::int32_t(lab::lost));
    s.scenery.now = {upto(900) - 450, upto(900) - 450, std::uint32_t(upto(1001)), std::uint32_t(1 + upto(300)), std::uint32_t(upto(9000)), std::uint32_t(upto(1001))};
    s.heaven.authored = someSky();
    { const auto v = s.scenery.now; put(in, v.xCmPerSec, v.zCmPerSec, v.gustPermille, v.cycleTicks, v.maxLeanMilliDegrees, v.branchFlexPermille); }
    { auto* to = lab::to; lab::to = &in; lab::sky(s.heaven.authored); lab::to = to; }
    if (s.mask & 1) s.targets.particles = &s.particles; if (s.mask & 2) s.targets.audio = &s.voices; if (s.mask & 4) s.targets.scene = &s.scenery; if (s.mask & 8) s.targets.prisma = &s.heaven;
    s.targets.files = [](const std::string& p, std::string&) { for (int i = 0; i < 8; ++i) if (p == std::string("fx/") + lab::effects[i] + ".json") return bool(lab::files >> i & 1); return false; };
    if (!s.falls) return;
    terraweave::TerraWeaveAuthorityResource t; t.stateRevision = one(25) ? UINT64_MAX : std::uint64_t(upto(9)); t.earth.revision = std::uint64_t(upto(99));
    const int n = upto(25); for (int i = 0; i < n; ++i) t.rooted.push_back(somePlant(std::uint32_t(1 + upto(3)), one(40) ? 7 : std::uint64_t(i / 2 + 1) * 1000003 + std::uint64_t(i)));
    s.kinds = t.rooted; put(in, t.stateRevision, t.earth.revision, std::int32_t(n)); for (auto& p : t.rooted) plantIn(in, p);
    w.setResource<terraweave::TerraWeaveAuthorityResource>(std::move(t));
}
static void ledgerOut(Simulation& s, Bytes& out, int tick) {
    for (const char* id : {"world.physis_nature_fall", "world.physis_nature_fall_plant"}) { const auto b = chunkOf(s, id); marks.push_back({out.size(), std::string(id) + " @" + std::to_string(tick)}); put(out, std::uint32_t(b.size())); out.insert(out.end(), b.begin(), b.end()); }
    marks.push_back({out.size(), "ops after @" + std::to_string(tick)});
}
template<class F> static void told(Bytes& want, F f) { try { f(); } catch (const std::exception& e) { std::string t = std::string("!") + e.what(); put(want, t); } }
static const auto species = [](std::uint32_t id) { return id == 3 ? std::optional<terraweave::FallenPlantBodySpec>{} : std::optional<terraweave::FallenPlantBodySpec>{terraweave::FallenPlantBodySpec{}}; };

// one operation; false: nothing for this world
static bool seenOp(Seen& s, Simulation& sim, const std::vector<Entity>& es, int what, Bytes& list, Bytes& want) {
    World& w = sim.world(); const World& cw = w;
    const auto begin = [&] { ++seenKinds[what]; put(list, std::uint8_t(what)); marks.push_back({want.size(), "seen " + std::to_string(what)}); };
    if (what >= 18 && what <= 23 && !s.pictures) return false;
    if (what >= 24 && !s.falls) return false;
    lab::to = &want;
    if (what == 18) {
        begin(); world::NaturePresentationPolicy p; p.centerX = place(true); p.centerZ = place(false); p.radiusMeters = one(40) ? 0 : fl(1, 9 * S); p.maxRegionCells = one(40) ? 1 : 2 + upto(20);
        p.flameSpacingMeters = one(2) ? 0 : fl(0.3, 9); p.flameThreshold = fl(0, 0.4); p.smokeThreshold = fl(0, 0.2); p.maxFlames = 1 + upto(200); p.maxLatticeSamples = 1 + upto(20000); p.clusterCells = 1 + upto(4); p.maxClusters = 1 + upto(20);
        const bool ground = one(2); if (ground) p.groundHeight = [](float x, float z) { return x * 0.01f - z * 0.02f; };
        for (float v : {p.centerX, p.centerZ, p.radiusMeters}) pf(list, v); put(list, p.maxRegionCells); for (float v : {p.flameSpacingMeters, p.flameThreshold, p.smokeThreshold}) pf(list, v);
        put(list, p.maxFlames, p.maxLatticeSamples, p.clusterCells, p.maxClusters, ground);
        const std::int32_t nodes = upto(20); put(list, nodes);
        std::vector<std::array<float, 5>> spots(4); for (auto& q : spots) { q = {place(true), place(false), fl(0, 90), fl(0, 90), fl(-0.2, 1.2)}; for (float v : q) pf(list, v); }
        terraweave::ForestWindState base = s.scenery.now;
        told(want, [&] {
            const auto f = world::buildNaturePresentation(cw, p);
            put(want, f.valid, f.tick, f.seed); pf(want, f.cellSize); put(want, f.originX, f.originZ, f.width, f.height);
            for (float v : {f.meanWindX, f.meanWindZ, f.maxWindSpeed, f.burningArea, f.flameSpacing}) pf(want, v); put(want, f.hasDisasters, f.scourRevision);
            for (auto n : {f.cells.size(), f.flames.size(), f.clusters.size(), f.tornadoes.size(), f.debris.size(), f.embers.size(), f.scour.size()}) put(want, std::uint32_t(n));
            seenSizes[0] += f.flames.size(); seenSizes[1] += f.tornadoes.size(); seenSizes[2] += f.debris.size(); seenSizes[3] += f.embers.size(); seenSizes[4] += f.scour.size();
            for (auto& c : f.cells) { for (float v : {c.fire, c.charred, c.wetness, c.snow, c.windX, c.windZ, c.elevation}) pf(want, v); put(want, c.present); }
            for (auto& c : f.flames) { put(want, c.key); for (float v : {c.x, c.y, c.z, c.intensity, c.smoke, c.wetness}) pf(want, v); }
            for (auto& c : f.clusters) { put(want, c.key); for (float v : {c.x, c.y, c.z, c.intensity, c.burningArea}) pf(want, v); put(want, c.flames); }
            for (auto& c : f.tornadoes) { put(want, c.key); for (float v : {c.x, c.y, c.z, c.coreRadius, c.outerRadius, c.height, c.intensity, c.tangentialWind, c.updraft, c.moveX, c.moveZ, c.fireness, c.spray, c.soil}) pf(want, v); put(want, c.clockwise, c.waterspout, c.overWater); }
            for (auto& c : f.debris) { put(want, c.key); for (float v : {c.x, c.y, c.z, c.vx, c.vy, c.vz, c.size}) pf(want, v); put(want, c.airborne); }
            for (auto& c : f.embers) { put(want, c.key); for (float v : {c.x, c.y, c.z, c.vx, c.vy, c.vz}) pf(want, v); }
            for (auto& c : f.scour) { put(want, c.key); for (float v : {c.x, c.z, c.size, c.depth}) pf(want, v); }
            for (auto& q : spots) {
                const auto a = f.sample(q[0], q[1]); lookOut(want, a); lookOut(want, world::blendNatureSample(s.last, a, q[4])); s.last = a;
                pf(want, f.elevationAt(q[0], q[1])); put(want, f.signature(q[0], q[1], q[0] + q[2], q[1] + q[3]));
                const world::GrassPhysisMapping m{-1700, 2300, 5.5f, -3.25f}; const auto g = world::grassFireSample(f, m.metresX(std::int64_t(q[2] * 1000)), m.metresZ(std::int64_t(q[3] * 1000))); put(want, std::uint32_t(g.charPermille), std::uint32_t(g.firePermille));
                { const float wx = a.valid ? a.windX : f.meanWindX, wz = a.valid ? a.windZ : f.meanWindZ, speed = std::sqrt(wx * wx + wz * wz); pf(want, wx); pf(want, wz); pf(want, float(std::fmod(double(q[2]) * 7 * (1.4 + 0.12 * speed), 6.283185307179586))); pf(want, std::clamp(speed / 25.f, 0.f, 1.f)); }
            }
            told(want, [&] { const auto x = world::forestWindFromNature(f, base); put(want, x.xCmPerSec, x.zCmPerSec, x.gustPermille, x.cycleTicks); });
            told(want, [&] { const auto x = world::forestWindFieldFromNature(f, nodes); world::WorldScene::field(x.get()); });
        });
        return true;
    }
    if (what == 19) {
        begin(); const render::float3 at{place(true), fl(-5, 900), place(false)}; const double step = sim.config().tickRate > 0 ? 1.0 / sim.config().tickRate : 0.05; const double since = one(20) ? NAN : fl(0, 0.2), dt = one(20) ? NAN : one(5) ? 0 : fl(0, 0.4); const std::uint64_t token = one(30) ? 2 : 1;
        for (float v : {at.x, at.y, at.z}) pf(list, v); for (double v : {since, step, dt}) pd(list, v); put(list, token);
        const auto v = s.eye.update(cw, at, since, step, dt, token); seenSizes[5] += v.bolts.size(); for (auto& f : v.funnels) seenSizes[6] += f.id != 0; seenSizes[7] += v.hurricane.enabled; seenSizes[8] += v.front.enabled; lab::weather(v); return true;
    }
    if (what == 20) {
        begin(); const auto at = spot(); const std::uint64_t token = std::uint64_t(one(9) ? upto(3) : 1); const double step = one(15) ? upto(2) * 90.0 : 0.05; const auto sky = someSky(); world::PhysisSkyPolicy p; if (one(3)) p = {fl(0, 1), fl(0, 1), fl(0, 1), fl(0, 5), fl(0, 5)};
        put(list, at, token); pd(list, step); lab::to = &list; lab::sky(sky); lab::to = &want; for (float v : {p.dryCoverage, p.humidCoverage, p.stormCoverage, p.stormExtinctionMultiplier, p.stormHazeMultiplier}) pf(list, v);
        const auto f = s.sky.update(cw, at, token, step, sky, p); lab::sky(f.settings); pf(want, f.displacementMeters.x); pf(want, f.displacementMeters.y); put(want, f.tick, f.hasAtmosphere); return true;
    }
    if (what == 21) { begin(); std::string m = seenMap(); put(list, m); const bool on = s.runtime.start(Json::parse(m), s.targets); put(want, on); std::string e = s.runtime.error(); put(want, e); return true; }
    if (what == 22) {
        begin(); world::PhysisNatureRuntime::View v; v.focusX = place(true); v.focusY = fl(-5, 40); v.focusZ = place(false);
#if NEMI_NUMERIC_FLOAT
        if (std::isnan(v.focusX)) v.focusX = 0; if (std::isnan(v.focusZ)) v.focusZ = 0;   // std::lround of it says nothing
#endif
 v.dt = one(30) ? NAN : one(5) ? 0 : fl(0, 0.3); v.secondsPerTick = 0.05; v.sourceToken = one(40) ? 2 : 1; v.haveEye = one(2); if (v.haveEye) { v.eyeX = place(true); v.eyeY = fl(0, 90); v.eyeZ = place(false); }
        s.heaven.hdr = one(2);
        for (float x : {v.focusX, v.focusY, v.focusZ, v.dt}) pf(list, x); put(list, v.sourceToken, v.haveEye, s.heaven.hdr); for (float x : {v.eyeX, v.eyeY, v.eyeZ}) pf(list, x);
        told(want, [&] { const auto r = s.runtime.update(cw, v, s.targets); seenSizes[9] += r.active; seenSizes[10] += r.voices; seenSizes[11] += r.flames + r.smoke + r.tornadoes;
            put(want, r.active, r.rebuilt, r.tick); for (auto n : {r.flames, r.smoke, r.tornadoes, r.debris, r.fireFunnels, r.sprays, r.embers, r.scars, r.voices, r.bolts}) put(want, std::uint32_t(n)); for (float x : {r.maxFireness, r.maxSpray, r.meanWindX, r.meanWindZ, r.rain}) pf(want, x); });
        std::string e = s.runtime.error(); put(want, e); return true;
    }
    if (what == 23) { if (!one(4)) return false; begin(); s.runtime.stop(s.targets); return true; }
    const auto* ledger = w.resourceConst<world::NatureFallHostState>();
    if (what == 24) { begin(); Entity e = es[std::size_t(upto(one(6) ? int(es.size()) : 14))]; std::uint32_t kind = 1 + upto(3); std::uint64_t key = upto(9); if (!s.kinds.empty() && !one(5)) { auto& p = s.kinds[std::size_t(upto(int(s.kinds.size())))]; kind = p.anchor.speciesId; key = p.anchor.plantKey; } put(list, e, kind, key); put(want, world::bindNatureFallPlant(w, e, {kind, key})); return true; }
    if (what == 25) { begin(); Entity e = es[std::size_t(upto(int(es.size())))]; put(list, e); put(want, world::unbindNatureFallPlant(w, e)); return true; }
    if (what == 26) { begin(); const std::int32_t most = one(30) ? 0 : 1 + upto(12); put(list, most);
        told(want, [&] { const auto r = world::dispatchPhysisTerraWeaveFalls(w, std::size_t(most)); seenSizes[12] += r.committed; for (auto n : {r.pendingAtStart, r.visited, r.committed, r.retry, r.stale, r.pendingAtEnd}) put(want, std::uint32_t(n)); });
        landOut(want, w); return true; }
    if (what == 27 || what == 28) {
        if (ledger->records.empty()) return false; begin(); const auto r = ledger->records[std::size_t(upto(int(ledger->records.size())))]; Entity e = Entity::fromPacked(r.entityPacked); std::uint64_t key = r.eventKey + (one(12) ? 1 : 0), tick = r.climateTick; put(list, e, key, tick);
        if (what == 28) { put(want, world::retireNatureFall(w, e, key, tick)); return true; }
        auto p = somePlant(r.plant.speciesId, r.plant.plantKey); if (one(8)) p = wrong(p); plantIn(list, p);
        told(want, [&] { const bool ok = world::repairPhysisTerraWeavePlant(w, e, key, tick, p); seenSizes[13] += ok; put(want, ok); }); landOut(want, w); return true; }
    if (what == 29) { begin(); const std::uint64_t before = one(2) ? sim.tick() : std::uint64_t(upto(20)); const std::int32_t most = one(20) ? 0 : 1 + upto(5); put(list, before, most); told(want, [&] { put(want, std::uint32_t(world::pruneNatureFallHistory(w, before, std::size_t(most)))); }); return true; }
    if (what == 30) { begin(); const std::int32_t lost = one(3) && !s.scene.live.empty() ? std::int32_t(std::next(s.scene.live.begin(), upto(int(s.scene.live.size())))->first) : 0; put(list, lost); if (lost) s.scene.live[std::uint32_t(lost)] = false;
        const auto r = s.bridge.reconcile(cw, s.bodies, species, &s.forest); seenSizes[14] += r.spawned; for (auto n : {r.spawned, r.reused, r.failed, r.removed}) put(want, std::uint32_t(n)); return true; }
    if (what == 31) { begin(); s.scene.now = sim.tick(); auto f = s.bridge.captureFrame(s.bodies); s.frame.clear(); { Archive a(&s.frame); io(a, f); } want.insert(want.end(), s.frame.begin(), s.frame.end()); return true; }
    if (what == 32) { if (s.frame.empty()) return false; begin(); Bytes b = s.frame; damage(b); put(list, b); world::NatureFallPhysicsFrame f; Archive a(static_cast<const Bytes&>(b)); io(a, f); put(want, a.ok()); if (a.ok()) { ++seenSizes[15]; put(want, s.bridge.restoreFrame(f, s.bodies)); } return true; }
    if (what == 33) { begin(); std::vector<PersistentEcsRegistry::LoadedHash::Chunk> all; for (const char* id : {"world.physis_nature_fall", "world.physis_nature_fall_plant"}) { PersistentEcsRegistry::LoadedHash::Chunk c; sim.persistentEcs().captureSchema(w, id, c); damage(c.bytes); put(list, c.bytes); all.push_back(c); }
        for (auto& c : all) { World copy = w; bool ok = false; try { ok = sim.persistentEcs().restoreSchemas(copy, {c}); } catch (const std::exception&) {} put(want, ok); if (std::getenv("TALK")) { std::printf("old %s ok %d:", c.id.c_str(), ok); for (char x : c.bytes) std::printf("%02x", std::uint8_t(x)); std::printf("\n"); } } return true; }
    return false;
}
