// Agent playtest observer and incident frames (Playtest.h, docs/playtest.md): who is stuck or idle is decided in
// engine/fledge/playtest_watch.fdg, frames are drawn in playtest_frame.fdg; here is what reads the simulation.
//
// GPU-TWIN: exempt — diagnostic, read-only bookkeeping sampled once per game second (a hash map of movers, per-player
// counters) and a rare top-down debug raster of at most a few dozen report frames per run; it never feeds the
// simulation, is not on a per-frame path and is dominated by the simulation step it watches (docs/playtest.md).
#include "Playtest.h"
#include <algorithm>
#include <bit>
#include <span>
#include "../sim/CommonComponents.h"
#include "../fledge/Call.h"
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STBI_WRITE_NO_STDIO
#include "../../third_party/stb_image_write/stb_image_write.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace nemi::playtest {
using namespace fledge::detail;

const char* incidentKindName(IncidentKind k) {
    switch (k) {
        case IncidentKind::Crash: return "crash";
        case IncidentKind::ScriptError: return "script-error";
        case IncidentKind::Stuck: return "stuck";
        case IncidentKind::DeadEnd: return "dead-end";
        case IncidentKind::Idle: return "idle";
        case IncidentKind::Frozen: return "frozen";
        case IncidentKind::Timeout: return "timeout";
        case IncidentKind::Nondeterministic: return "nondeterministic";
    }
    return "?";
}

bool incidentIsFailure(IncidentKind k) {
    return k == IncidentKind::Crash || k == IncidentKind::ScriptError || k == IncidentKind::Nondeterministic;
}

std::vector<uint8_t> encodePng(int w, int h, const std::vector<uint8_t>& rgba) {
    std::vector<uint8_t> out;
    if (w <= 0 || h <= 0 || rgba.size() != size_t(w) * size_t(h) * 4) return out;
    stbi_write_png_to_func([](void* ctx, void* data, int size) {
        auto* o = static_cast<std::vector<uint8_t>*>(ctx);
        o->insert(o->end(), static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + size);
    }, &out, w, h, 4, rgba.data(), w * 4);
    return out;
}

namespace {
bool contains(const std::vector<uint8_t>& v, uint8_t s) { return std::find(v.begin(), v.end(), s) != v.end(); }
} // namespace

void Observer::readIntent(Simulation& sim, Json& out) {
    out = Json();
    if (!intent_) return;
    try { out = intent_(sim.tick()); } catch (...) { out = Json(); }
}

void Observer::begin(Simulation& sim) {
    tickRate_ = std::max<uint32_t>(1, sim.tickRate());
    sampleTicks_ = cfg_.sampleTicks ? cfg_.sampleTicks : tickRate_;
    intent_ = sim.openDiagnosticSource(kIntentSource);
    players_.clear();
    watch_.clear();
    for (auto& p : sim.players()) {
        PlayerStats s;
        s.slot = p.slot; s.team = p.team; s.name = p.name; s.alive = p.alive;
        s.passive = contains(cfg_.passiveSlots, p.slot);
        players_.push_back(s);
        Watch w; w.progress = w.command = sim.tick();
        watch_.push_back(w);
    }
    Json in;
    readIntent(sim, in);
    if (in["bounds"].isArray() && in["bounds"].size() == 4) {
        for (int i = 0; i < 4; ++i) bounds_[i] = in["bounds"][size_t(i)].toDouble();
        hasBounds_ = bounds_[2] > bounds_[0] && bounds_[3] > bounds_[1];
    }
    if (in["terrain"].isObject()) terrain_ = in["terrain"];
    commandCursor_ = sim.executedCommands().size();
    lastActivityTick_ = sim.tick();
    nextTimeline_ = cfg_.timelineSeconds > 0 ? sim.tick() + uint32_t(cfg_.timelineSeconds * tickRate_) : UINT32_MAX;
}

