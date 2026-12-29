// What of the overlays goes to the renderer and to ImGui. Their shapes: engine/view/fledge/OverlayShapes.h.
#include "GameOverlays.h"
#include "GameView.h"
#include "../../game/GameCore.h"
#include "engine/render/shaders/generated/overlay_draw.h"
#include "imgui.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <memory>
#include <cstdint>
#include <utility>

namespace nemi::game {

using namespace render;

namespace {
float3 toF(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }
GameCore* moduleOf(Simulation* sim) { return sim ? sim->module().getIf<GameCore>() : nullptr; }
} // namespace

class GameOverlays::PreparedFrame final {
    friend class GameOverlays;
    GameOverlays* owner=nullptr;
    gfx::BufferHandle previousBuffer;
    size_t previousCapacity=0;
    std::function<void()> restore;
    bool committed=false;
public:
    ~PreparedFrame() noexcept {
        if(committed || !owner)return;
        // Only private handles: no renderer submission may have occurred yet.
        if(owner->vb_!=previousBuffer && owner->vb_.valid()) {
            try {owner->dev_->destroyBuffer(owner->vb_);}catch(...) {}
        }
        owner->vb_=previousBuffer;owner->vbBytes_=previousCapacity;
        restore();owner->preparingFrame_=false;
    }
};
std::shared_ptr<GameOverlays::PreparedFrame> GameOverlays::beginFramePreparation() {
    if(preparingFrame_)throw std::logic_error("nested overlay frame preparation");
    auto frame=std::make_shared<PreparedFrame>();
    frame->restore=[this,
        state=state_,
        quality=quality_,
        scene=scene_,
        grid=grid_,
        vision=vision_,
        view=view_,
        r=r_,
        time=time_,
        lastPreview=lastPreview_,
        zoom=zoom_,
        camTarget=camTarget_,
        camRight=camRight_,
        camUp=camUp_,
        selected=selected_,
        hovered=hovered_,
        bases=bases_,
        lastTick=lastTick_,
        popups=popups_,
        carry=carry_,
        insts=insts_,
        pathPts=pathPts_,
        text=text_,
        canvasWarned=canvasWarned_,
        marks=marks_,
        buckets=buckets_,
        upload=upload_]() mutable noexcept {
        using std::swap;
        swap(state_,state);
        swap(quality_,quality);
        swap(scene_,scene);
        swap(grid_,grid);
        swap(vision_,vision);
        swap(view_,view);
        swap(r_,r);
        swap(time_,time);
        swap(lastPreview_,lastPreview);
        swap(zoom_,zoom);
        swap(camTarget_,camTarget);
        swap(camRight_,camRight);
        swap(camUp_,camUp);
        swap(selected_,selected);
        swap(hovered_,hovered);
        swap(bases_,bases);
        swap(lastTick_,lastTick);
        swap(popups_,popups);
        swap(carry_,carry);
        swap(insts_,insts);
        swap(pathPts_,pathPts);
        swap(text_,text);
        swap(canvasWarned_,canvasWarned);
        swap(marks_,marks);
        swap(buckets_,buckets);
        swap(upload_,upload);
    };
    frame->owner=this;frame->previousBuffer=vb_;frame->previousCapacity=vbBytes_;
    preparingFrame_=true;frameReplacedBuffer_=false;
    return frame;
}
void GameOverlays::commitFramePreparation(const std::shared_ptr<PreparedFrame>& frame) noexcept {
    if(!frame || frame->owner!=this || frame->committed)return;
    if(vb_!=frame->previousBuffer)
        retiredBuffers_.retireBuffer(*dev_,frame->previousBuffer);
    frame->committed=true;preparingFrame_=false;
}

float GameOverlays::radiusFor(const OverlayDef& d, const Inst& in) const {
    const UnitType* t = in.type < rules_->types.size() ? &rules_->types[in.type] : nullptr;
    Entity e = in.obj >= 0 && scene_ ? scene_->objects[size_t(in.obj)].entity : kNullEntity;
    GameCore* m = moduleOf(ctx_.sim);
    const bool live = m && e.valid() && ctx_.sim->world().has<Unit>(e) && ctx_.sim->world().has<Owner>(e);
    float r = d.radius;
    if (t) switch (d.radiusFrom) {
    case OvRadius::Fixed: break;
    case OvRadius::Range: case OvRadius::MinRange:
        if (size_t(d.index) < t->weapons.size()) {
            const WeaponDef& wd = t->weapons[size_t(d.index)];
            r = float((d.radiusFrom == OvRadius::Range ? wd.range : wd.minRange).toDouble()) + float(t->radius.toDouble());
            if (live && d.radiusFrom == OvRadius::Range) r += float(m->stat(*ctx_.sim, e, Stat::Range).toDouble());
        } else r = 0;
        break;
    case OvRadius::Sight: r = live ? float(m->stat(*ctx_.sim, e, Stat::Sight).toDouble()) : float(t->sight.toDouble()); break;
    case OvRadius::Aura: {
        r = 0;
        if (d.index > 0 && size_t(d.index) < t->abilities.size()) r = float(t->abilities[size_t(d.index)].auraRadius.toDouble());
        else for (auto& ab : t->abilities) if (ab.aura) { r = float(ab.auraRadius.toDouble()); break; }
        break;
    }
    case OvRadius::BuildRadius: r = float(rules_->buildRadius) + float(t->radius.toDouble()); break;
    case OvRadius::Selection:
        r = view_ ? view_->selectionRadius(in.type) : t->structure ? std::max(t->footprintW, t->footprintH) * 0.62f : float(t->radius.toDouble()) + 0.15f;
        break;
    case OvRadius::Capture: r = float(t->captureRadius.toDouble()); break;
    case OvRadius::Claim: r = float(t->claimRadius.toDouble()); break;
    case OvRadius::Footprint: r = std::max(t->footprintW, t->footprintH) * 0.5f; break;
    case OvRadius::Ability: r = size_t(d.index) < t->abilities.size() ? float(t->abilities[size_t(d.index)].range.toDouble()) : 0; break;
    case OvRadius::Leash: r = float(t->leash.toDouble()); break;
    }
    else if (d.radiusFrom == OvRadius::BuildRadius) r = float(rules_->buildRadius);
    else if (d.radiusFrom != OvRadius::Fixed) r = 0;
    return r;
}

// GPU part of init (GameView calls it): textures of icons, the batch shader and pipelines.
void GameOverlays::initGpu(gfx::Device& dev) {
    if(dev_ && dev_!=&dev)
        throw std::logic_error("GameOverlays GPU init: device owner mismatch");

    // New resources are private until every pipeline, fallback texture and
    // requested icon is staged. The previous GPU state remains untouched on
    // any allocation error or refused idle barrier.
    render::TextureCache stagedTextures;
    stagedTextures.init(dev);
    std::vector<render::TextureRef> stagedImages(set_.defs.size());
    std::vector<std::string> stagedWarnings=set_.warnings;
    gfx::ShaderHandle stagedShader{};
    gfx::PipelineHandle stagedPipes[4]{};
    gfx::TextureHandle stagedWhite{};
    try {
        gfx::ShaderDesc sd;
        sd.glslVertex=render::overlay_draw::kVertex;
        sd.glslFragment=render::overlay_draw::kFragment;
        sd.msl=render::overlay_draw::kMetal;
        sd.textureSlots=1; sd.uniformSlots=1; sd.label="overlays";
        stagedShader=dev.createShader(sd);
        if(!stagedShader.valid())
            throw std::runtime_error("GameOverlays GPU init: shader creation failed");
        for(int p=0;p<4;++p) {
            gfx::PipelineDesc pd;
            pd.shader=stagedShader;
            pd.attrs[0]={0,gfx::VertexFormat::Float3,0};
            pd.attrs[1]={1,gfx::VertexFormat::Float2,12};
            pd.attrs[2]={2,gfx::VertexFormat::UByte4N,20};
            pd.attrCount=3; pd.stride=sizeof(BatchVertex);
            pd.indexType=gfx::IndexType::None;
            pd.cull=gfx::CullMode::None;
            pd.blend=(p&1)?gfx::BlendMode::Additive:gfx::BlendMode::Alpha;
            pd.depthTest=!(p&2);
            pd.depthWrite=false;
            pd.label="overlays";
            stagedPipes[p]=dev.createPipeline(pd);
            if(!stagedPipes[p].valid())
                throw std::runtime_error("GameOverlays GPU init: pipeline creation failed");
        }
        const uint32_t whitePixel=0xffffffffu;
        gfx::TextureDesc td;
        td.width=1; td.height=1; td.data=&whitePixel; td.label="overlays white";
        stagedWhite=dev.createTexture(td);
        if(!stagedWhite.valid())
            throw std::runtime_error("GameOverlays GPU init: white texture creation failed");
        for(size_t i=0;i<set_.defs.size();++i) {
            if(set_.defs[i].image.empty())continue;
            stagedImages[i]=stagedTextures.resolve(set_.defs[i].image,false,base_);
            if(!stagedImages[i].valid())
                stagedWarnings.push_back("overlay '"+set_.defs[i].id+"': "+
                    set_.defs[i].image+": "+stagedTextures.lastError());
        }
        // Includes old dynamic VB and icon textures. Never retire GPU-visible
        // state without a completion proof from its owning device.
        if(dev_ && !dev.waitForResourceIdle())
            throw std::runtime_error("GameOverlays GPU init: idle barrier failed");
    } catch(...) {
        // None of the staged handles has been submitted for drawing.
        stagedTextures.shutdown();
        if(stagedWhite.valid())dev.destroyTexture(stagedWhite);
        for(auto p:stagedPipes)if(p.valid())dev.destroyPipeline(p);
        if(stagedShader.valid())dev.destroyShader(stagedShader);
        throw;
    }

    const auto oldShader=shader_;
    const auto oldWhite=white_;
    const auto oldVb=vb_;
    gfx::PipelineHandle oldPipes[4]{};
    for(int p=0;p<4;++p) {
        oldPipes[p]=pipes_[p];
        pipes_[p]=stagedPipes[p];
    }
    shader_=stagedShader;
    white_=stagedWhite;
    vb_={}; vbBytes_=0;
    // TextureCache map nodes own AtlasSprite pointers referred to by
    // TextureRef. Swapping both owners preserves those heap allocations.
    textures_.swap(stagedTextures);
    images_.swap(stagedImages);
    for(size_t i=0;i<images_.size();++i) {
        const auto& t=images_[i];
        const float uv[4]={t.u0,t.v0,t.u1,t.v1};
        std::memcpy(&rows_.uv[i*4],uv,sizeof uv);
    }
    set_.warnings.swap(stagedWarnings);
    buckets_.clear();
    upload_.clear();
    dev_=&dev;

    // Previous resources may be destroyed only after the confirmed idle
    // barrier above; the newly published owner remains valid.
    if(oldVb.valid())dev.destroyBuffer(oldVb);
    for(auto p:oldPipes)if(p.valid())dev.destroyPipeline(p);
    if(oldShader.valid())dev.destroyShader(oldShader);
    if(oldWhite.valid())dev.destroyTexture(oldWhite);
    stagedTextures.shutdown();
}

bool GameOverlays::shutdownAfterGpuIdle(gfx::Device& dev) {
    if(!dev_)return true;
    if(dev_!=&dev)
        throw std::logic_error("GameOverlays GPU shutdown: device owner mismatch");
    if(!dev.waitForResourceIdle())return false;
    shutdown(dev);
    return true;
}

void GameOverlays::shutdown(gfx::Device& dev) {
    if(dev_ && dev_!=&dev)
        throw std::logic_error("GameOverlays GPU shutdown: device owner mismatch");
    // Retired dynamic buffers may still be in use by an earlier frame.
    // A failed barrier must preserve live GPU ownership for retry.
    if(dev_ && !retiredBuffers_.completeForShutdown(dev))
        throw std::runtime_error("GameOverlays shutdown: GPU retirement idle failed");
    for(auto& p:pipes_)if(p.valid()) {dev.destroyPipeline(p);p={};}
    if(shader_.valid())dev.destroyShader(shader_);
    if(vb_.valid())dev.destroyBuffer(vb_);
    if(white_.valid())dev.destroyTexture(white_);
    shader_={}; vb_={}; white_={}; vbBytes_=0;
    textures_.shutdown();
    images_.clear();
    buckets_.clear();
    upload_.clear();
    popups_.clear();
    dev_=nullptr;
}

template<class Visit> void GameOverlays::visitScreen(const GameScene& s, Visit&& visit) {
    // entity elements object by object (bars of one object stay together, like they always did)
    if (!screenEntityDefs_.empty())
        for (size_t i = 0; i < s.objects.size(); ++i) {
            const SceneObject& o = s.objects[i];
            if (!o.visible || o.isProjectile || o.type >= rules_->types.size()) continue;
            for (uint16_t di : screenEntityDefs_) {
                const OverlayDef& d = set_.defs[di];
                if (!d.enabled) continue;
                const bool pv = previewed(d);
                if (d.anchor == OvAnchor::Selected && !o.selected && !(pv && selected_.empty())) continue;
                if (d.anchor == OvAnchor::Hovered && int(i) != hovered_) continue;
                if (!matches(d.anchorFilter, o) || (!pv && !test(d.when, &o))) continue;
                Inst in;
                in.pos = o.pos; in.obj = int(i); in.type = o.type; in.owner = o.owner;
                visit(d, di, in);
            }
        }
    for (uint16_t di : screenOtherDefs_) {
        const OverlayDef& d = set_.defs[di];
        if (!d.enabled || !gather(d, di, true)) continue;
        for (const Inst& in : insts_) visit(d, di, in);
    }
}

bool GameOverlays::hasImage(size_t di) const { return di < images_.size() && images_[di].valid(); }

fledge::OverlayMark GameOverlays::markOf(const OverlayDef& d, size_t di, const Inst& in) const {
    fledge::OverlayMark m;
    m.pos = in.pos;
    std::memcpy(m.area, in.rect, sizeof m.area);
    m.radius = radiusFor(d, in);
    m.alpha = in.alpha; m.age = in.age;
    m.item = int32_t(di);
    m.kin = relation(in.owner); m.owner = in.owner;
    m.ok = in.ok; m.popup = in.popup >= 0; m.typed = in.type != kNoType;
    if (in.type < rules_->types.size()) {
        const UnitType& t = rules_->types[in.type];
        m.structure = t.structure; m.footW = std::max(1, t.footprintW); m.footH = std::max(1, t.footprintH);
    }
    return m;
}

// The marks of all elements of the ground, in the order of drawing.
void GameOverlays::gatherWorld(bool plan) {
    drawn_.clear(); ways_.clear();
    for (uint16_t di : worldDefs_) {
        const OverlayDef& d = set_.defs[di];
        if (!d.enabled || !gather(d, di, false)) continue;
        if (d.shape == OvShape::Icon && d.style.space != OvSpace::Minimap && !plan && !hasImage(di)) continue;
        const bool line = d.shape == OvShape::Line || d.shape == OvShape::Arrow || d.shape == OvShape::Path;
        const size_t first = ways_.size();
        if (line) ways_.insert(ways_.end(), pathPts_.begin(), pathPts_.end());
        for (const Inst& in : insts_) {
            fledge::OverlayMark m = markOf(d, di, in);
            if (line) {
                m.from = int32_t(first + in.pathBegin); m.count = int32_t(in.pathCount);
                if (float3 to; m.count < 2 && resolveTo(d, in, to)) m.reaches = true, m.toX = to.x, m.toZ = to.z;
            }
            drawn_.push_back(m);
        }
    }
}

fledge::OverlayCells GameOverlays::cellsNow(bool owners) const {
    fledge::OverlayCells c;
    c.map = grid_;
    const TerrainReq* needs = nullptr;
    c.place.reach = float(rules_->buildRadius);
    if (ctx_.placeType >= 0 && size_t(ctx_.placeType) < rules_->types.size()) {
        const UnitType& t = rules_->types[size_t(ctx_.placeType)];
        c.place.size = float(t.radius.toDouble());
        needs = &t.terrainReq;
    }
    c.place.needs = needs ? int32_t(*needs) : 0;
    c.place.ownGround = rules_->territory.enabled && rules_->territory.buildOnlyOwned;
    c.place.player = ctx_.player;
    if (vision_) c.seen = *vision_;
    c.bases = bases_;
    if (owners) {
        for (size_t i = 0; i < kin_.size(); ++i) kin_[i] = relation(uint8_t(i));
        c.kin = kin_;
    }
    return c;
}

bool GameOverlays::cellTest(OvPred p, int x, int y) const { return fledge::overlayCell(cellsNow(p == OvPred::EnemyTerritory), p, x, y); }

// The shapes of drawn_; `draw` gets the corners of each one in turn, some at a time, but marks of the minimap go to marks_.
template <class Draw> void GameOverlays::drawShapes(fledge::OverlayGround ground, Draw&& draw) {
    if (drawn_.empty()) return;
    const bool owners = std::any_of(drawn_.begin(), drawn_.end(), [&](const auto& m) {
        const OverlayDef& d = set_.defs[size_t(m.item)];
        return d.pred >= OvPred::Territory || d.shape == OvShape::Cells;
    });
    const fledge::OverlayFrame frame{.right = camRight_, .up = camUp_, .time = float(time_), .few = quality_ == OverlayQuality::Low,
                                     .cells = quality_ == OverlayQuality::Low ? 600 : quality_ == OverlayQuality::Medium ? 3000 : 12000, .plan = plan_};
    fledge::overlayWorld(rows_, frame, cellsNow(owners), drawn_, ways_, ground, [&](size_t i, std::span<const fledge::OverlayCorner> corners) {
        const size_t di = size_t(drawn_[i].item);
        const OverlayDef& d = set_.defs[di];
        if (d.style.space == OvSpace::Minimap) marks_.push_back({corners[0].pos.x, corners[0].pos.z, corners[0].pos.y, corners[0].rgba, d.shape == OvShape::Ring});
        else draw(d, di, corners);
    });
}

std::vector<GameOverlays::PlanPrimitive> GameOverlays::groundPlan(const GameScene& scene, const MapGrid& grid, double time, Json* screen) {
    if (dev_ || plan_) throw std::logic_error("Overlay plan requires a private CPU preview");
    std::vector<PlanPrimitive> primitives;
    plan_ = true;
    struct Reset {
        bool& target;
        ~Reset() { target = false; }
    } reset{plan_};
    camTarget_ = ctx_.hasCursor ? ctx_.cursor : float3{grid.w * 0.5f, 0, grid.h * 0.5f};
    // A still frame shows a fully entered condition, including overlays with a fade-in.
    double fade = 0;
    for (const auto& def : set_.defs) fade = std::max(fade, double(def.style.fadeIn));
    if (fade > 0) {
        prepare(scene, time - fade, nullptr, grid, float(std::max(grid.w, grid.h)));
        for (size_t index = 0; index < set_.defs.size(); ++index)
            if (set_.defs[index].enabled) gather(set_.defs[index], index, set_.defs[index].style.space == OvSpace::Screen);
    }
    prepare(scene, time, nullptr, grid, float(std::max(grid.w, grid.h)));
    // The north-up plan looks down the Y axis; billboards face its viewer.
    camRight_ = {1, 0, 0};
    camUp_ = {0, 0, -1};
    if (screen) *screen = Json::array();
    marks_.clear();
    constexpr size_t kMost = 65536;
    gatherWorld(true);
    drawShapes({}, [&](const OverlayDef& d, size_t, std::span<const fledge::OverlayCorner> corners) {
        if (d.shape == OvShape::Icon) {
            if (!screen) return;
            if (screen->size() >= kMost) throw std::runtime_error("Overlay plan is too dense; select fewer overlays");
            Json item = Json::object();
            item.set("shape", Json::string("icon"));
            item.set("image", Json::string(d.image));
            item.set("color", Json::number(int64_t(corners[0].rgba)));
            item.set("size", Json::number(double(corners[0].pos.y)));
            item.set("x", Json::number(double(corners[0].pos.x)));
            item.set("z", Json::number(double(corners[0].pos.z)));
            item.set("angle", Json::number(d.style.space == OvSpace::Billboard ? 0.0 : double(float(time_) * d.style.rotate)));
            item.set("additive", Json::fromBool(d.style.additive));
            item.set("before", Json::number(int64_t(primitives.size())));
            screen->push(std::move(item));
            return;
        }
        if (primitives.size() + corners.size() / 3 > kMost) throw std::runtime_error("Overlay plan is too dense; select fewer overlays");
        for (size_t i = 0; i < corners.size(); i += 3) {
            const bool line = corners[i + 2].u < 0;
            primitives.push_back({corners[i].pos, corners[i + 1].pos, line ? float3{} : corners[i + 2].pos, corners[i].rgba, !line});
        }
    });
    if (screen) {
        drawn_.clear(); texts_.clear();
        visitScreen(scene, [&](const OverlayDef& d, size_t di, const Inst& in) { markScreen(d, di, in, in.sx, in.sy); });
        std::vector<std::string> images;
        for (const OverlayDef& d : set_.defs) images.push_back(d.image);
        const Json items = fledge::overlayPlan(rows_, float(time_), drawn_, texts_, images);
        if (screen->size() + items.size() > kMost) throw std::runtime_error("Screen overlay plan is too dense");
        for (const Json& item : items.items()) screen->push(item);
    }
    return primitives;
}

bool GameOverlays::resolveTo(const OverlayDef& d, const Inst& in, float3& out) const {
    const SceneObject* o = in.obj >= 0 && scene_ ? &scene_->objects[size_t(in.obj)] : nullptr;
    World* w = ctx_.sim ? &ctx_.sim->world() : nullptr;
    switch (d.to) {
    case OvTo::None: return false;
    case OvTo::Target: if (o && o->hasTarget) { out = o->target; return true; } return false;
    case OvTo::Cursor: if (ctx_.hasCursor) { out = ctx_.cursor; return true; } return false;
    case OvTo::Point: out = {d.toPoint[0], 0, d.toPoint[1]}; return true;
    case OvTo::Rally:
        if (w && o && o->entity.valid())
            if (auto* pr = w->tryGet<Production>(o->entity); pr && pr->hasRally) { out = toF(pr->rally); return true; }
        return false;
    case OvTo::Order:
        if (w && o && o->entity.valid())
            if (auto* od = w->tryGet<Orders>(o->entity); od && !od->queue.empty()) {
                const Order& ord = od->queue.front();
                if (ord.target.valid()) if (auto* tt = w->tryGet<Transform>(ord.target)) { out = toF(tt->pos); return true; }
                out = toF(ord.point);
                return ord.point.x != Real{} || ord.point.z != Real{};
            }
        return false;
    }
    return false;
}

// ------------------------------------------------------------------ world pass

void GameOverlays::drawWorld(Renderer3D& r, const GameScene& s, double time, const std::vector<uint8_t>* vision, const MapGrid& grid, const GameView& view) {
    if (!rules_) return;
    r_ = &r;
    view_ = &view;
    if (!qualityForced_)
        quality_ = r.materialQuality() == MaterialQuality::Low ? OverlayQuality::Low
                 : r.materialQuality() == MaterialQuality::Medium ? OverlayQuality::Medium : OverlayQuality::High;
    const Camera& cam = r.camera();
    camTarget_ = cam.target;
    const float cp = std::cos(cam.pitch), sp = std::sin(cam.pitch);
    const float3 fwd = normalize(float3{-std::sin(cam.yaw) * cp, -sp, -std::cos(cam.yaw) * cp});
    camRight_ = normalize(float3{std::cos(cam.yaw), 0, -std::sin(cam.yaw)});
    camUp_ = normalize(cross(camRight_, fwd));
    prepare(s, time, vision, grid, cam.distance);
    marks_.clear();
    for (auto& b : buckets_) b.verts.clear();
    gatherWorld(false);
    drawShapes({[](void* self, float x, float z) {
        const auto& o = *static_cast<const GameOverlays*>(self);
        return o.view_->heightAt(*o.grid_, x, z);
    }, this}, [&](const OverlayDef& d, size_t di, std::span<const fledge::OverlayCorner> corners) {
        if (!d.style.onTop && !d.style.additive && d.shape != OvShape::Icon) {
            for (size_t i = 0; i < corners.size(); i += 3) {
                const auto* c = &corners[i];
                if (c[2].u < 0) r.line(c[0].pos, c[1].pos, c[0].rgba);
                else r.triangle(c[0].pos, c[1].pos, c[2].pos, c[0].rgba);
            }
        } else if (dev_) {
            auto& verts = bucket(d.shape == OvShape::Icon ? images_[di].tex : gfx::TextureHandle{}, uint8_t((d.style.additive ? 1 : 0) | (d.style.onTop ? 2 : 0))).verts;
            verts.insert(verts.end(), corners.begin(), corners.end());
        }
    });
    flush(r);
    r_ = nullptr;
}

GameOverlays::Bucket& GameOverlays::bucket(gfx::TextureHandle tex, uint8_t pipe) {
    if (!tex.valid()) tex = white_;
    for (auto& b : buckets_) if (b.tex == tex && b.pipe == pipe) return b;
    buckets_.push_back({tex, pipe, {}});
    return buckets_.back();
}

void GameOverlays::flush(Renderer3D& r) {
    if (!dev_ || !shader_.valid()) return;
    size_t total = 0;
    for (auto& b : buckets_) total += b.verts.size();
    if (!total) return;
    upload_.clear();
    for (auto& b : buckets_) upload_.insert(upload_.end(), b.verts.begin(), b.verts.end());
    const size_t bytes = upload_.size() * sizeof(BatchVertex);
    if (preparingFrame_ || !vb_.valid() || bytes > vbBytes_) {
        if(preparingFrame_ && frameReplacedBuffer_)
            throw std::logic_error("overlay frame prepared more than once");
        if(bytes>SIZE_MAX/2)
            throw std::overflow_error("GameOverlays: vertex upload size overflow");
        const size_t capacity=std::max<size_t>(bytes*2,64*1024);
        gfx::BufferDesc bd;
        bd.type=gfx::BufferType::Vertex;
        bd.usage=gfx::Usage::Dynamic;
        bd.snapshotUpdates=true;
        bd.size=capacity;
        bd.label="overlays";
        const auto replacement=dev_->createBuffer(bd);
        if(!replacement.valid())
            throw std::runtime_error("GameOverlays: vertex buffer allocation failed");
        // Safe inside a frame: ownership is deferred to a frame-boundary GPU
        // token rather than destroying memory referenced by prior cameras.
        if(!preparingFrame_)retiredBuffers_.retireBuffer(*dev_,vb_);
        vb_=replacement;
        if(preparingFrame_)frameReplacedBuffer_=true;
        vbBytes_=capacity;
    }
    // Capture each submitted camera's data and RHI handles. A queued
    // drawCustom callback must NOT read this->upload_, buckets_, vb_ or
    // pipelines_: another camera can overwrite them before it executes.
    struct Command {
        gfx::PipelineHandle pipe;
        gfx::TextureHandle texture;
        uint32_t first=0,count=0;
    };
    std::vector<Command> commands;
    commands.reserve(buckets_.size());
    uint32_t first=0;
    for(const auto& b:buckets_) {
        if(b.verts.size()>UINT32_MAX-first)
            throw std::overflow_error("GameOverlays: draw vertex index overflow");
        const uint32_t count=uint32_t(b.verts.size());
        if(count && pipes_[b.pipe].valid())
            commands.push_back({pipes_[b.pipe],b.tex,first,count});
        first+=count;
    }
    const auto snapshot=std::make_shared<const std::vector<BatchVertex>>(upload_);
    const mat4 vp=r.viewProj();
    const gfx::BufferHandle buffer=vb_;
    const bool prepared=preparingFrame_;
    if(prepared)dev_->updateBuffer(buffer,snapshot->data(),bytes);
    r.queueSunVsmGameplayOverlay([snapshot,commands=std::move(commands),vp,buffer,bytes,prepared](gfx::Device& dev) {
        if(!prepared)dev.updateBuffer(buffer,snapshot->data(),bytes);
        for(const auto& cmd:commands) {
            dev.setPipeline(cmd.pipe);
            dev.setUniforms(0,vp.m,sizeof vp.m);
            dev.setVertexBuffer(buffer);
            dev.setTexture(0,cmd.texture);
            dev.draw(cmd.count,cmd.first);
        }
    });
}

// ------------------------------------------------------------------ screen pass

void GameOverlays::drawScreen(const Camera& cam, const GameScene& s, float w, float h, float ox, float oy, void* drawList, const GameView& view) {
    if (!rules_ || !grid_) return;
    view_ = &view;
    if (scene_ != &s) prepare(s, time_, vision_, *grid_, cam.distance);
    zoom_ = cam.distance;
    ImDrawList* dl = drawList ? static_cast<ImDrawList*>(drawList) : ImGui::GetBackgroundDrawList();
    int cached = -1;
    float2 sp;
    bool visible = false;
    drawn_.clear(); texts_.clear();
    visitScreen(s, [&](const OverlayDef& d, size_t di, const Inst& in) {
        if (d.anchor == OvAnchor::Entities || d.anchor == OvAnchor::Hovered || d.anchor == OvAnchor::Selected) {
            if (cached != in.obj) {
                cached = in.obj;
                visible = view.overlayTop(cam, s.objects[size_t(cached)], size_t(cached), w, h, sp);
            }
            if (!visible) return;
        } else if (d.anchor == OvAnchor::Screen) {
            sp = {in.sx < 0 ? w + in.sx : in.sx, in.sy < 0 ? h + in.sy : in.sy};
        } else {
            const float rise = in.popup >= 0 ? d.event.rise * in.age : 0.0f;
            const float3 p{in.pos.x, view.heightAt(*grid_, in.pos.x, in.pos.z) + d.style.lift + rise, in.pos.z};
            if (!cam.worldToScreen(p, w, h, sp)) return;
        }
        if (d.shape != OvShape::Icon || hasImage(di)) markScreen(d, di, in, sp.x + ox, sp.y + oy);
    });
    ImFont* const font = ImGui::GetFont();
    for (size_t i = 0; i < drawn_.size(); ++i) {
        if (texts_[i].empty()) continue;
        const ImVec2 size = font->CalcTextSizeA(ImGui::GetFontSize() * set_.defs[size_t(drawn_[i].item)].size[0], FLT_MAX, 0, texts_[i].c_str());
        drawn_[i].textW = size.x; drawn_[i].textH = size.y;
    }
    fledge::overlayScreen(rows_, float(time_), drawn_, [&](std::span<const fledge::OverlayPiece> pieces) {
        using Piece = fledge::OverlayPiece;
        for (const Piece& p : pieces) {
            const size_t di = size_t(drawn_[size_t(p.mark)].item);
            const ImVec2 a(p.x0, p.y0), b(p.x1, p.y1);
            switch (p.kind) {
            case Piece::Rect: dl->AddRectFilled(a, b, p.colour, p.round); break;
            case Piece::Frame: dl->AddRect(a, b, p.colour, p.round, 0, p.thick); break;
            case Piece::Disc: dl->AddCircleFilled(a, p.x1, p.colour, p.sides); break;
            case Piece::Circle: dl->AddCircle(a, p.x1, p.colour, p.sides, p.thick); break;
            case Piece::Letters: dl->AddText(font, ImGui::GetFontSize() * set_.defs[di].size[0], a, p.colour, texts_[size_t(p.mark)].c_str()); break;
            case Piece::Picture: {
                const TextureRef& t = images_[di];
                dl->AddImage(ImTextureRef(ImTextureID(t.tex.id)), a, b, ImVec2(t.u0, t.v0), ImVec2(t.u1, t.v1), p.colour);
                break;
            }
            }
        }
    });
}

// One more element of the screen, unless there is nothing to say or to measure.
void GameOverlays::markScreen(const OverlayDef& d, size_t di, const Inst& in, float x, float y) {
    if (d.shape == OvShape::Bar && (in.obj < 0 || !scene_)) return;
    std::string said;
    if (d.shape == OvShape::Text && (said = format(d, in)).empty()) return;
    fledge::OverlayMark m = markOf(d, di, in);
    m.screenX = x; m.screenY = y;
    if (d.shape == OvShape::Bar) m.share = valueOf(d, scene_->objects[size_t(in.obj)]);
    drawn_.push_back(m);
    texts_.push_back(std::move(said));
}

void GameOverlays::drawCanvas(const std::vector<ViewDrawBatch>& batches, float ox, float oy, void* drawList) {
    if (batches.empty() || !dev_) return;
    ImDrawList* dl = drawList ? static_cast<ImDrawList*>(drawList) : ImGui::GetBackgroundDrawList();
    std::vector<size_t> order(batches.size());
    for (size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return batches[a].layer < batches[b].layer; });
    for (size_t bi : order) {
        const ViewDrawBatch& b = batches[bi];
        const size_t n = b.verts.size() / 3 * 3;
        if (n == 0) continue;
        TextureRef t;
        const bool textured = !b.image.empty();
        if (textured) {
            t = textures_.resolve(b.image, false, base_);
            if (!t.valid()) {
                if (std::find(canvasWarned_.begin(), canvasWarned_.end(), b.image) == canvasWarned_.end()) {
                    canvasWarned_.push_back(b.image);
                    std::fprintf(stderr, "view.draw: %s: %s\n", b.image.c_str(), textures_.lastError().c_str());
                }
                continue;
            }
            dl->PushTexture(ImTextureRef(ImTextureID(t.tex.id)));
        }
        const ImVec2 white = ImGui::GetFontTexUvWhitePixel();
        const size_t chunk = 3 * 8000;   // 16-bit indices: the backend renders with vertex offsets per command
        for (size_t s = 0; s < n; s += chunk) {
            const size_t c = std::min(chunk, n - s);
            dl->PrimReserve(int(c), int(c));
            for (size_t k = 0; k < c; ++k) {
                const ViewDrawVertex& v = b.verts[s + k];
                const uint32_t rgba = v.rgba;
                const ImU32 col = IM_COL32((rgba >> 24) & 255, (rgba >> 16) & 255, (rgba >> 8) & 255, rgba & 255);
                dl->PrimWriteIdx(ImDrawIdx(dl->_VtxCurrentIdx));
                dl->PrimWriteVtx(ImVec2(v.x + ox, v.y + oy), textured ? ImVec2(t.u(v.u), t.v(v.v)) : white, col);
            }
        }
        if (textured) dl->PopTexture();
    }
}
} // namespace nemi::game
