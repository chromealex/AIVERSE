#include "GameGroundFx.h"
#include "../../render/NativeMeshBatch.h"
#include "../../render/SunShadowCasterPages.h"
#include "../../data/JsonCompose.h"
#include "engine/render/shaders/generated/ground_marks.h"
#include "GameView.h"
#include "../../game/GameCore.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include <utility>

namespace nemi::game {

using namespace render;

namespace {
constexpr int kChunk = fledge::kMarkPiece;
constexpr float kLaneY = 0.075f, kLowest = -1.0f;

struct GU0 { float color[4]; float params[4]; float params2[4]; float rect[4]; };

float num(const Json& j, const char* k, float def) { const Json& v = j[k]; return v.isNumber() ? float(v.fx().toDouble()) : def; }
bool col(const Json& c, float3& out) {
    if (c.isArray() && c.size() >= 3) { out = {float(c[0].fx().toDouble()), float(c[1].fx().toDouble()), float(c[2].fx().toDouble())}; return true; }
    if (c.isString()) {
        std::string s = c.str();
        if (s.size() == 7 && s[0] == '#') {
            unsigned v = unsigned(std::strtoul(s.c_str() + 1, nullptr, 16));
            out = {float((v >> 16) & 255) / 255.0f, float((v >> 8) & 255) / 255.0f, float(v & 255) / 255.0f};
            return true;
        }
    }
    return false;
}
void colKey(const Json& j, const char* k, float3& out) { col(j[k], out); }

// The ground under the marks of one piece.
struct Ground {
    const GameView& view;
    const MapGrid& grid;
    operator fledge::MarkGround() const {
        return {[](void* of, float x, float z) { const auto& g = *static_cast<const Ground*>(of); return g.view.heightAt(g.grid, x, z); }, const_cast<Ground*>(this)};
    }
    fledge::MarkMap map() const { return {grid.w, grid.h, *this}; }
};
static_assert(sizeof(fledge::MarkVertex) == sizeof(MeshVertex) && offsetof(fledge::MarkVertex, rgba) == offsetof(MeshVertex, rgba));
std::span<const MeshVertex> pointsOf(const fledge::MarkMesh& m) { return {reinterpret_cast<const MeshVertex*>(m.points.data()), m.points.size()}; }
} // namespace

// ------------------------------------------------------------------ setup

void GameGroundFx::init(gfx::Device& dev, const Rules& rules, const FileReader& read, const std::string& contentBase) {
    checkGpuDevice(dev);
    if(dev_ && dev_!=&dev)
        throw std::logic_error("GameGroundFx: GPU device owner mismatch");
    // Build a complete replacement on a private, never-submitted owner.
    // This preserves the live overlay/terrain state if shader, pipeline,
    // white fallback or optional texture decoding/allocation throws.
    auto staged=std::make_unique<GameGroundFx>();
    try {
        staged->initUnpublished(dev,rules,read,contentBase);
        if(dev_ && !dev.waitForResourceIdle())
            throw std::runtime_error("GameGroundFx: reload GPU idle barrier failed");
        if(dev_)shutdown(dev);
    } catch(...) {
        // The staging GPU kit was NEVER published or submitted. Its handles
        // must be destroyed directly, not through shutdown(), which requires
        // an idle proof intended for resources used by prior render passes.
        // In particular, failed reload when the OLD owner is still busy must
        // not leak the newly allocated procedural material textures.
        const auto original=std::current_exception();
        if(staged->dev_) {
            if(staged->pipe_.valid())
                try {dev.destroyPipeline(staged->pipe_);}catch(...) {}
            if(staged->shader_.valid())
                try {dev.destroyShader(staged->shader_);}catch(...) {}
            if(staged->white_.valid())
                try {dev.destroyTexture(staged->white_);}catch(...) {}
            try {staged->textures_.shutdown();}catch(...) {}
            staged->pipe_={};staged->shader_={};staged->white_={};
            staged->cobbleTexture_={};staged->dirtTexture_={};
            staged->dev_=nullptr;
        }
        std::rethrow_exception(original);
    }
    // No GPU allocation after this point. Swap the prepared kit, look and
    // refs into the live owner; all previous mesh state has been shut down.
    dev_=&dev;
    rules_=&rules;
    ++publicationRevision_;
    base_.swap(staged->base_);
    textures_.swap(staged->textures_);
    using std::swap;
    swap(terr_,staged->terr_);
    swap(dig_,staged->dig_);
    swap(lane_,staged->lane_);
    swap(road_,staged->road_);
    swap(conc_,staged->conc_);
    shader_=std::exchange(staged->shader_,{});
    pipe_=std::exchange(staged->pipe_,{});
    white_=std::exchange(staged->white_,{});
    cobbleTexture_=staged->cobbleTexture_;
    dirtTexture_=staged->dirtTexture_;
    useT_=staged->useT_; useD_=staged->useD_;
    useR_=staged->useR_; useC_=staged->useC_;
    invalid_=true;
    staged->dev_=nullptr;
}

void GameGroundFx::initUnpublished(gfx::Device& dev, const Rules& rules, const FileReader& read, const std::string& contentBase) {
    dev_ = &dev;
    rules_ = &rules;
    base_ = contentBase;
    textures_.init(dev);
    terr_ = {}; dig_ = {}; lane_ = {}; road_ = {};
    // defaults per diggable kind: no yield = plain rock, a yield = gold vein, infinite yield = gem seam
    for (const DiggableDef& d : rules.diggables) {
        DigKind k;
        k.rock = {0.40f, 0.35f, 0.30f};
        if (d.yields.empty()) k.style = 0;
        else if (d.infinite) { k.style = 2; k.vein = {0.35f, 0.85f, 0.95f}; k.glow = 0.55f; }
        else { k.style = 1; k.vein = {0.98f, 0.76f, 0.22f}; k.glow = 0.25f; }
        dig_.kinds.push_back(k);
    }
    // the visual `terrain` block: rules file first, game.json overrides per key
    if (read) {
        std::string text, rulesPath = "rules.json";
        Json game;
        try { if (read("game.json", text)) { game = Json::parse(text); rulesPath = game.getStr("rules", "rules.json"); } } catch (...) {}
        try { parseLook(readComposedJson(rulesPath, [&](const std::string& p, std::string& o) { return read(p, o); })["terrain"]); } catch (...) {}
        if (game.isObject()) parseLook(game["terrain"]);
    }
    useT_ = rules.territory.enabled || !rules.rooms.empty();
    useD_ = !rules.diggables.empty();
    useR_ = rules.roadNetwork.enabled; // or a map with '+' cells (resetGrid)
    useC_ = rules.foundation.enabled;
    loadTex(terr_.tex); loadTex(lane_.tex); loadTex(road_.tex); loadTex(conc_.tex);

    gfx::ShaderDesc sd;
    sd.glslVertex = render::ground_marks::kVertex; sd.glslFragment = render::ground_marks::kFragment; sd.msl = render::ground_marks::kMetal;
    sd.uniformSlots = 3; sd.textureSlots = 3; sd.label = "groundfx";
    shader_ = dev.createShader(sd);
    if (shader_.valid()) {
        gfx::PipelineDesc p;
        p.shader = shader_;
        p.attrs[0] = {0, gfx::VertexFormat::Float3, 0};
        p.attrs[1] = {1, gfx::VertexFormat::Float3, 12};
        p.attrs[2] = {2, gfx::VertexFormat::UByte4N, 24};
        p.attrCount = 3; p.stride = sizeof(MeshVertex);
        p.indexType = gfx::IndexType::UInt32;
        p.cull = gfx::CullMode::None;
        p.blend = gfx::BlendMode::Alpha;
        p.depthWrite = false;
        p.depthBiasConstant = -1.0f; p.depthBiasSlope = -1.0f;   // decals win the depth test against the ground
        p.label = "groundfx";
        pipe_ = dev.createPipeline(p);
    }
    if (!pipe_.valid())
        throw std::runtime_error("GameGroundFx: pipeline creation failed");
    const uint32_t w = 0xffffffffu;
    gfx::TextureDesc td; td.width = 1; td.height = 1; td.data = &w; td.label = "groundfx white";
    white_ = dev.createTexture(td);
    if(!white_.valid())
        throw std::runtime_error("GameGroundFx: white texture allocation failed");
    // Once-per-kit procedural textures. drawPrepared() must never create a
    // new GPU texture after the multi-owner presentation transaction commits.
    cobbleTexture_=textures_.addGenerated(
        "builtin:groundfx-cobble",64,64,fledge::marksGrain(64,true),false);
    dirtTexture_=textures_.addGenerated(
        "builtin:groundfx-dirt",32,32,fledge::marksGrain(32,false),false);
    if(!cobbleTexture_.valid() || !dirtTexture_.valid())
        throw std::runtime_error("GameGroundFx: generated material texture allocation failed");
    invalid_ = true;
}

void GameGroundFx::loadTex(Tex& t) {
    t.ref = {};
    if (!t.path.empty()) t.ref = textures_.resolve(t.path, false, base_);
}

void GameGroundFx::parseLook(const Json& t) {
    if (!t.isObject()) return;
    if (const Json& j = t["territory"]; !j.isNull()) {
        if (!j.isObject()) terr_.on = j.boolean(true);
        else {
            terr_.on = j.getBool("enabled", true);
            terr_.fill = num(j, "fill", terr_.fill);
            terr_.border = num(j, "border", terr_.border);
            terr_.glow = num(j, "glow", terr_.glow);
            terr_.pulse = j.getBool("pulse", terr_.pulse);
            terr_.smooth = j.getBool("smooth", terr_.smooth);
            terr_.transition = std::clamp(num(j, "transition", terr_.transition), 0.0f, 2.0f);
            terr_.lift = std::clamp(num(j, "lift", terr_.lift), 0.0f, 2.0f);
            terr_.roomFill = num(j, "roomFill", terr_.roomFill);
            if (const Json& c = j["colors"]; c.isArray()) {
                terr_.colors.clear();
                for (auto& e : c.items()) { float3 v{-1, -1, -1}; col(e, v); terr_.colors.push_back(v); }
            }
            for (auto& [id, c] : j["rooms"].members()) { float3 v; if (col(c, v)) terr_.rooms[id] = v; }
            terr_.tex.path = j.getStr("texture", terr_.tex.path);
            terr_.tex.scale = num(j, "textureScale", terr_.tex.scale);
            terr_.tex.strength = num(j, "textureStrength", terr_.tex.strength);
        }
    }
    if (const Json& j = t["dig"]; !j.isNull()) {
        if (!j.isObject()) dig_.on = j.boolean(true);
        else {
            dig_.on = j.getBool("enabled", true);
            dig_.height = std::clamp(num(j, "height", dig_.height), 0.2f, 1.25f);
            dig_.progress = j.getBool("progress", dig_.progress);
            colKey(j, "mark", dig_.mark);
            for (auto& [key, k] : j["kinds"].members()) {
                int i = key.size() == 1 && rules_ ? rules_->findDiggable(key[0]) : -1;
                if (i < 0 || size_t(i) >= dig_.kinds.size() || !k.isObject()) continue;
                DigKind& d = dig_.kinds[size_t(i)];
                colKey(k, "rock", d.rock);
                colKey(k, "vein", d.vein);
                std::string st = k.getStr("style");
                if (st == "plain") d.style = 0; else if (st == "vein") d.style = 1; else if (st == "gem") d.style = 2;
                d.glow = num(k, "glow", d.glow);
            }
        }
    }
    auto texKeys = [](const Json& j, Tex& x) {
        x.path = j.getStr("texture", x.path);
        x.scale = std::max(0.05f, num(j, "textureScale", x.scale));
        x.strength = num(j, "textureStrength", x.strength);
    };
    if (const Json& j = t["lanes"]; !j.isNull()) {
        if (!j.isObject()) lane_.on = j.boolean(true);
        else {
            lane_.on = j.getBool("enabled", true);
            colKey(j, "color", lane_.color); colKey(j, "edge", lane_.edge);
            lane_.alpha = num(j, "alpha", lane_.alpha);
            lane_.width = num(j, "width", lane_.width);
            lane_.sideLanes = j.getBool("sideLanes", lane_.sideLanes);
            lane_.all = j.getBool("all", lane_.all);
            texKeys(j, lane_.tex);
        }
    }
    if (const Json& j = t["roads"]; !j.isNull()) {
        if (!j.isObject()) road_.on = j.boolean(true);
        else {
            road_.on = j.getBool("enabled", true);
            colKey(j, "color", road_.color); colKey(j, "edge", road_.edge);
            road_.width = std::clamp(num(j, "width", road_.width), 0.2f, 1.0f);
            road_.alpha = num(j, "alpha", road_.alpha);
            road_.cobbles = j.getBool("cobbles", road_.cobbles);
            texKeys(j, road_.tex);
        }
    }
    if (const Json& j = t["concrete"]; !j.isNull()) {
        if (!j.isObject()) conc_.on = j.boolean(true);
        else {
            conc_.on = j.getBool("enabled", true);
            colKey(j, "color", conc_.color); colKey(j, "seam", conc_.seam);
            conc_.alpha = num(j, "alpha", conc_.alpha);
            texKeys(j, conc_.tex);
        }
    }
}

void GameGroundFx::freeMesh(Mesh& m) {
    if(!dev_)return;
    // A staging clone holds shallow BORROWED references to published meshes.
    // Clearing its slots must never retire those live GPU allocations.
    if(stagingJournal_) {m=Mesh{};return;}
    retiredMeshes_.retireBuffer(*dev_,m.vb);
    retiredMeshes_.retireBuffer(*dev_,m.ib);
    m=Mesh{};
}

void GameGroundFx::setMesh(Mesh& m, const fledge::MarkMesh& mesh) {
    if(!dev_)throw std::logic_error("GameGroundFx mesh: unbound GPU device");
    // A multi-layer/chunk draw transaction prepares every replacement before
    // publishing any of them. Outside a batch retain the legacy single-mesh
    // transactional path for compatibility with other GroundFX owners.
    if(activeMeshBatch_) {
        if(stagingJournal_) {
            // The clone owns NO published buffers. The GPU batch writes new
            // resources into a private empty slot; commit later retires the
            // matching live slot using its explicit changed-slot journal.
            if(std::find(stagingJournal_->begin(),stagingJournal_->end(),&m)==
               stagingJournal_->end())
                stagingJournal_->push_back(&m);
            m=Mesh{};
        }
        activeMeshBatch_->stage(m,pointsOf(mesh),mesh.corners);
        return;
    }
    const Mesh replacement=mesh.corners.empty()?Mesh{}:uploadMesh(*dev_,pointsOf(mesh),mesh.corners);
    freeMesh(m);
    m=replacement;
}

bool GameGroundFx::shutdownAfterGpuIdle(gfx::Device& dev) {
    checkGpuDevice(dev);
    if(!dev_)return true;
    if(dev_!=&dev)
        throw std::logic_error("GameGroundFx shutdown: GPU device owner mismatch");
    if(!dev.waitForResourceIdle())return false;
    shutdown(dev);
    return true;
}

void GameGroundFx::shutdown(gfx::Device& dev) {
    checkGpuDevice(dev);
    if(!dev_)return;
    if(dev_!=&dev)
        throw std::logic_error("GameGroundFx shutdown: GPU device owner mismatch");
    for (Chunk& c : chunks_)
        for (Mesh* m : {&c.fill, &c.border, &c.rock, &c.veins, &c.gems, &c.marks, &c.road, &c.concrete}) freeMesh(*m);
    chunks_.clear();
    freeMesh(lanes_);
    // Mesh retirement is ordered by actual RHI completion tokens, not frame
    // age. Shutdown requires explicit full-device completion proof before
    // destruction of any GPU pipeline, shader or texture.
    if(!retiredMeshes_.completeForShutdown(dev))
        throw std::runtime_error("GameGroundFx shutdown: GPU mesh retirement could not reach idle");
    if (pipe_.valid()) dev.destroyPipeline(pipe_);
    if (shader_.valid()) dev.destroyShader(shader_);
    if (white_.valid()) dev.destroyTexture(white_);
    pipe_ = {}; shader_ = {}; white_ = {};
    cobbleTexture_={}; dirtTexture_={};
    textures_.shutdown();
    dev_ = nullptr;
    invalid_ = true;
    sunVsmReceipt_.reset();
    ++publicationRevision_;
}

float3 GameGroundFx::ownerColor(int slot) const {
    if (slot >= 1 && size_t(slot - 1) < terr_.colors.size() && terr_.colors[size_t(slot - 1)].x >= 0) return terr_.colors[size_t(slot - 1)];
    float4 c = GameView::playerColor(slot);
    return {c.x, c.y, c.z};
}

// ------------------------------------------------------------------ change tracking

fledge::MarkSeen GameGroundFx::seen() { return {memT_, memD_, memM_, memR_, memC_, memW_, memRoom_}; }

fledge::ViewArea GameGroundFx::pieceOf(size_t chunk) const {
    const int x = int(chunk) % chunksX_ * kChunk, y = int(chunk) / chunksX_ * kChunk;
    return {x, y, std::min(gridW_, x + kChunk), std::min(gridH_, y + kChunk)};
}

fledge::MarkColours GameGroundFx::ownerColours() const {
    fledge::MarkColours out;
    for (size_t i = 0; i < out.size(); ++i) out[i] = ownerColor(int(i));
    return out;
}

void GameGroundFx::resetGrid(const MapGrid& g) {
    for (Chunk& c : chunks_)
        for (Mesh* m : {&c.fill, &c.border, &c.rock, &c.veins, &c.gems, &c.marks, &c.road, &c.concrete}) freeMesh(*m);
    gridW_ = g.w; gridH_ = g.h;
    chunksX_ = (g.w + kChunk - 1) / kChunk; chunksY_ = (g.h + kChunk - 1) / kChunk;
    chunks_.assign(size_t(chunksX_ * chunksY_), Chunk{});
    const size_t n = size_t(g.w * g.h);
    // terrain (rock, roads) is known from the start like the map itself; territory and rooms are learned by seeing them
    memT_.assign(n, 0); memRoom_.assign(n, -1); memM_.assign(n, 0);
    territoryBlend_.clear(); territoryTime_ = -1;
    memD_.assign(n, 0); memR_.assign(n, 0); memC_.assign(n, 0); memW_.assign(n, 0);
    const fledge::MarkStart start = fledge::marksLearn(g.flags, g.dig, g.level, seen());
    useR_ = (rules_ && rules_->roadNetwork.enabled) || start.roads;
    top_ = float(start.highest) * (rules_ ? float(rules_->levelHeight.toDouble()) : 1.5f) + 3.0f;
    again_.assign(chunks_.size(), fledge::kMarkAll);
    marked_.clear();
    laneCount_ = ~size_t(0);
    invalid_ = false;
    nextScan_ = -1;
}

void GameGroundFx::scan(const MapGrid& g, const std::vector<uint8_t>* vision, uint8_t viewer) {
    const uint8_t bit = viewer >= 1 && viewer <= 8 ? uint8_t(1u << (viewer - 1)) : 0xff;
    marked_ = fledge::marksScan(g.w, g.h, {g.flags, g.territory, g.dig, g.digMark, g.foundation, g.wall, g.room}, vision ? std::span<const uint8_t>(*vision) : std::span<const uint8_t>{},
                                seen(), bit, useT_, useC_, again_);
}

// ------------------------------------------------------------------ territory

void GameGroundFx::animateTerritory(double time) {
    const bool initial = territoryTime_ < 0;
    const float dt = initial ? 0.0f : float(std::clamp(time - territoryTime_, 0.0, 0.1));
    territoryTime_ = time;
    const auto found = fledge::marksOwners(memT_);
    for (int owner = 1; owner < int(found.size()); ++owner)
        if (found[size_t(owner)] && !territoryBlend_.count(owner)) territoryBlend_[owner].assign(memT_.size(), 0.0f);
    const float step = terr_.transition <= 0 ? 1.0f : dt / terr_.transition;
    for (auto& [owner, values] : territoryBlend_) fledge::marksChange(gridW_, gridH_, memT_, memD_, owner, values, step, initial, again_);
}

void GameGroundFx::buildTerritory(size_t chunk, const MapGrid& g, const GameView& v) {
    const Ground ground{v, g};
    const fledge::MarkLandLook look{terr_.fill, terr_.border, terr_.roomFill, terr_.lift, hi_};
    fledge::MarkLand land;
    if (terr_.smooth) {
        std::vector<fledge::MarkShare> owners;
        for (const auto& [owner, values] : territoryBlend_) owners.push_back({ownerColor(owner), values});
        land = fledge::marksRoundLand(ground.map(), owners, look, pieceOf(chunk));
    } else {
        std::vector<float3> floors;
        if (rules_)
            for (const auto& r : rules_->rooms) {
                const auto it = terr_.rooms.find(r.id);
                floors.push_back(it != terr_.rooms.end() ? it->second : float3{-1, -1, -1});
            }
        land = fledge::marksLand(ground.map(), memT_, memD_, memRoom_, look, ownerColours(), floors, pieceOf(chunk));
    }
    setMesh(chunks_[chunk].fill, land.fill);
    setMesh(chunks_[chunk].border, land.border);
    again_[chunk] &= uint8_t(~fledge::kMarkLand);
}

// ------------------------------------------------------------------ diggable rock

void GameGroundFx::buildDig(size_t chunk, const MapGrid& g, const GameView& v) {
    const Ground ground{v, g};
    std::vector<fledge::MarkRockLook> kinds;
    for (const DigKind& k : dig_.kinds) kinds.push_back({k.rock, k.vein, fledge::MarkRock(k.style)});
    Chunk& c = chunks_[chunk];
    const fledge::MarkRocks rocks = fledge::marksRock(ground.map(), kinds, memD_, memW_, ownerColours(), dig_.height, hi_, pieceOf(chunk));
    setMesh(c.rock, rocks.rock);
    setMesh(c.veins, rocks.veins);
    setMesh(c.gems, rocks.gems);
    c.sunVsmRockGeneration=nextSunVsmGroundMeshGeneration();
    again_[chunk] &= uint8_t(~fledge::kMarkRock);
}

void GameGroundFx::drawProgress(Renderer3D& r, const MapGrid& g, const GameView& v, const std::vector<uint8_t>* vision) {
    if (!dig_.progress || !rules_ || marked_.empty()) return;
    const Ground ground{v, g};
    std::vector<Real> hard;
    for (const DiggableDef& d : rules_->diggables) hard.push_back(d.hardness);
    const fledge::MarkMesh bars = fledge::marksProgress(ground.map(), marked_, memD_, g.dig, vision ? std::span<const uint8_t>(*vision) : std::span<const uint8_t>{}, g.digHp, hard, dig_.mark, dig_.height);
    for (size_t i = 0; i < bars.points.size(); i += 4) {
        const fledge::MarkVertex* p = &bars.points[i];
        r.triangle(p[0].pos, p[1].pos, p[2].pos, p->rgba);
        r.triangle(p[0].pos, p[2].pos, p[3].pos, p->rgba);
    }
}

// All overlays of a chunk that have changed.
void GameGroundFx::buildPiece(size_t chunk, const MapGrid& g, const GameView& v) {
    const Ground ground{v, g};
    const fledge::ViewArea area = pieceOf(chunk);
    Chunk& c = chunks_[chunk];
    const auto again = [&](bool on, fledge::MarkAgain what) { return on && (again_[chunk] & what); };
    if (again(useT_ && terr_.on, fledge::kMarkLand)) buildTerritory(chunk, g, v);
    if (again(useD_ && dig_.on, fledge::kMarkRock)) buildDig(chunk, g, v);
    if (again(useD_ && dig_.on, fledge::kMarkWanted)) {
        setMesh(c.marks, fledge::marksWanted(ground.map(), memD_, memM_, dig_.mark, dig_.height, area));
        again_[chunk] &= uint8_t(~fledge::kMarkWanted);
    }
    if (again(useR_ && road_.on, fledge::kMarkRoads)) {
        setMesh(c.road, fledge::marksRoads(ground.map(), memR_, {road_.color, road_.edge, road_.width, road_.alpha, hi_}, area));
        again_[chunk] &= uint8_t(~fledge::kMarkRoads);
    }
    if (again(useC_ && conc_.on, fledge::kMarkSlabs)) {
        setMesh(c.concrete, fledge::marksConcrete(ground.map(), memC_, {conc_.color, conc_.seam, 0, conc_.alpha, hi_}, area));
        again_[chunk] &= uint8_t(~fledge::kMarkSlabs);
    }
}

// ------------------------------------------------------------------ lanes (MW2) and map roads between buildings

void GameGroundFx::buildLanes(const GameScene& s, const GameView& v, const MapGrid& g) {
    const Ground ground{v, g};
    std::vector<fledge::MarkPath> rows;
    std::vector<float3> places, ends;
    std::vector<fledge::MarkBlock> blocks;
    for (const SceneObject& o : s.objects)
        if (o.garrison >= 0 && rules_ && o.type < rules_->types.size()) {
            const UnitType& t = rules_->types[o.type];
            blocks.push_back({int64_t(o.entity.packed()), {o.pos.x, 0, o.pos.z}, std::max(0.8f, float(std::max(t.footprintW, t.footprintH)) * 0.5f)});
        }
    if (s.lanes)
        for (const Lane& l : *s.lanes) {
            rows.push_back({int64_t(l.a.packed()), int64_t(l.b.packed()), int32_t(places.size()), int32_t(l.points.size()), l.offset});
            for (const Vec3& p : l.points) places.push_back({float(p.x.toDouble()), 0, float(p.z.toDouble())});
        }
    for (const auto& [a, b] : s.roads) { ends.push_back(a); ends.push_back(b); }
    const LaneRules lr = rules_ ? rules_->lanes : LaneRules{};
    const float apart = float(lr.spacing.toDouble());
    const fledge::MarkPathLook look{lane_.color, lane_.edge, lane_.alpha, lane_.width, float(lr.left + lr.right) * apart * 0.6f + 0.6f,
                                    (float(lr.right) - float(lr.left)) * 0.5f * apart, hi_ && lane_.sideLanes, lane_.all};
    setMesh(lanes_, fledge::marksPaths(ground, kLaneY, {rows, places, blocks, ends}, look));
}

// ------------------------------------------------------------------ frame


class GameGroundFx::PreparedFrame final {
    friend class GameGroundFx;
public:
    PreparedFrame()=default;
    PreparedFrame(const PreparedFrame&)=delete;
    PreparedFrame& operator=(const PreparedFrame&)=delete;
    ~PreparedFrame() noexcept {
        if(committed_ || !device_)return;
        // Private GPU handles are owned solely by the prepared frame. Original
        // published handles copied into staged_ are BORROWED and untouched.
        for(Mesh* mesh:journal_) {
            if(mesh->vb.valid())try {device_->destroyBuffer(mesh->vb);}catch(...) {}
            if(mesh->ib.valid())try {device_->destroyBuffer(mesh->ib);}catch(...) {}
            *mesh=Mesh{};
        }
    }
private:
    GameGroundFx* owner_=nullptr;
    gfx::Device* device_=nullptr;
    uint64_t revision_=0;
    bool committed_=false, fullReset_=false, changedLane_=false;
    std::unique_ptr<GameGroundFx> staged_;
    std::vector<Mesh*> journal_;
    std::vector<std::pair<size_t,uint8_t>> changedChunks_;
};

std::shared_ptr<GameGroundFx::PreparedFrame> GameGroundFx::prepareMapReset(
        const MapGrid& grid,bool forceSameSize) {
    if(!dev_ || !rules_ || grid.w<=0 || grid.h<=0)
        return {};
    checkGpuDevice(*dev_);
    // Rebuilding the same map is handled by the ordinary frame's sparse
    // geometry journal. Avoid retiring all chunks for an unchanged grid.
    const bool sameMap=mapMatches(grid.w,grid.h);
    if(sameMap && !forceSameSize)return {};
    auto candidate=std::make_shared<PreparedFrame>();
    candidate->owner_=this;
    candidate->device_=dev_;
    candidate->revision_=publicationRevision_;
    candidate->fullReset_=true;
    candidate->changedLane_=true;
    candidate->staged_=std::make_unique<GameGroundFx>();
    GameGroundFx& next=*candidate->staged_;
    next.dev_=dev_;
    next.rules_=rules_;
    next.useT_=useT_;
    next.useD_=useD_;
    next.useR_=useR_;
    next.useC_=useC_;
    next.hi_=hi_;
    next.terr_=terr_;next.dig_=dig_;
    next.lane_=lane_;next.road_=road_;next.conc_=conc_;
    next.viewer_=viewer_;
    // This clone owns no mesh, material kit, or texture. resetGrid only
    // prepares CPU cells/chunks, so an aborted candidate cannot retire or
    // destroy old published GPU handles.
    next.invalid_=true;
    next.resetGrid(grid);
    if(sameMap) {
        // Preserve knowledge learned by the viewer across an editor
        // height/detail sculpt. Only geometry is replaced; ownership,
        // room, dig and mark visibility memory must not be erased.
        next.memT_=memT_;next.memD_=memD_;
        next.memR_=memR_;next.memM_=memM_;
        next.memC_=memC_;next.memW_=memW_;
        next.memRoom_=memRoom_;
        next.marked_=marked_;
        next.territoryBlend_=territoryBlend_;
        next.territoryTime_=territoryTime_;
        next.viewer_=viewer_;
        next.nextScan_=-1; // rescan edits before first primary submission
    }
    next.geomDirty_=true;
    next.lanes_={}; // a lane built for the old map is never replayed
    return candidate;
}

std::shared_ptr<GameGroundFx::PreparedFrame> GameGroundFx::prepareFrame(
        Renderer3D& r,const GameScene& s,double time,
        const std::vector<uint8_t>* vision,const MapGrid& g,const GameView& v) {
    if(dev_)checkGpuDevice(*dev_);
    if(!dev_ || !rules_ || g.w<=0 || g.h<=0)return {};
    auto prepared=std::make_shared<PreparedFrame>();
    prepared->owner_=this;
    prepared->device_=dev_;
    prepared->revision_=publicationRevision_;
    prepared->staged_=std::make_unique<GameGroundFx>();
    GameGroundFx& next=*prepared->staged_;
    // Clone ONLY CPU mutable frame state and borrowed mesh handles. Shader,
    // pipeline and TextureCache remain owned by this published view. The
    // staging instance is never submitted and never calls shutdown().
    next.dev_=dev_;
    next.rules_=rules_;
    next.terr_=terr_;
    next.dig_=dig_;
    next.lane_=lane_;
    next.road_=road_;
    next.conc_=conc_;
    next.useT_=useT_;next.useD_=useD_;next.useR_=useR_;next.useC_=useC_;
    next.hi_=hi_;next.invalid_=invalid_;next.geomDirty_=geomDirty_;
    next.gridW_=gridW_;next.gridH_=gridH_;
    next.chunksX_=chunksX_;next.chunksY_=chunksY_;
    next.nextScan_=nextScan_;next.viewer_=viewer_;
    next.memT_=memT_;next.memD_=memD_;next.memR_=memR_;
    next.memM_=memM_;next.memC_=memC_;next.memW_=memW_;
    next.memRoom_=memRoom_;
    next.marked_=marked_;
    next.chunks_=chunks_;next.visible_=visible_;
    next.again_=again_;next.top_=top_;
    next.laneSig_=laneSig_;next.laneCount_=laneCount_;
    next.lanes_=lanes_;next.time_=time_;
    next.territoryBlend_=territoryBlend_;
    next.territoryTime_=territoryTime_;
    return prepareSceneIntoCandidate(
        std::move(prepared),r,s,time,vision,g,v);
}

std::shared_ptr<GameGroundFx::PreparedFrame> GameGroundFx::prepareMapSceneFrame(
        Renderer3D& r,const GameScene& s,double time,
        const std::vector<uint8_t>* vision,const MapGrid& g,
        const GameView& v,bool forceSameSize) {
    // Map preparation returns a private geometry-free clone. Fill THIS
    // candidate in place, instead of committing/resetting then rebuilding.
    auto candidate=prepareMapReset(g,forceSameSize);
    if(!candidate)return {};
    return prepareSceneIntoCandidate(
        std::move(candidate),r,s,time,vision,g,v);
}

std::shared_ptr<GameGroundFx::PreparedFrame> GameGroundFx::prepareSceneIntoCandidate(
        std::shared_ptr<PreparedFrame> prepared,
        Renderer3D& r,const GameScene& s,double time,
        const std::vector<uint8_t>* vision,const MapGrid& g,
        const GameView& v) {
    if(!prepared || prepared->owner_!=this ||
       prepared->device_!=dev_ ||
       prepared->revision_!=publicationRevision_ ||
       !prepared->staged_)
        throw std::logic_error("GameGroundFx: stale scene-map candidate");
    GameGroundFx& next=*prepared->staged_;
    next.stagingJournal_=&prepared->journal_;
    prepared->fullReset_=prepared->fullReset_ ||
        next.invalid_ || g.w!=next.gridW_ ||
        g.h!=next.gridH_ || s.viewer!=next.viewer_;
    next.time_=float(std::fmod(time,1000.0));
    bool highQuality=r.materialQuality()!=MaterialQuality::Low;
    if(const char* q=std::getenv("NEMI_GROUNDFX"))
        highQuality=std::string(q)!="low";
    if(highQuality!=next.hi_){next.hi_=highQuality;next.invalid_=true;}
    prepared->fullReset_=prepared->fullReset_ || next.invalid_;
    if(next.invalid_ || g.w!=next.gridW_ || g.h!=next.gridH_ ||
       s.viewer!=next.viewer_) {
        next.viewer_=s.viewer;
        next.resetGrid(g);
    }
    if(next.geomDirty_) {
        next.geomDirty_=false;
        next.again_.assign(next.chunks_.size(),fledge::kMarkAll);
        next.laneCount_=~size_t(0);
    }
    const bool completeGround=v.geometryGroundBenchmark()&&(!vision||vision->empty());
    if((next.useT_ || next.useD_ || next.useR_ || next.useC_) &&
       (completeGround||time>=next.nextScan_ || next.nextScan_<0)) {
        next.scan(g,vision,next.viewer_);
        next.nextScan_=time+(next.terr_.smooth?0.05:0.2);
    }
    if(next.useT_ && next.terr_.on && next.terr_.smooth)
        next.animateTerritory(time);

    // Prepare a bounded GPU batch in a completely private owner. The old
    // Mesh handles are *not* retired by NativeMeshBatch::publish because each
    // staged slot is set to empty BEFORE it is staged.
    constexpr size_t kBatchChunkLimit=16;
    constexpr size_t kBatchBytes=128ull*1024ull*1024ull;
    NativeMeshBatch batch(*dev_,next.retiredMeshes_);
    next.activeMeshBatch_=&batch;
    try {
        if(next.lane_.on) {
            uint32_t sig=s.lanes?s.laneSignature:0u;
            size_t count=(s.lanes?s.lanes->size():0)*131+s.roads.size();
            for(auto& [a,b]:s.roads)
                sig=sig*31u+uint32_t(int(a.x*4)*7+int(a.z*4)*13+
                                      int(b.x*4)*17+int(b.z*4)*19);
            if(sig!=next.laneSig_ || count!=next.laneCount_) {
                next.buildLanes(s,v,g);
                next.laneSig_=sig;
                next.laneCount_=count;
            }
        }
        next.visible_=fledge::marksInView(next.gridW_,next.gridH_,
            std::span<const float,16>(&r.viewProj().m[0],16),kLowest,next.top_);
        const uint8_t shown=uint8_t((next.useT_ && next.terr_.on ? fledge::kMarkLand : 0)|
            (next.useD_ && next.dig_.on ? fledge::kMarkRock|fledge::kMarkWanted : 0)|
            (next.useR_ && next.road_.on ? fledge::kMarkRoads : 0)|
            (next.useC_ && next.conc_.on ? fledge::kMarkSlabs : 0));
        size_t builtChunks=0;
        for(const int index:next.visible_) {
            if(!(next.again_[size_t(index)]&shown))continue;
            if(builtChunks>=kBatchChunkLimit || batch.stagedBytes()>=kBatchBytes)break;
            next.buildPiece(size_t(index),g,v);
            ++builtChunks;
        }
        // Spend only remaining ordinary preparation budget on off-camera
        // dirty rock geometry. Visible colour priority stays unchanged.
        if(completeGround&&next.useD_&&next.dig_.on){
            for(int cy=0;cy<next.chunksY_&&builtChunks<kBatchChunkLimit;++cy)
                for(int cx=0;cx<next.chunksX_&&builtChunks<kBatchChunkLimit;++cx){
                    if(batch.stagedBytes()>=kBatchBytes)break;
                    const size_t index=size_t(cy*next.chunksX_+cx);
                    Chunk& c=next.chunks_[index];
                    if(!(next.again_[index]&fledge::kMarkRock))continue;
                    bool occupied=false;
                    for(int y=cy*kChunk;y<std::min(g.h,(cy+1)*kChunk);++y)
                        for(int x=cx*kChunk;x<std::min(g.w,(cx+1)*kChunk);++x)
                            occupied|=next.memD_[size_t(y)*size_t(g.w)+size_t(x)]!=0;
                    if(!occupied&&!c.rock.indexCount&&!c.veins.indexCount&&!c.gems.indexCount)continue;
                    next.buildDig(index,g,v);++builtChunks;
                }
        }
        next.activeMeshBatch_=nullptr;
        // Publish only into the PRIVATE staging clone. All public old buffers
        // are retired separately by commitFrame() after the shared cohort
        // successfully prepares.
        batch.publish();
    } catch(...) {
        next.activeMeshBatch_=nullptr;
        throw;
    }

    // Map reset must retire the previous lane mesh even when the new
    // scene contains no lanes. Never discard the map candidate's flag.
    prepared->changedLane_=prepared->changedLane_ ||
        std::find(prepared->journal_.begin(),
                  prepared->journal_.end(),&next.lanes_)!=
            prepared->journal_.end();
    // Build a compact no-allocation-at-commit slot journal; dense map chunks
    // not touched by this frame keep the same stable RHI handles.
    for(size_t i=0;i<next.chunks_.size();++i) {
        Chunk& c=next.chunks_[i];
        const std::array<Mesh*,8> slots={
            &c.fill,&c.border,&c.rock,&c.veins,&c.gems,&c.marks,&c.road,&c.concrete
        };
        for(uint8_t k=0;k<slots.size();++k)
            if(std::find(prepared->journal_.begin(),prepared->journal_.end(),
                         slots[k])!=prepared->journal_.end())
                prepared->changedChunks_.emplace_back(i,k);
    }
    return prepared;
}

void GameGroundFx::commitFrame(std::shared_ptr<PreparedFrame> frame) noexcept {
    if(!frame || frame->committed_)return;
    if(frame->owner_!=this || frame->device_!=dev_ ||
       frame->revision_!=publicationRevision_ || !frame->staged_)
        std::terminate();
    GameGroundFx& next=*frame->staged_;
    const auto releaseSlots=[this](Chunk& c) noexcept {
        for(Mesh* m:{&c.fill,&c.border,&c.rock,&c.veins,&c.gems,
                     &c.marks,&c.road,&c.concrete})freeMesh(*m);
    };
    if(frame->fullReset_) {
        for(auto& c:chunks_)releaseSlots(c);
    }else{
        for(const auto& [index,slot]:frame->changedChunks_) {
            if(index>=chunks_.size())std::terminate();
            Chunk& c=chunks_[index];
            Mesh* slots[]={&c.fill,&c.border,&c.rock,&c.veins,&c.gems,
                           &c.marks,&c.road,&c.concrete};
            freeMesh(*slots[slot]);
        }
    }
    if(frame->changedLane_)freeMesh(lanes_);
    using std::swap;
    swap(chunks_,next.chunks_);
    swap(again_,next.again_);swap(top_,next.top_);
    swap(lanes_,next.lanes_);
    swap(territoryBlend_,next.territoryBlend_);
    swap(territoryTime_,next.territoryTime_);
    swap(memT_,next.memT_);swap(memD_,next.memD_);
    swap(memR_,next.memR_);swap(memM_,next.memM_);
    swap(memC_,next.memC_);swap(memW_,next.memW_);
    swap(memRoom_,next.memRoom_);
    swap(marked_,next.marked_);
    swap(visible_,next.visible_);
    swap(gridW_,next.gridW_);swap(gridH_,next.gridH_);
    swap(chunksX_,next.chunksX_);swap(chunksY_,next.chunksY_);
    swap(nextScan_,next.nextScan_);
    swap(viewer_,next.viewer_);
    swap(laneSig_,next.laneSig_);swap(laneCount_,next.laneCount_);
    swap(useR_,next.useR_);
    swap(hi_,next.hi_);swap(invalid_,next.invalid_);
    swap(geomDirty_,next.geomDirty_);
    swap(time_,next.time_);
    frame->committed_=true;
    ++publicationRevision_;
}

void GameGroundFx::draw(Renderer3D& r,const GameScene& s,double time,
                       const std::vector<uint8_t>* vision,
                       const MapGrid& g,const GameView& v) {
    auto pending=prepareFrame(r,s,time,vision,g,v);
    commitFrame(std::move(pending));
    drawPrepared(r,s,time,vision,g,v);
}

void GameGroundFx::drawCandidate(const std::shared_ptr<PreparedFrame>& frame,
        Renderer3D& r,const GameScene& s,double time,
        const std::vector<uint8_t>* vision,const MapGrid& g,const GameView& v) {
    if(!frame){drawPrepared(r,s,time,vision,g,v);return;}
    if(r.wantsSunVsmCasterSources())r.rejectSunVsmCasterSource();
    if(frame->owner_!=this || frame->revision_!=publicationRevision_ || frame->committed_)
        throw std::logic_error("GroundFX: stale candidate draw");
    auto& next=*frame->staged_;
    const auto exchange=[&]() noexcept {
    using std::swap;
    swap(chunks_,next.chunks_);
    swap(again_,next.again_);swap(top_,next.top_);
    swap(lanes_,next.lanes_);
    swap(territoryBlend_,next.territoryBlend_);
    swap(territoryTime_,next.territoryTime_);
    swap(memT_,next.memT_);swap(memD_,next.memD_);
    swap(memR_,next.memR_);swap(memM_,next.memM_);
    swap(memC_,next.memC_);swap(memW_,next.memW_);
    swap(memRoom_,next.memRoom_);
    swap(marked_,next.marked_);
    swap(visible_,next.visible_);
    swap(gridW_,next.gridW_);swap(gridH_,next.gridH_);
    swap(chunksX_,next.chunksX_);swap(chunksY_,next.chunksY_);
    swap(nextScan_,next.nextScan_);
    swap(viewer_,next.viewer_);
    swap(laneSig_,next.laneSig_);swap(laneCount_,next.laneCount_);
    swap(useR_,next.useR_);
    swap(hi_,next.hi_);swap(invalid_,next.invalid_);
    swap(geomDirty_,next.geomDirty_);
    swap(time_,next.time_);
    };
    exchange();
    try {drawPrepared(r,s,time,vision,g,v);}catch(...) {exchange();throw;}
    exchange();
}

struct GameGroundFx::SunVsmGroundReceipt {
    const Renderer3D* renderer=nullptr;
    const gfx::Device* device=nullptr;
    uint64_t revision=0,fence=0;
    std::vector<SunVsmCasterDraw> rocks;
    // Noncasting vein/gem draws are tracked separately for receiver bounds.
    std::vector<SunVsmCasterDraw> companions,overlays;
    std::vector<int> visible;
};

std::shared_ptr<GameGroundFx::SunVsmGroundReceipt>
GameGroundFx::captureSunVsmGround(const Renderer3D& r,const MapGrid& g,uint64_t expectedRevision)const{
    if(!dev_||!r.modelPacketDeviceMatches(*dev_)||!dev_->gpuHealthy()||
       !rules_||invalid_||geomDirty_||!mapMatches(g.w,g.h)||g.w<=0||g.h<=0||
       chunksX_!=(int64_t(g.w)+kChunk-1)/kChunk||
       chunksY_!=(int64_t(g.h)+kChunk-1)/kChunk||
       uint64_t(chunksX_)*uint64_t(chunksY_)!=chunks_.size()||
       chunks_.size()>=kSunVsmMaxCasters)return {};
    const size_t count=size_t(g.w)*size_t(g.h);
    const bool dig=useD_&&dig_.on;
    if(dig&&!sunVsmGroundMemoryMatches(g.dig,memD_,count))return {};
    if(dig){
        if(memW_.size()!=count)return {};
        for(size_t i=0;i<count;++i)
            if(memW_[i]!=(g.dig[i]&&i<g.wall.size()?g.wall[i]:0))return {};
    }
    auto proof=std::make_shared<SunVsmGroundReceipt>();
    proof->renderer=&r;proof->device=dev_;proof->revision=expectedRevision;
    proof->fence=dev_->gpuSubmissionFence();proof->visible=visible_;
    if(!proof->fence)return {};
    std::vector<uint8_t> seen(chunks_.size(),0);
    for(int i:visible_){
        if(i<0||size_t(i)>=chunks_.size()||seen[size_t(i)]++)return {};
    }
    const auto add=[&](const Mesh& mesh,uint64_t generation,uint64_t instance,
            std::vector<SunVsmCasterDraw>& out){
        if(!mesh.indexCount)return !mesh.vb.valid()&&!mesh.ib.valid();
        if(!generation||out.size()>=kSunVsmMaxCasters)return false;
        gfx::BufferInfo vb{},ib{};
        if(!dev_->bufferInfo(mesh.vb,vb)||!dev_->bufferInfo(mesh.ib,ib)||
           vb.logicalBytes<sizeof(MeshVertex)||
           uint64_t(mesh.indexCount)*sizeof(uint32_t)>ib.logicalBytes)return false;
        SunVsmCasterDraw d;
        d.vertex=mesh.vb;d.index=mesh.ib;d.indexCount=mesh.indexCount;
        d.geometryRevision=d.sourceGeneration=generation;d.materialRevision=1;
        d.instance=instance;
        if(!sunVsmSetCasterTransform(d,mat4{},mesh.boundsMin,mesh.boundsMax))return false;
        out.push_back(std::move(d));return true;
    };
    // Match the exact ordinary overlay packet order. The frame revision
    // is provenance for these colour-only meshes, not a caster cache key.
    uint64_t ordinal=0;
    const auto overlay=[&](const Mesh& mesh){
        return add(mesh,expectedRevision,++ordinal,proof->overlays);
    };
    for(int i:visible_)if(useT_&&terr_.on){
        const auto& c=chunks_[size_t(i)];
        if(!overlay(c.fill)||!overlay(c.border))return {};
    }
    for(int i:visible_)if(useC_&&conc_.on&&!overlay(chunks_[size_t(i)].concrete))return {};
    for(int i:visible_)if(useR_&&road_.on&&!overlay(chunks_[size_t(i)].road))return {};
    if(lane_.on&&!overlay(lanes_))return {};
    for(int i:visible_)if(dig&&!overlay(chunks_[size_t(i)].marks))return {};
    if(!dig)return proof;
    for(size_t i=0;i<chunks_.size();++i){
        const auto& c=chunks_[i];
        const int cx=int(i%size_t(chunksX_))*kChunk,cy=int(i/size_t(chunksX_))*kChunk;
        bool occupied=false;
        for(int y=cy;y<std::min(g.h,cy+kChunk);++y)
            for(int x=cx;x<std::min(g.w,cx+kChunk);++x)
                occupied|=g.dig[size_t(y)*size_t(g.w)+size_t(x)]!=0;
        if(!sunVsmGroundChunkComplete(occupied,(again_[i]&fledge::kMarkRock)!=0,c.rock.indexCount!=0,
            c.veins.indexCount||c.gems.indexCount,c.sunVsmRockGeneration))return {};
        if(!add(c.rock,c.sunVsmRockGeneration,uint64_t(i)+1,proof->rocks)||
           !add(c.veins,c.sunVsmRockGeneration,uint64_t(i)*2+1,proof->companions)||
           !add(c.gems,c.sunVsmRockGeneration,uint64_t(i)*2+2,proof->companions))return {};
    }
    return proof;
}

bool GameGroundFx::appendSunVsmBounds(SunVsmEnvelopeBuilder& envelope,const Renderer3D& r,
        const MapGrid& g,const std::shared_ptr<PreparedFrame>& candidate)const{
    sunVsmReceipt_.reset();
    try{
        const GameGroundFx* source=this;
        uint64_t expected=publicationRevision_;
        if(candidate){
            if(candidate->owner_!=this||candidate->device_!=dev_||candidate->committed_||
               candidate->revision_!=publicationRevision_||!candidate->staged_||
               expected==std::numeric_limits<uint64_t>::max())return envelope.reject();
            source=candidate->staged_.get();++expected;
        }
        auto proof=source->captureSunVsmGround(r,g,expected);
        if(!proof)return envelope.reject();
        for(const auto* domain:{&proof->rocks,&proof->companions,&proof->overlays})
            for(const auto& d:*domain)if(!envelope.append(d.bounds()))return envelope.reject();
        sunVsmReceipt_=std::move(proof);return true;
    }catch(...){return envelope.reject();}
}

bool GameGroundFx::submitSunVsmGround(Renderer3D& r,const MapGrid& g){
    const auto proof=std::exchange(sunVsmReceipt_,{});
    if(!r.wantsSunVsmCasterSources())return false;
    const auto reject=[&](){r.rejectSunVsmCasterSource();return false;};
    if(!proof||proof->renderer!=&r||proof->device!=dev_||!dev_||
       proof->revision!=publicationRevision_||proof->fence!=dev_->gpuSubmissionFence())return reject();
    try{
        auto current=captureSunVsmGround(r,g,publicationRevision_);
        if(!current||current->visible!=proof->visible||current->fence!=proof->fence)return reject();
        const auto same=[](const auto& a,const auto& b){
            if(a.size()!=b.size())return false;
            for(size_t i=0;i<a.size();++i)if(a[i]<b[i]||b[i]<a[i])return false;
            return true;
        };
        if(!same(current->rocks,proof->rocks)||!same(current->companions,proof->companions)||
           !same(current->overlays,proof->overlays))return reject();
        for(const auto& record:current->rocks)
            if(!r.addSunVsmGroundMesh(record))return reject();
        return true;
    }catch(...){return reject();}
}

void GameGroundFx::drawPrepared(Renderer3D& r,const GameScene& /*s*/,double /*time*/,
                               const std::vector<uint8_t>* vision,
                               const MapGrid& g,const GameView& v) {
    if(!dev_ || !rules_ || g.w<=0 || g.h<=0){
        if(r.wantsSunVsmCasterSources())r.rejectSunVsmCasterSource();
        return;
    }
    bool qualified=false;
    if(!vision||vision->empty())qualified=submitSunVsmGround(r,g);
    else if(r.wantsSunVsmCasterSources())r.rejectSunVsmCasterSource();
    // rock blocks: ordinary lit opaque meshes (cast and receive sun shadows, point lights)
    if (useD_ && dig_.on)
        for (int ci : visible_) {
            Chunk& c = chunks_[size_t(ci)];
            if(c.rock.indexCount){
                if(qualified)r.drawSunVsmGroundRock(c.rock);
                else r.drawMeshSnapshot(c.rock,mat4{},{1,1,1,1},0,.12f);
            }
            if (c.veins.indexCount) r.drawMeshSnapshot(c.veins, mat4{}, {1, 1, 1, 1}, kDrawNoCastShadow, 0.9f, 0.25f);
            if (c.gems.indexCount) {
                float glow = 0.0f;
                for (auto& k : dig_.kinds) glow = std::max(glow, k.glow);
                r.drawMeshSnapshot(c.gems, mat4{}, {1, 1, 1, 1}, kDrawNoCastShadow, 1.0f, glow * (hi_ ? 0.85f + 0.15f * std::sin(time_ * 2.0f) : 1.0f));
            }
        }
    if (useD_ && dig_.on) drawProgress(r, g, v, vision);

    if (!pipe_.valid()){if(qualified)r.rejectSunVsmCasterSource();return;}
    // Frame-local immutable presentation packet: no callback can traverse
    // chunks_, visible_, look settings or the TextureCache after submission.
    // Mesh GPU handles are kept alive by NativePresentationRetirement.
    struct Packet {
        Mesh mesh;
        gfx::TextureHandle texture;
        GU0 uniforms;
    };
    const TextureRef cobble=hi_ && road_.cobbles ? cobbleTexture_ : TextureRef{};
    const TextureRef dirt=hi_ ? dirtTexture_ : TextureRef{};
    const float pulse=hi_ && terr_.pulse ? 0.35f : 0.0f;
    std::vector<Packet> packets;
    packets.reserve(visible_.size()*6+1);
    const auto append=[&](const Mesh& mesh,const Tex* tex,TextureRef builtin,
                          float emissive,float wave,float spec) {
        if(!mesh.indexCount)return;
        Packet p{};
        p.mesh=mesh;
        const TextureRef t=tex && tex->ref.valid()?tex->ref:builtin;
        const bool textured=t.valid();
        GU0& u=p.uniforms;
        u.color[0]=u.color[1]=u.color[2]=u.color[3]=1;
        u.params[0]=textured?1.0f:0.0f;
        u.params[1]=tex?tex->scale:2.0f;
        u.params[2]=time_;
        u.params[3]=wave;
        u.params2[0]=emissive;
        u.params2[1]=spec;
        u.params2[2]=tex?tex->strength:1.0f;
        u.params2[3]=1;
        if(textured) {
            u.rect[0]=t.u0;u.rect[1]=t.v0;
            u.rect[2]=t.u1-t.u0;u.rect[3]=t.v1-t.v0;
        } else {
            u.rect[2]=u.rect[3]=1;
        }
        if(textured && tex && !tex->ref.valid()) {
            u.params[1]=1.6f;
            u.params2[2]=0.55f;
        }
        p.texture=textured?t.tex:white_;
        packets.push_back(p);
    };
    // Preserve the old transparent layer order across all cameras.
    for(int ci:visible_) {
        const Chunk& c=chunks_[size_t(ci)];
        if(useT_ && terr_.on) {
            append(c.fill,&terr_.tex,{},0.05f,0,0.05f);
            append(c.border,nullptr,{},terr_.glow,pulse,0.1f);
        }
    }
    for(int ci:visible_)
        if(useC_ && conc_.on)
            append(chunks_[size_t(ci)].concrete,&conc_.tex,dirt,0.0f,0,0.12f);
    for(int ci:visible_)
        if(useR_ && road_.on)
            append(chunks_[size_t(ci)].road,&road_.tex,cobble,0.0f,0,0.08f);
    if(lane_.on)append(lanes_,&lane_.tex,dirt,0.0f,0,0.05f);
    for(int ci:visible_)
        if(useD_ && dig_.on)
            append(chunks_[size_t(ci)].marks,nullptr,{},0.6f,
                   hi_?0.4f:0.0f,0.1f);
    if(qualified){
        if(packets.empty())return;
        // The colour-only pass has depthWrite=false. Still verify actual
        // bound resources and finite uniforms, not only the mesh inventory.
        for(const auto& packet:packets){
            gfx::TextureInfo info{};
            if(!packet.texture.valid()||!dev_->textureInfo(packet.texture,info)||info.sampleCount!=1){
                qualified=false;break;
            }
            const auto& u=packet.uniforms;
            for(const auto* row:{u.color,u.params,u.params2,u.rect})
                for(int i=0;i<4;++i)if(!std::isfinite(row[i]))qualified=false;
        }
        if(!qualified)r.rejectSunVsmCasterSource();
    }
    const gfx::PipelineHandle pipeline=pipe_;
    auto colour=[&r,pipeline,packets=std::move(packets)](gfx::Device& dev) {
        dev.setPipeline(pipeline);
        r.bindLitFrame();
        for(const Packet& packet:packets) {
            dev.setTexture(2,packet.texture);
            dev.setUniforms(0,&packet.uniforms,sizeof packet.uniforms);
            dev.setVertexBuffer(packet.mesh.vb);
            dev.setIndexBuffer(packet.mesh.ib);
            dev.drawIndexed(packet.mesh.indexCount);
        }
    };
    if(!qualified||!r.queueSunVsmGroundOverlay(colour)){
        if(qualified)r.rejectSunVsmCasterSource();
        r.drawCustom(std::move(colour));
    }
}

} // namespace nemi::game