void Observer::afterStep(Simulation& sim) {
    const uint32_t tick = sim.tick();
    if (!sim.events().empty()) lastActivityTick_ = tick;
    for (auto& e : sim.events())
        for (size_t i = 0; i < players_.size(); ++i)
            if (players_[i].slot == e.player && e.player != 0) { players_[i].events++; watch_[i].progress = tick; }
    const auto& cmds = sim.executedCommands();
    for (; commandCursor_ < cmds.size(); ++commandCursor_) {
        const uint8_t p = cmds[commandCursor_].player;
        for (size_t i = 0; i < players_.size(); ++i)
            if (players_[i].slot == p) { players_[i].commands++; watch_[i].command = tick; }
    }
    if (tick % sampleTicks_ == 0) sample(sim);
    if (cfg_.frames && tick >= nextTimeline_) {
        captureFrame(sim, "timeline-" + std::to_string(tick / tickRate_) + "s", nullptr);
        nextTimeline_ = tick + uint32_t(cfg_.timelineSeconds * tickRate_);
    }
}

void Observer::sample(Simulation& sim) {
    const ThreadMemory memory;
    const uint32_t tick = sim.tick();
    const World& world = static_cast<const Simulation&>(sim).world();
    // movement anywhere (world-frozen detection) and objects per player
    bool moved = false;
    std::vector<uint32_t> owned(players_.size(), 0);
    world.eachExistingConst<Transform>([&](Entity e, const Transform& t) {
        if (!moved && (t.pos.x != t.prevPos.x || t.pos.y != t.prevPos.y || t.pos.z != t.prevPos.z)) moved = true;
        if (const auto* o = world.tryGetConst<Owner>(e))
            for (size_t i = 0; i < players_.size(); ++i) if (players_[i].slot == o->player && o->player != 0) { ++owned[i]; break; }
    });
    if (moved) lastActivityTick_ = tick;
    for (size_t i = 0; i < players_.size(); ++i) {
        auto& s = players_[i];
        auto& w = watch_[i];
        if (const auto* p = sim.player(s.slot)) s.alive = p->alive;
        s.objectsPeak = std::max(s.objectsPeak, owned[i]);
        s.objectsFinal = owned[i];
        w = std::bit_cast<Watch>(nemi_fdg_playtest_look(std::bit_cast<PlaytestWatch>(w), int32_t(owned[i]), tick, tickRate_, cfg_.deadEndSeconds, cfg_.idleSeconds, s.alive && !s.passive));
        if (w.found & 1) tell(sim, IncidentKind::DeadEnd, s.slot, text(nemi_fdg_playtest_dead_end_text(given(s.name), double(tick - w.progress) / tickRate_, w.objects)));
        if (w.found & 2) tell(sim, IncidentKind::Idle, s.slot, text(nemi_fdg_playtest_idle_text(given(s.name), double(tick - w.command) / tickRate_)));
    }
    if (intent_) sampleStuck(sim);   // needs the module's intent source
    if (sim.result() == 0) {         // the whole world froze
        const double quiet = double(tick - lastActivityTick_) / tickRate_;
        if (quiet < cfg_.frozenSeconds) frozenReported_ = false;
        else if (!frozenReported_) {
            tell(sim, IncidentKind::Frozen, 0, text(nemi_fdg_playtest_frozen_text(quiet)));
            frozenReported_ = true;
        }
    }
}

