#include "engine/fx/SpectraFxEntityEffects.h"
#include <random>
#include <optional>
using namespace nemi; using namespace nemi::fx;
namespace nemi::fx { std::string* LOG; }
struct R { std::mt19937_64 g; int n(int k) { return int(g() % uint64_t(k)); } bool p(int k) { return n(100) < k; } float f() { return float(int64_t(g() >> 40)) / 16777216.f; } };
static const char* EFF[] = {"smoke", "exhaust", "boom", "fire", "a", "gpu_x", "gpu_yy", "gpu_z1", "big_gpu_one", "no", "missing", "dé\u0301"};
static const char* CUE[] = {"spawned", "died", "despawned", "fired", "hit", "ability:heal", ""};
static const char* SEL[] = {"*", "unit", "type:tank", "type:x", "x", "", "weapon:0", "weapon:gun"};
static std::string num(R& r) {
    static const char* odd[] = {"0", "-1", "1e39", "100", "100.0001", "60", "61", "1e-50", "0.4", "true", "null", "\"3\"", "-0.0", "3.0000001", "1e5"};
    if (r.p(8)) return odd[r.n(15)];
    char b[40]; snprintf(b, 40, "%.*f", r.n(9), r.f() * (r.p(50) ? 2 : 40) + .01); return b;
}
static std::string ref(R& r) {
    std::string e = std::string("\"") + EFF[r.n(12)] + "\"";
    if (r.p(1)) return r.p(50) ? "7" : "[]";
    if (r.p(1)) return "\"\"";
    if (r.p(1)) return "\"" + std::string(126 + r.n(5), 'q') + "\"";
    if (r.p(35)) return e;
    std::string s = r.p(98) ? "{\"effect\":" + e : "{\"kill\":false";
    if (r.p(50)) { s += ",\"offset\":[" + num(r) + "," + num(r) + "," + num(r); s += r.p(1) ? ",1]" : "]"; }
    if (r.p(40)) s += ",\"scale\":" + num(r);
    if (r.p(70)) { const char* w[] = {"\"always\"", "\"moving\"", "\"idle\"", "\"damaged\"", "\"some\"", "4", "null"}; s += std::string(",\"when\":") + w[r.p(97) ? r.n(4) : r.n(7)]; }
    if (r.p(40)) s += ",\"below\":" + num(r);
    if (r.p(50)) { const char* w[] = {"\"up\"", "\"forward\"", "\"backward\"", "\"down\"", "null"}; s += std::string(",\"direction\":") + w[r.p(97) ? r.n(3) : r.n(5)]; }
    if (r.p(30)) s += r.p(90) ? ",\"kill\":true" : ",\"kill\":1";
    if (r.p(30)) s += ",\"seconds\":" + num(r);
    if (r.p(1)) s += ",\"color\":1";
    return s + "}";
}
static std::string rule(R& r) {
    if (r.p(1)) return "5";
    std::string s = "{"; const char* c = "";
    if (r.p(70)) {
        s += "\"attach\":"; c = ",";
        if (r.p(20)) s += ref(r); else if (r.p(5)) s += "null"; else { s += "["; for (int i = 0, n = r.n(4); i < n; ++i) s += (i ? "," : "") + ref(r); s += "]"; }
    }
    if (r.p(70)) { s += c; c = ","; s += r.p(1) ? "\"on\":null" : "\"on\":{"; if (s.back() == '{') { for (int i = 0, n = r.n(6); i < n; ++i) s += std::string(i ? "," : "") + "\"" + CUE[r.n(7)] + "\":" + (r.p(15) ? "null" : ref(r)); s += "}"; } }
    if (r.p(1)) s += std::string(c) + "\"of\":{}";
    return s + "}";
}
static std::string block(R& r) {
    if (r.p(1)) return r.p(50) ? "[]" : "null";
    if (r.p(1)) return "{\"entitys\":{}}";
    if (r.p(1)) return r.p(50) ? "{\"entities\":null}" : "{\"entities\":[1]}";
    std::string s = "{\"version\":1,\"entities\":{";
    for (int i = 0, n = 1 + r.n(5); i < n; ++i) s += std::string(i ? "," : "") + "\"" + SEL[r.n(8)] + "\":" + rule(r);
    return s + "}}";
}
static std::string list(R& r) {
    bool l = r.p(50); std::string s = l ? "[" : "{";
    if (r.p(2)) return "3";
    for (int i = 0, n = r.n(4); i < n; ++i) {
        if (i) s += ",";
        if (!l) s += std::string("\"") + (r.p(50) ? "tank" : "gun") + "\":";
        if (r.p(10)) { s += "7"; continue; }
        s += "{\"q\":1"; if (r.p(60)) s += r.p(90) ? ",\"id\":\"gun\"" : ",\"id\":5";
        if (r.p(70)) s += ",\"spectraFx\":" + (r.p(10) ? "null" : rule(r));
        s += "}";
    }
    return s + (l ? "]" : "}");
}
static void show(const SpectraFxEffectRef& e) { say(" %s %x %x %x %x %d %x %d %d %x\n", e.effect.c_str(), V3(e.offset), bit(e.scale), int(e.when), bit(e.below), int(e.axis), int(e.kill), bit(e.seconds)); }
static SpectraFxEntityTable table(R& r) {
    SpectraFxEntityTable t;
    for (int i = 0, n = r.n(4) + (r.p(95)); i < n; ++i) {
        std::string why = "-"; bool ok;
        if (r.p(35)) { auto j = Json::parse(list(r)); const char* p = r.p(50) ? "type:" : "weapon:"; const char* id = r.p(80) ? "id" : "q"; ok = t.readInline(j, p, id, r.p(90) ? &why : nullptr); }
        else ok = t.read(Json::parse(block(r)), &why);
        say("read %d %s size %d\n", ok, why.c_str(), int(t.size()));
        if (r.p(20)) t.resolve({"unit"});
    }
    for (auto& n : t.effectNames()) say("name %s\n", n.c_str());
    return t;
}
long RUN(int seed, std::string& log, bool big) {
    LOG = &log; R r{std::mt19937_64(seed)};
    ParticleSystem cpu; SpectraFxEntityEffects fx; long calls = 0;
    auto flush = [&] { fx.flushGpu([&](const SpectraFxCue& c) { say("cue %x %d %llx %x %x %x %x %x %x %x\n", c.id, int(c.action), (unsigned long long)c.key, V3(c.position), V3(c.direction), bit(c.scale)); }); };
    auto setup = [&](bool live) {
        SpectraFxEntityEffects::Backend b;
        if (r.p(96)) b.cpu = &cpu;
        if (r.p(95)) b.isGpuAsset = [](const std::string& n) { say("gpu? %s\n", n.c_str()); return n.find("gpu") != std::string::npos; };
        if (r.p(95)) b.routeGpu = [](uint32_t id, const std::string& n, float s) { say("route %x %s %x\n", id, n.c_str(), bit(s)); };
        fx.configure(table(r), std::move(b), live);
        say("enabled %d\n", fx.enabled());
    };
    if (big) {
        std::string s = R"({"entities":{"unit":{"attach":["smoke",{"effect":"gpu_x","when":"moving"},{"effect":"gpu_yy","when":"damaged","direction":"forward"}],"on":{"died":"boom","hit":"gpu_z1","spawned":"fire"}}}})";
        SpectraFxEntityTable t; t.read(Json::parse(s)); SpectraFxEntityEffects::Backend b; b.cpu = &cpu; b.isGpuAsset = [](const std::string& n) { return n.find("gpu") != std::string::npos; }; b.routeGpu = [](uint32_t, const std::string&, float) {};
        fx.configure(std::move(t), std::move(b));
        for (int f = 0; f < 3000; ++f) {
            fx.beginFrame(.016f);
            for (int i = 0; i < 200; ++i) { if ((i + f / 10) % 37 == 0) continue; int k = fx.rule({"*", "unit", "type:tank"}); fx.entity(uint64_t(i), k, {{i + f * .03f * (i % 3), 0, 1.f * i}, {0, 0, 1}}, (f + i) % 400 < 390, i % 5 * .25f); if (i % 50 == 0) fx.cue(uint64_t(i), "hit"); }
            fx.endFrame(); fx.flushGpu([](const SpectraFxCue&) {}); log.clear();
            if (f % 1000 == 999) { FILE* m = fopen("/proc/self/statm", "r"); long a, c; fscanf(m, "%ld %ld", &a, &c); fclose(m); printf("frame %d resident %ld KB\n", f, c * 4); }
        }
        return 0;
    }
    setup(false);
    float3 at[8]{}; bool alive[8]; for (auto& a : alive) a = true;
    for (int f = 0, n = 3 + r.n(40); f < n; ++f) {
        if (r.p(3)) setup(r.p(60));
        if (r.p(2)) fx.reset(r.p(50));
        fx.beginFrame(r.p(3) ? 0.f : r.p(3) ? NAN : r.p(3) ? 5.f : .016f + .02f * r.f());
        for (int i = 0; i < 8; ++i) {
            if (r.p(i == 7 ? 50 : 6)) continue;
            std::vector<std::string> sel; for (int k = 0, m = r.n(4); k < m && i < 6; ++k) sel.push_back(SEL[(i + k) % 8]);
            if (i >= 6 || r.p(80)) sel = {"*", "unit", SEL[2 + i % 6]};
            const int rl = r.p(1) ? -1 : fx.rule(sel);
            if (rl >= 0 && r.p(3)) { const auto& x = fx.table().resolved(rl); say("rule %d attach %d on %d\n", rl, int(x.attach.size()), int(x.on.size())); for (auto& e : x.attach) show(e); for (auto c : CUE) if (x.on.count(c)) { say("%s", c); show(x.on.at(c)); } }
            if (r.p(50)) { at[i].x += r.f() * .1f; at[i].z -= r.f() * .05f; }
            if (r.p(1)) at[i].x = r.p(50) ? NAN : 1e30f; else if (!(std::abs(at[i].x) < 1e20f)) at[i].x = 0;
            if (r.p(4)) alive[i] = !alive[i];
            float3 w{r.f() - .5f, r.p(50) ? 0 : r.f() - .5f, r.f() - .5f}; if (r.p(4)) w = {0, r.p(50) ? 1.f : 0.f, 0}; if (r.p(2)) w = {1e-6f, 0, 1e-6f}; if (r.p(2)) w = {1e-9f, 0, 0};
            const uint64_t id = i == 3 ? (uint64_t{1} << 63 | 3) : i;
            fx.entity(id, rl, {at[i], w}, alive[i], r.p(20) ? -1 : r.p(1) ? NAN : r.f());
            if (r.p(15)) fx.cue(id, CUE[r.n(7)]);
            if (r.p(10)) fx.cue(id, CUE[r.n(7)], {at[i], {1, 2, 3}});
            if (r.p(5)) fx.cueAt(rl, CUE[r.n(7)], {at[i], w});
        }
        if (r.p(20)) fx.cue(uint64_t(r.n(10)), "hit");
        fx.endFrame();
        SpectraFxEntityEffects::Pose q; const int k = r.n(9); const bool has = fx.pose(uint64_t(k), q); say("pose %d %d %x %x %x %x %x %x\n", has, fx.tracked(uint64_t(k)), V3(q.position), V3(q.forward));
        const auto& s = fx.stats(); say("stats"); for (int i = 0; i < 11; ++i) say(" %llu", ((const unsigned long long*)&s)[i]); say(" pending %d\n", int(fx.pendingGpu()));
        if (r.p(90)) flush();
    }
    flush(); return calls;
}
