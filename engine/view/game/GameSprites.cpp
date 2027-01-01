// Sprite-sheet units and buildings (Rts2DView, sprite part): looks from the "sprite" blocks of
// rules.json, facings, per-action animation, team colour, shadows (projected blobs + sun-shadow
// casters, GameSpriteShadow.h), lighting, death animations.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "Game2DView.h"
#include "engine/render/SpriteDeformation.h"
#include "GameView.h"
#include "ObjectDeformationCache.h"
#include "engine/game/DeformationMotion.h"

namespace nemi::game {

using namespace render;

bool Rts2DView::init(gfx::Device& dev, const Rules& rules, const std::string& base,
                     const SpriteDefaults& defaults, bool deferTypes) {
    // A prior failed idle barrier leaves this instance owning its GPU handles.
    // The host must call shutdownAfterGpuIdle() before retrying initialization.
    if (ready_ || rules_ || resourceDevice_)
        throw std::logic_error("Rts2DView init: already initialized or recovery pending");
    // Set device ownership before the first allocation; even if init throws,
    // the retained owner can later retry cleanup against the correct device.
    resourceDevice_ = &dev;
    try {
        rules_ = &rules;
        base_ = base;
        defaults_ = defaults;
        textures_.init(dev);
        if (!batch_.init(dev)) {
            std::fprintf(stderr, "[sprites] pipeline: %s\n", dev.lastError().c_str());
            if (!shutdownAfterGpuIdle(dev))
                throw std::runtime_error("Rts2DView init: GPU idle barrier failed");
            return false;
        }
        if (!secondaryBatch_.init(dev)) {
            if (!shutdownAfterGpuIdle(dev))
                throw std::runtime_error("Rts2DView init: GPU idle barrier failed");
            return false;
        }
        // Soft round shadow blob, generated: no file needed.
        const int S = 32;
        std::vector<uint32_t> px(size_t(S * S));
        for (int y = 0; y < S; ++y)
            for (int x = 0; x < S; ++x) {
                float dx = (x + 0.5f) / S * 2 - 1, dy = (y + 0.5f) / S * 2 - 1;
                float a = std::clamp(1.0f - std::sqrt(dx * dx + dy * dy), 0.0f, 1.0f);
                px[size_t(y * S + x)] =
                    rgba(255, 255, 255, uint8_t(std::min(1.0f, a * 1.6f) * 255));
            }
        shadowTex_ = textures_.addGenerated("builtin:shadow", S, S, px, false);
        looks_.assign(rules.types.size(), {});
        loadedTypes_.assign(rules.types.size(), false);
        if (!deferTypes)
            for (size_t i = 0; i < rules.types.size(); ++i) loadType(uint16_t(i));
        ready_ = true;
        return true;
    } catch (...) {
        // This also protects failures from the first batch or texture loader.
        // A second idle attempt can succeed after a transient device stall.
        if (!shutdownAfterGpuIdle(dev))
            throw std::runtime_error("Rts2DView init rollback: GPU idle barrier failed; recovery pending");
        throw;
    }
}

void Rts2DView::loadType(uint16_t type) {
    if (!rules_ || type >= loadedTypes_.size() || loadedTypes_[type]) return;
    const Json& s = rules_->types[type].view["sprite"];
    if (s.isObject()) loadLook(looks_[type], rules_->types[type], s);
    loadedTypes_[type] = true;
}

class Rts2DView::PreparedFrame final {
    friend class Rts2DView;
    Rts2DView* owner=nullptr;
    render::SpriteMesh previousTiles;
    std::shared_ptr<render::SpriteBatch::PreparedFrame> batch;
    std::function<void()> restore;
    bool committed=false;
public:
    ~PreparedFrame() noexcept {
        if(committed || !owner)return;
        if(owner->tileMesh_.vb!=previousTiles.vb && owner->tileMesh_.vb.valid())
            try {owner->resourceDevice_->destroyBuffer(owner->tileMesh_.vb);}catch(...) {}
        owner->tileMesh_=previousTiles;
        restore();owner->preparingFrame_=owner->frameTilesReplaced_=false;
    }
};
std::shared_ptr<Rts2DView::PreparedFrame> Rts2DView::beginFramePreparation() {
    if(preparingFrame_)throw std::logic_error("nested sprite view frame preparation");
    auto frame=std::make_shared<PreparedFrame>();
    frame->restore=[this,
        preparedSprites=preparedSprites_,
        replayingPrepared=replayingPrepared_,
        secondaryGeometryValid=secondaryGeometryValid_,
        emittingBatch=emittingBatch_,
        view=view_,
        grid=grid_,
        levelHeight=levelHeight_,
        time=time_,
        frame=frame_,
        cpuMs=cpuMs_,
        seen=seen_,
        corpses=corpses_,
        layer=layer_,
        atlas=atlas_,
        fieldCells=fieldCells_,
        fieldState=fieldState_,
        preparedGpuFrame=preparedGpuFrame_]() mutable noexcept {
        using std::swap;
        swap(preparedSprites_,preparedSprites);
        swap(replayingPrepared_,replayingPrepared);
        swap(secondaryGeometryValid_,secondaryGeometryValid);
        swap(emittingBatch_,emittingBatch);
        swap(view_,view);
        swap(grid_,grid);
        swap(levelHeight_,levelHeight);
        swap(time_,time);
        swap(frame_,frame);
        swap(cpuMs_,cpuMs);
        swap(seen_,seen);
        swap(corpses_,corpses);
        swap(layer_,layer);
        swap(atlas_,atlas);
        swap(fieldCells_,fieldCells);
        swap(fieldState_,fieldState);
        swap(preparedGpuFrame_,preparedGpuFrame);
    };
    frame->batch=batch_.beginFramePreparation();
    frame->owner=this;frame->previousTiles=tileMesh_;
    preparingFrame_=true;frameTilesReplaced_=false;
    return frame;
}
void Rts2DView::commitFramePreparation(const std::shared_ptr<PreparedFrame>& frame) noexcept {
    if(!frame || frame->owner!=this || frame->committed)return;
    batch_.commitFramePreparation(frame->batch);
    if(tileMesh_.vb!=frame->previousTiles.vb)
        tileRetirement_.retireBuffer(*resourceDevice_,frame->previousTiles.vb);
    frame->committed=true;preparingFrame_=frameTilesReplaced_=false;
}

bool Rts2DView::shutdownAfterGpuIdle(gfx::Device& dev) {
    if (resourceDevice_ && resourceDevice_ != &dev)
        throw std::logic_error("Rts2DView shutdown: wrong GPU device");
    if (!resourceDevice_) return true;
    if (!dev.waitForResourceIdle()) return false;
    shutdown(dev);
    return true;
}

void Rts2DView::shutdown(gfx::Device& dev) {
    if (resourceDevice_ && resourceDevice_ != &dev)
        throw std::logic_error("Rts2DView shutdown: wrong GPU device");
    if (!resourceDevice_) return;
    if(!tileRetirement_.completeForShutdown(dev))
        throw std::runtime_error("sprite tile retirement requires GPU idle");
    // Also clean partially initialized resources after an init failure.
    batch_.destroyMesh(dev, tileMesh_);
    batch_.shutdown();
    secondaryBatch_.shutdown();
    preparedSprites_.clear();
    secondaryGeometryValid_ = false;
    emittingBatch_ = nullptr;
    textures_.shutdown();
    looks_.clear(); loadedTypes_.clear(); seen_.clear(); corpses_.clear();
    shadowTex_={}; rules_=nullptr;
    resourceDevice_=nullptr;
    ready_ = false;
}

void Rts2DView::loadLook(SpriteLook& L, const UnitType& t, const Json& s) {
    L.sheet = s.getStr("sheet");
    if (L.sheet.empty()) return;
    L.nearest = s.getStr("filter", "nearest") != "linear";
    // atlased sprites are drawn from their pages (trimmed / rotated / meshed frames: spriteShape)
    L.tex = textures_.resolveSprite(L.sheet, L.nearest, base_, int(s["frame"][0].integer(0)), int(s["frame"][1].integer(0)));
    if (!L.tex.valid()) return;
    const bool flat = s.getStr("mode") == "ground";
    if(!flat && s["deformation"].isObject()){
        try{L.deformation=std::make_shared<SpriteDeformation>(makeSpriteDeformation(s["deformation"]));}
        catch(const std::invalid_argument&){L.deformation.reset();} // malformed optional look falls back to the original
    }
    const SpriteUsual usual{L.tex.width, L.tex.height, t.footprintW, t.footprintH, defaults_.shadow, defaults_.lit,
                            t.structure, (t.layer & kLayerAir) != 0, L.deformation != nullptr};
    static_cast<SpriteForm&>(L) = parseSpriteForm(s, usual, L.anims);
    L.shadow = parseSpriteShadow(s, usual, flat, L.width, L.height);
    L.valid = true;
}

void Rts2DView::beginFrame(const Camera& cam, double time, const Renderer3D& r, const MapGrid* grid, float levelHeight) {
    grid_ = grid;
    levelHeight_ = levelHeight;
    view_ = viewOf(cam, r.lighting.sunDir, r.shadowQuality());
    time_ = time;
    ++frame_;
    batch_.begin();
    preparedGpuFrame_=false;
    preparedSprites_.clear();
    secondaryGeometryValid_ = false;
    emittingBatch_ = &batch_;
    replayingPrepared_ = false;
}

void Rts2DView::addObject(const SceneObject& o, float groundY, const EntityFxValues* fx, const std::shared_ptr<const SpriteDeformation>* overrideMesh) {
    struct Acc {   // NEMI_SPRITE_STATS
        double& ms; std::chrono::steady_clock::time_point t;
        ~Acc() { ms += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count(); }
    } acc{cpuMs_, std::chrono::steady_clock::now()};
    if (!hasSprite(o.modelType())) return;
    const SpriteLook& L = looks_[o.modelType()];
    const float3 ground{o.pos.x, groundY, o.pos.z};
    if (o.entity.valid()) seen_.put(o.entity.packed(), {o.modelType(), o.colorOwner(), ground, o.facing, o.visible, frame_});
    if (!o.visible) return;
    float4 tc = GameView::playerColor(o.colorOwner());
    uint32_t team = L.team ? rgbaf({tc.x, tc.y, tc.z, 1}) : 0;
    uint32_t tint = rgba(255, 255, 255);
    int act = o.action < kActCount ? int(o.action) : int(kActIdle);
    if (o.build < 1.0f) {
        act = kActBuild;
        if (!L.anims[kActBuild].defined) tint = rgba(200, 200, 200, uint8_t(120 + 135 * std::clamp(o.build, 0.0f, 1.0f)));
    }
    if (!L.anims[act].defined) act = act == kActWork && L.anims[kActAttack].defined ? kActAttack : kActIdle;
    double t0 = act == kActBuild && L.anims[kActBuild].defined && !L.anims[kActBuild].loop
                    ? time_ - double(std::clamp(o.build, 0.0f, 1.0f)) * L.anims[kActBuild].count / std::max(0.01f, L.anims[kActBuild].fps)
                    : -double(o.entity.index % 97) * 0.37;   // desynchronise identical units
    if(o.parented&&rules_&&dynamicDeformationMesh(rules_->types[o.modelType()].view["sprite"]["deformation"])){
        SpriteLook custom=L;
        custom.meshFrame=o.parentFrame;
        if(overrideMesh)custom.deformation=*overrideMesh;
        const float alpha=std::clamp(o.fade,0.f,1.f)*(fx?std::clamp(fx->opacity(),0.f,1.f):1.f);
        if(alpha>0)emit(custom,o.pos,o.facing,act,t0,team,tint,false,alpha,&L,o.hp);
        return;
    }
    if(overrideMesh&&L.mode!=SpriteLook::Ground){
        SpriteLook custom=L;
        custom.deformation=*overrideMesh;
        if(fx){custom.width*=fx->scale(0);custom.height*=fx->scale(1);}
        const float alpha=std::clamp(o.fade,0.f,1.f)*(fx?std::clamp(fx->opacity(),0.f,1.f):1.f);
        if(alpha>0&&custom.width>0&&custom.height>0)
            emit(custom,ground,o.facing,act,t0,team,tint,false,alpha,&L,o.hp);
        return;
    }
    if (fx) {   // view.entity_fx: width (x) / height (y) scale, opacity
        const float a = std::clamp(fx->opacity(), 0.0f, 1.0f) * std::clamp(o.fade, 0.0f, 1.0f);
        if (a <= 0 || fx->scale(0) <= 0 || fx->scale(1) <= 0) return;
        if (fx->scale(0) != 1 || fx->scale(1) != 1) {
            SpriteLook S = L;
            S.width *= fx->scale(0); S.height *= fx->scale(1);
            emit(S, ground, o.facing, act, t0, team, tint, false, a, &L,o.hp);
            return;
        }
        emit(L, ground, o.facing, act, t0, team, tint, false, a, &L,o.hp);
        return;
    }
    emit(L, ground, o.facing, act, t0, team, tint, false, std::clamp(o.fade, 0.0f, 1.0f), &L,o.hp);   // route end fade
}

void Rts2DView::endFrame(const MapGrid&) {
    seen_.expire(frame_, [&](const SpriteHistory::Sample& s) {
        if (s.visible && hasSprite(s.type) && looks_[s.type].anims[kActDie].defined) corpses_.push_back({s.type, s.owner, s.pos, s.facing, time_});
    });
    for (auto it = corpses_.begin(); it != corpses_.end();) {
        const SpriteLook& L = looks_[it->type];
        const auto& an = L.anims[kActDie];
        double len = an.count / std::max(0.01, double(an.fps)), age = time_ - it->start;
        if (age > len + L.corpseTime + 1.0) { it = corpses_.erase(it); continue; }
        float fade = age < len + L.corpseTime ? 1.0f : float(1.0 - (age - len - L.corpseTime));
        float4 tc = GameView::playerColor(it->owner);
        emit(L, it->pos, it->facing, kActDie, it->start, L.team ? rgbaf({tc.x, tc.y, tc.z, 1}) : 0, rgba(255, 255, 255), true, fade, &L,0.f);
        ++it;
    }
    if (corpses_.size() > 256) corpses_.erase(corpses_.begin(), corpses_.begin() + 64);
}

// Light at which a lit sprite shows its painted colours: flat ground under the default day sun
// (Renderer3D's Lighting defaults), so presets / night / dusk tint sprites like the terrain.
static float3 referenceLight() {
    const Lighting d;
    const float3 L = normalize(d.sunDir);
    const float3 sky{d.skyColor.x * d.skyColor.x, d.skyColor.y * d.skyColor.y, d.skyColor.z * d.skyColor.z};
    const float3 sun{d.sunColor.x * d.sunColor.x, d.sunColor.y * d.sunColor.y, d.sunColor.z * d.sunColor.z};
    return sky + sun * (d.sunIntensity * std::max(L.y, 0.0f));
}

void Rts2DView::submit(Renderer3D& r, const MapGrid& grid, float lh) {
    if (!ready_) return;
    if(preparingFrame_) {
        refreshTiles(*resourceDevice_,grid,lh);
        batch_.prepareFrameUploads(*resourceDevice_);
        preparedGpuFrame_=true;
    }
    const bool prepared=preparedGpuFrame_;
    // NEMI_SPRITE_STATS=1: quads / shadow casters / CPU time of the sprite queueing, every 60 frames
    static const bool printStats = std::getenv("NEMI_SPRITE_STATS") != nullptr;
    if (printStats && frame_ % 60 == 0) {
        std::fprintf(stderr, "[sprites] quads %zu casters %zu cpu %.2f ms/frame\n", batch_.size(), batch_.casterCount(), cpuMs_ / 60.0);
        cpuMs_ = 0;
    }
    if (batch_.casterCount() > 0 && r.shadowQuality() != ShadowQuality::Off)
        r.drawCustomShadow([this, &r](gfx::Device& dev) { batch_.flushCasters(dev, r.lightViewProj()); });
    // A 2D owner exists even in a wholly 3D game. Do not enqueue an
    // opaque callback for an absent tile surface: it is not geometry and
    // would falsely invalidate complete-scene Hybrid AO coverage.
    // Keep a pending tile refresh or an existing mesh on the normal path.
    const bool tileSurface=hasTiles()||tileMesh_.vb.valid();
    // Real sprite/tile geometry has no certified triangle/alpha AO provider
    // yet, including corpse sprites after the last live sprite despawns.
    if(tileSurface||batch_.size()!=0)r.rejectAutomaticOpaqueAoSource();
    // tile ground precedes open water.
    if(tileSurface)r.drawCustomOpaque([this, &r, &grid, lh, prepared](gfx::Device& dev) {
        if(!prepared)refreshTiles(dev, grid, lh);
        r.lights.bind(2,1);
        SpriteLighting lighting;
        lighting.bind=[&r]{ r.bindLitFrame(); };
        lighting.ref=referenceLight();
        lighting.receiveShadows=r.shadowQuality()>=ShadowQuality::Medium;
        if (tileMesh_.vb.valid() && atlas_.valid()) batch_.drawMesh(dev, tileMesh_, atlas_.tex, r.viewProj(), defaults_.lit ? &lighting : nullptr);
    });
    if(batch_.size()!=0)r.drawCustom([this, &r, &grid, lh, prepared](gfx::Device& dev) {
        if(!prepared)refreshTiles(dev, grid, lh);
        r.lights.bind(2, 1);   // unlit sprites: day/night tint + light map (lighting agent); the lit path rebinds its frame
        SpriteLighting lighting;
        lighting.bind = [&r] { r.bindLitFrame(); };
        lighting.ref = referenceLight();
        // receiving sun shadows costs a PCF lookup per sprite pixel: Medium and up
        lighting.receiveShadows = r.shadowQuality() >= ShadowQuality::Medium;

        batch_.flush(dev, r.viewProj(), &lighting);
    });
}

// LENS: re-encode the current sprite batch for another camera.
// This is a render-only path: no animated sprite state, corpse transitions,
// terrain tile rebuilds or visibility updates run a second time.
void Rts2DView::submitPrepared(Renderer3D& r) {
    if(!ready_)return;
    // Rebuild draw-only quads for this camera. No ECS state, corpse lifetime,
    // animation clocks or producer callbacks are modified.
    const SpriteView seen=viewOf(r.camera(),r.lighting.sunDir,r.shadowQuality());
    const bool reusable=secondaryGeometryValid_ && std::memcmp(&secondaryView_,&seen,sizeof seen)==0;
    if (!reusable) {
        secondaryBatch_.begin();
        // Restore primary camera state even if sprite geometry allocation or
        // a texture/atlas callback throws. The temporary state is never
        // allowed to leak into a subsequent primary or secondary view.
        struct RestoreCamera {
            Rts2DView& self;
            SpriteView view;
            ~RestoreCamera() noexcept {
                self.emittingBatch_=&self.batch_;
                self.replayingPrepared_=false;
                self.view_=view;
            }
        } restore{*this,view_};
        view_=seen;
        replayingPrepared_=true;
        emittingBatch_=&secondaryBatch_;
        for(const auto& packet:preparedSprites_) {
            if(!packet.look)continue;
            if(!packet.meshFrame&&packet.width==packet.look->width && packet.height==packet.look->height && packet.deformation==packet.look->deformation) {
                emit(*packet.look,packet.ground,packet.facing,packet.action,
                     packet.startTime,packet.team,packet.tint,packet.corpse,packet.fade,packet.look,packet.hp);
            } else {
                // Keep the exact immutable override sampled for the primary camera.
                // Construct this inexpensive temporary only when necessary.
                SpriteLook scaled=*packet.look;
                scaled.meshFrame=packet.meshFrame;
                scaled.deformation=packet.deformation;
                scaled.width=packet.width;
                scaled.height=packet.height;
                emit(scaled,packet.ground,packet.facing,packet.action,
                     packet.startTime,packet.team,packet.tint,packet.corpse,packet.fade,packet.look,packet.hp);
            }
        }
        // Primary state is restored by RestoreCamera at scope exit.
        secondaryView_=seen;
        secondaryGeometryValid_=true;
    }
    if(secondaryBatch_.casterCount()>0 && r.shadowQuality()!=ShadowQuality::Off)
        r.drawCustomShadow([this,&r](gfx::Device& dev) {
            secondaryBatch_.flushCasters(dev,r.lightViewProj());
        });
    const bool tileSurface=hasTiles()||tileMesh_.vb.valid();
    if(tileSurface||secondaryBatch_.size()!=0)r.rejectAutomaticOpaqueAoSource();
    if(tileSurface)r.drawCustomOpaque([this,&r](gfx::Device& dev) {
        r.lights.bind(2,1);
        SpriteLighting light;
        light.bind=[&r]{r.bindLitFrame();};
        light.ref=referenceLight();
        light.receiveShadows=r.shadowQuality()>=ShadowQuality::Medium;
        if(tileMesh_.vb.valid()&&atlas_.valid())
            batch_.drawMesh(dev,tileMesh_,atlas_.tex,r.viewProj(),
                            defaults_.lit?&light:nullptr);
    });
    if(secondaryBatch_.size()!=0)r.drawCustom([this,&r](gfx::Device& dev) {
        r.lights.bind(2,1);
        SpriteLighting light;
        light.bind=[&r]{r.bindLitFrame();};
        light.ref=referenceLight();
        light.receiveShadows=r.shadowQuality()>=ShadowQuality::Medium;
        secondaryBatch_.flush(dev,r.viewProj(),&light);
    });
}

} // namespace nemi::game