void Observer::sampleStuck(Simulation& sim) {
    Json in;
    readIntent(sim, in);
    std::vector<int64_t> ids;
    std::vector<double> rows;   // x, z and the goal x, z
    for (auto& row : in["movers"].items()) {
        if (!row.isArray() || row.size() < 5) continue;
        ids.push_back(row[size_t(0)].integer());
        for (size_t i = 1; i < 5; ++i) rows.push_back(row[i].toDouble());
    }
    std::vector<uint8_t> stuck(ids.size());
    const PlaytestLimits limits{uint32_t(cfg_.stuckSeconds * tickRate_), cfg_.stuckDistance, cfg_.stuckArriveRadius};
    const auto now = nemi_fdg_playtest_follow(items(std::span(movers_)), items(std::span(ids)), items(std::span(rows)), sim.tick(), limits, items(std::span(stuck)));
    static_assert(sizeof(Mover) == sizeof(PlaytestMover));
    movers_ = copiedAs<Mover>(now);
    std::vector<size_t> hits;
    std::vector<double> spots;
    for (size_t i = 0; i < ids.size(); ++i)
        if (stuck[i]) { hits.push_back(i); spots.insert(spots.end(), {rows[4 * i], rows[4 * i + 1]}); }
    if (hits.empty()) return;
    const World& world = static_cast<const Simulation&>(sim).world();
    for (const PlaytestStuck& group : copiedAs<PlaytestStuck>(nemi_fdg_playtest_groups(items(std::span(spots)), std::max(1.0, cfg_.stuckClusterCell)))) {   // one incident per cluster cell
        const std::pair key{group.cell_x, group.cell_z};
        const auto detail = [&](const Incident& st) { return text(nemi_fdg_playtest_stuck_text(st.count, st.repeats, st.x, st.z, cfg_.stuckSeconds, st.goalX, st.goalZ)); };
        if (auto seen = stuckCells_.find(key); seen != stuckCells_.end() && seen->second < incidents_.size()) {   // same spot again
            Incident& st = incidents_[seen->second];
            st.count += uint32_t(group.count);
            st.repeats += 1;
            st.detail = detail(st);
            continue;
        }
        const size_t first = hits[size_t(group.first)];
        Incident st; st.kind = IncidentKind::Stuck;
        st.entity = uint64_t(ids[first]); st.count = uint32_t(group.count);
        if (const auto* o = world.tryGetConst<Owner>(Entity::fromPacked(st.entity))) st.player = o->player;
        st.x = group.x; st.z = group.z; st.hasPos = true;
        st.goalX = rows[4 * first + 2]; st.goalZ = rows[4 * first + 3]; st.hasGoal = true;
        st.detail = detail(st);
        const size_t before = incidents_.size();
        addIncident(sim, st);
        if (incidents_.size() > before) stuckCells_[key] = before;
    }
}

void Observer::tell(Simulation& sim, IncidentKind kind, uint8_t player, std::string detail) {
    Incident in;
    in.kind = kind; in.player = player; in.detail = std::move(detail);
    addIncident(sim, std::move(in));
}

void Observer::addIncident(Simulation& sim, Incident in) {
    if (incidents_.size() >= cfg_.maxIncidents) { ++dropped_; return; }
    in.tick = in.tick ? in.tick : sim.tick();
    if (cfg_.frames && frames_.size() < cfg_.maxFrames)
        in.frame = captureFrame(sim, "incident-" + std::to_string(incidents_.size() + 1), &in);
    incidents_.push_back(std::move(in));
}

void Observer::noteCrash(Simulation& sim, const std::string& what) { tell(sim, IncidentKind::Crash, 0, what); }
void Observer::noteScriptError(Simulation& sim, const std::string& what) { tell(sim, IncidentKind::ScriptError, 0, what); }

void Observer::finish(Simulation& sim, bool timeLimit) {
    if (finished_) return;
    finished_ = true;
    endTick_ = sim.tick();
    try { result_ = sim.result(); } catch (...) { result_ = 0; }
    for (size_t i = 0; i < players_.size(); ++i)
        if (const auto* p = sim.player(players_[i].slot)) players_[i].alive = p->alive;
    if (timeLimit && result_ == 0) {
        const ThreadMemory memory;
        tell(sim, IncidentKind::Timeout, 0, text(nemi_fdg_playtest_timeout_text(double(endTick_) / tickRate_)));
    }
    if (cfg_.frames) captureFrame(sim, "final", nullptr);
}

int Observer::captureFrame(Simulation& sim, const std::string& label, const Incident* focus) {
    // the final frame is always kept, even past maxFrames
    if (label != "final" && frames_.size() >= cfg_.maxFrames) return -1;
    std::vector<double> spots;
    std::vector<uint8_t> owners;
    const World& world = static_cast<const Simulation&>(sim).world();
    world.eachExistingConst<Transform>([&](Entity e, const Transform& t) {
        const auto* o = world.tryGetConst<Owner>(e);
        spots.push_back(t.pos.x.toDouble());
        spots.push_back(t.pos.z.toDouble());
        owners.push_back(o ? o->player : 0);
    });
    const ThreadMemory memory;
    const auto view = nemi_fdg_playtest_view(items(std::span(bounds_, hasBounds_ ? 4 : 0)), items(std::span(spots)), cfg_.frameSize);
    std::vector<std::string> rock;   // blocked cells over bounds
    int wide = 0;
    if (terrain_.isObject()) {
        wide = int(terrain_.getInt("w"));
        const auto& rows = terrain_["rows"].items();
        if (wide > 0 && !rows.empty() && int64_t(rows.size()) == terrain_.getInt("h")) for (auto& r : rows) rock.push_back(r.str());
    }
    PlaytestFocus at{};
    if (focus) at = {focus->x, focus->z, focus->goalX, focus->goalZ, true, focus->hasPos, focus->hasGoal};
    std::vector<uint8_t> px(size_t(view.width) * size_t(view.height) * 4);
    nemi_fdg_playtest_draw(items(std::span(px)), view, GivenTexts(rock), wide, items(std::span(spots)), items(std::span(owners)), at);
    Frame f;
    f.tick = sim.tick();
    f.label = label;
    f.png = encodePng(view.width, view.height, px);
    frames_.push_back(std::move(f));
    return int(frames_.size()) - 1;
}

