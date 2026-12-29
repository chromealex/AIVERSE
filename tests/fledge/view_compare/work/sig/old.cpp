#include "engine/fx/SpectraFxCueInbox.h"
#include "engine/fx/SpectraFxEmitterController.h"
#include "engine/fx/SpectraFxGraphAuthoring.h"
#include "engine/fx/SpectraFxGraphAsset.h"
#include <cstdarg>
using namespace nemi; using namespace nemi::fx; using std::string;
using A = SpectraFxCue::Action;
static std::vector<string>* L; static uint64_t S; static long last;
static int nx(int n) { S = S * 6364136223846793005ull + 1442695040888963407ull; return int((S >> 33) % uint64_t(n)); }
static void say(const char* f, ...) { char b[2000]; va_list a; va_start(a, f); vsnprintf(b, 2000, f, a); va_end(a); L->push_back(b); }
static int num(float x) { return int(floorf(x * 1000.f + .5f)); }
static string sh(float3 p, float3 d, float s, float4 t) { char b[99]; snprintf(b, 99, "%d %d %d %d", num(p.x), num(d.z), num(s), num(t.x)); return b; }
static const char* tf(bool b) { return b ? "true" : "false"; }
static uint32_t ids(long x) { return uint32_t(x); }
namespace nemi::fx {
struct ParticleSystem::Impl {}; ParticleSystem::ParticleSystem() {} ParticleSystem::~ParticleSystem() {}
FxHandle ParticleSystem::play(const string& e, float3 p, float3 d, float s, float4 t) { ++last; bool ok = e != "missing" && last % 7; say("play %s %s %s", e.c_str(), sh(p, d, s, t).c_str(), tf(ok)); return {ok ? ids(last) : 0}; }
void ParticleSystem::move(FxHandle h, float3 p, float3 d) { say("move %u %d %d", h.id, num(p.x), num(d.z)); }
void ParticleSystem::stop(FxHandle h) { say("end %u false", h.id); } void ParticleSystem::kill(FxHandle h) { say("end %u true", h.id); }
bool ParticleSystem::playing(FxHandle h) const { return h.id % 3; }
float gs = 1, gt = 1;
}
static SpectraFxCue pick(int act) { SpectraFxCue c; c.action = A(act); c.id = nx(5); c.key = nx(5); c.position = {float(nx(9)), 0, 0}; c.direction = {0, 0, float(nx(3))}; c.scale = nx(9) * .5f; c.tint.x = nx(3) * .5f; return c; }
static const char* NAMES[] = {"", "missing", "a", "b"};
string old_try(long seed) {
    std::vector<string> out; L = &out; S = uint64_t(seed * 7 + 1); last = 0; ParticleSystem to;
    SpectraFxCommandQueue q(size_t(1 + nx(12))); SpectraFxCueBridge m; SpectraFxCueInbox b(size_t(1 + nx(9))); SpectraFxCpuEmitterRuntime e; SpectraFxEmitterEventRouter tells; SpectraFxEmitterController c_(e, tells); SpectraFxGraphRegistry all; long lost = 0;
    bool more = false; auto take = [&](const SpectraFxCue& c) { say("take %d %u %llu %s", int(c.action), c.id, (unsigned long long)c.key, sh(c.position, c.direction, c.scale, c.tint).c_str()); if (more && !nx(9)) b.submit(pick(0), true, b.epoch()); return m.dispatch(c, q); };
    for (int k = 0, n = nx(120); k < n; ++k) {
        int w = nx(20);
        if (w < 6) { auto c = pick(nx(4)); bool v = nx(20) != 0; auto ep = nx(20) == 0 ? 0 : b.epoch(); bool r = b.submit(c, v, ep); say("submit %s %zu", tf(r), b.pending()); }
        else if (w < 8) { int l = nx(6); more = false; b.drain(take, size_t(l)); }
        else if (w == 8) { int l = nx(6); more = true; b.drainPrioritized([](auto& c) { return double(c.scale); }, take, size_t(l)); }
        else if (w < 11) q.flush(to);
        else if (w == 11) { int id = nx(5); auto c = pick(0); auto* e2 = NAMES[nx(4)]; m.bind(uint32_t(id), {e2, c.scale, c.tint, nx(6) != 0}); }
        else if (w == 12) { SpectraFxEmitterProgram p; for (int i = 0, z = 1 + nx(4); i < z; ++i) { auto* f = NAMES[nx(4)]; auto c = pick(0); int st = nx(9) == 0 ? nx(4) : i; bool on = nx(5) != 0; p.stages.push_back({SpectraFxStage(st), on, f, c.scale, {c.tint.x, 1, 1, 1}}); } auto c = pick(0); if (!c.key) ++lost; bool r = c_.start(c.key, p, to, c.position, c.direction, c.scale, c.tint); say("start %s", tf(r)); }
        else if (w == 13) { auto c = pick(1); gs = c.scale; gt = c.tint.x; bool r = c_.move(c.key, to, c.position, c.direction); say("moved %s", tf(r)); gs = gt = 1; }
        else if (w == 14) { int key = nx(5); bool z = nx(2) == 0; bool r = c_.stop(uint64_t(key), to, z); say("stopped %s", tf(r)); }
        else if (w == 15) { c_.poll(to); say("told %zu", tells.pending()); int z = nx(9); tells.drain(q, size_t(z)); }
        else if (w == 16) { auto c = pick(0); int ev = nx(5), mk = nx(3); auto* f = NAMES[nx(4)]; tells.link(c.key, SpectraFxEmitterEvent(ev), {uint32_t(mk), f, c.scale, nx(6) != 0}); }
        else if (w == 17) { SpectraFxEmitterEventRecord r; r.type = SpectraFxEmitterEvent(nx(5)); r.marker = uint32_t(nx(3)); r.depth = uint8_t(nx(6)); auto c = pick(0); r.emitterKey = c.key; r.position = c.position; r.direction = c.direction; r.scale = c.scale; r.tint = c.tint; say("tell %s", tf(tells.publish(r))); }
        else if (w == 18) {
            int z = 1 + nx(7); std::vector<SpectraFxNode> nodes;
            for (int i = 0; i < z; ++i) { SpectraFxNode o; o.kind = SpectraFxNodeKind(i ? 1 + nx(8) : 0); o.source = i ? uint32_t(nx(i)) : 0; if (nx(3) == 0 && i) o.kind = SpectraFxNodeKind::Emit; auto c = pick(0); o.factor = c.scale; o.tint.x = c.tint.x; o.cueId = uint32_t(nx(5)); o.offset.x = c.position.x; if (o.kind == SpectraFxNodeKind::ParameterScale || o.kind == SpectraFxNodeKind::ParameterTint || o.kind == SpectraFxNodeKind::Gate) o.parameter = string(1, "xyz"[nx(3)]); nodes.push_back(o); }
            SpectraFxGraphParameters u; u.setScalar("x", float(nx(3))); u.setColor("y", {float(nx(3)), 1, 1, 1}); u.setFlag("z", nx(3) != 0);
            const char* nm[] = {"", "g", "h", "none"}; string name = nm[nx(3)]; SpectraFxGraph g; g.setNodes(nodes); string err; all.define(name, g, u, &err); say("define %s", err.c_str());
            if (g.validate() && nx(3) == 0) {
                SpectraFxNode o; o.kind = SpectraFxNodeKind(1 + nx(8)); o.cueId = uint32_t(nx(5)); o.parameter = "x"; SpectraFxGraphAuthoring a(g); int what = nx(4); int pl = nx(z + 1), so = nx(z + 1); string er;
                if (what == 0) a.append(o, &er); else if (what == 1) a.update(size_t(pl), o, &er); else if (what == 2) a.remove(size_t(pl), &er); else a.connect(size_t(pl), size_t(so), &er);
                say("edit %s %llu", er.c_str(), (unsigned long long)a.revision()); out.push_back(SpectraFxGraphAssetCodec::write({name, a.graph(), u}).dump(-1));
            }
            int id = nx(5); all.route(uint32_t(id), nm[nx(4)]); if (nx(9) == 0) say("forget %s", tf(all.erase("g")));
        } else { SpectraFxGraphParameters o; if (nx(2) == 0) o.setScalar("x", 2); if (nx(2) == 0) o.setFlag("z", true); auto c = pick(nx(4)); auto r = all.dispatch(c, m, q, o); say("run %zu %zu %s", r.emitted, r.rejected, tf(r.valid)); }
        if (!nx(60)) q.reset(to); if (!nx(60)) c_.reset(to); if (!nx(60)) b.reset();
    }
    auto U = [](uint64_t x) { return (unsigned long long)x; };
    auto& x = q.stats(); auto& y = m.stats(); say("%llu %llu %llu %llu %llu | %llu %llu %llu %llu %llu", U(x.submitted), U(x.dropped), U(x.played), U(x.failed), U(x.stopped), U(y.received), U(y.resolved), U(y.unbound), U(y.invalid), U(y.rejected));
    auto& z = b.stats(); say("%llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu %llu", U(z.submitted), U(z.accepted), U(z.coalescedMoves), U(z.dropped), U(z.hidden), U(z.invalid), U(z.stale), U(z.evicted), U(z.drained), U(z.dispatchFailed), U(z.resets), U(z.coalescedStops), U(z.reservedLifecycle), U(z.priorityDrained));
    auto& t = tells.stats(); auto& v = e.stats(); auto& g = all.stats(); say("%llu %llu %llu %llu %llu | %llu %llu %llu %llu %llu %llu | %llu %llu %llu %llu %llu", U(t.submitted), U(t.processed), U(t.spawned), U(t.rejected), U(t.depthLimited), U(v.starts), U(v.failed + lost), U(v.replaced), U(v.moves), U(v.stops), U(v.kills), U(g.received), U(g.graphExecuted), U(g.directDispatched), U(g.missingGraph), U(g.rejected));
    string r; for (auto& s : out) r += (r.empty() && &s == &out[0] ? "" : "\n") + s; return r;
}