Json Observer::toJson(const Simulation& sim, const std::string& framePrefix) const {
    Json r = Json::object();
    r.set("schema", Json::string("aiverse.playtest.run/1"));
    const uint32_t end = finished_ ? endTick_ : sim.tick();
    r.set("ticks", Json::number(int64_t(end)));
    r.set("tickRate", Json::number(int64_t(tickRate_)));
    r.set("seconds", Json::number(double(end) / tickRate_, 1));
    r.set("result", Json::number(int64_t(result_)));
    r.set("stuckDetection", Json::fromBool(bool(intent_)));
    Json ps = Json::array();
    for (auto& s : players_) {
        Json p = Json::object();
        p.set("slot", Json::number(int64_t(s.slot)));
        p.set("name", Json::string(s.name));
        p.set("team", Json::number(int64_t(s.team)));
        p.set("alive", Json::fromBool(s.alive));
        p.set("passive", Json::fromBool(s.passive));
        p.set("won", Json::fromBool(result_ > 0 && s.team == result_));
        p.set("commands", Json::number(int64_t(s.commands)));
        p.set("events", Json::number(int64_t(s.events)));
        p.set("objectsPeak", Json::number(int64_t(s.objectsPeak)));
        p.set("objectsFinal", Json::number(int64_t(s.objectsFinal)));
        if (!s.counters.empty()) {
            Json c = Json::object();
            for (auto& [k, v] : s.counters) c.set(k, Json::number(v));
            p.set("counters", c);
        }
        ps.push(p);
    }
    r.set("players", ps);
    Json inc = Json::array();
    for (auto& i : incidents_) {
        Json j = Json::object();
        j.set("kind", Json::string(incidentKindName(i.kind)));
        j.set("failure", Json::fromBool(incidentIsFailure(i.kind)));
        j.set("tick", Json::number(int64_t(i.tick)));
        j.set("second", Json::number(double(i.tick) / tickRate_, 1));
        if (i.player) j.set("player", Json::number(int64_t(i.player)));
        if (i.entity) j.set("entity", Json::number(int64_t(i.entity)));
        if (i.count > 1) j.set("count", Json::number(int64_t(i.count)));
        if (i.repeats > 1) j.set("repeats", Json::number(int64_t(i.repeats)));
        if (i.hasPos) { Json p = Json::array(); p.push(Json::number(i.x, 2)); p.push(Json::number(i.z, 2)); j.set("pos", p); }
        if (i.hasGoal) { Json g = Json::array(); g.push(Json::number(i.goalX, 2)); g.push(Json::number(i.goalZ, 2)); j.set("goal", g); }
        j.set("detail", Json::string(i.detail));
        if (i.frame >= 0 && size_t(i.frame) < frames_.size()) j.set("frame", Json::string(framePrefix + frames_[size_t(i.frame)].label + ".png"));
        inc.push(j);
    }
    r.set("incidents", inc);
    if (dropped_) r.set("droppedIncidents", Json::number(int64_t(dropped_)));
    Json fr = Json::array();
    for (auto& f : frames_) {
        Json j = Json::object();
        j.set("label", Json::string(f.label));
        j.set("tick", Json::number(int64_t(f.tick)));
        j.set("path", Json::string(framePrefix + f.label + ".png"));
        fr.push(j);
    }
    r.set("frames", fr);
    return r;
}

} // namespace nemi::playtest
