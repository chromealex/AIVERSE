#pragma once
#include <chrono>
#include "StudioTerrainGeometry.h"
#include "StudioWindPreview.h"
#include "apps/editor/core/PhysisOverlayTiles.h"
#include "apps/editor/PhysisNaturePreview.h"
#include "apps/editor/core/PhysisDiagnosticFrame.h"

namespace nemi::studio {

struct StudioNaturePreview {
    std::string epoch;
    std::uint64_t revision;
    std::uint64_t ignitionRevision=0;
    bool showNature=true;
    bool forestEnabled=false;
    bool hierarchical=true;
    std::string treeGeometry="auto";
    bool forestHorizon=false;
    float forestLodScale=1;
    bool forestFramed=false;
    render::wind::WindDebugView forestMask=render::wind::WindDebugView::Off;
    bool commandPlaying=false;
    std::chrono::steady_clock::time_point commandTime{};
    float yaw=.6f,pitch=.55f,distance=0;
    editor::PhysisSceneOverlayState overlay;
    Json presentation=Json::object();
    fx::ParticleSystem particles;
    editor::PhysisNaturePreview preview;

    StudioNaturePreview(std::string scope, const editor::MapDoc& map, float levelHeight,
                       editor::PhysisNaturePreviewSettings settings,bool privateWorld=true)
        : epoch(std::move(scope)), revision(map.revision) {
        distance=std::clamp(float(std::max(map.data.w,map.data.h))*.9f,8.f,50.f);
        preview.settings=settings;
        preview.settings.enabled=true;
        if (!privateWorld) return;
        preview.setWater(editor::AuthoredWaterQuery::fromDoc(map));
        preview.prepareSource(particles,map,nullptr,[&](float x,float z) {
            return terrainPreviewHeight(map.data,x,z,levelHeight);
        });
    }

    Json displayStatus() const {
        auto status=presentation;
        status.set("horizon",Json::fromBool(forestHorizon));
        status.set("lodScale",Json::number(double(forestLodScale)));
        status.set("treeGeometry",Json::string(treeGeometry));
        status.set("hierarchical",Json::fromBool(hierarchical));
        status.set("forestMask",Json::string(windDebugName(forestMask)));
        status.set("forest",Json::fromBool(forestEnabled));
        status.set("overlayRadius",Json::number(int64_t(overlay.radiusCells)));
        status.set("overlayStride",Json::number(int64_t(overlay.stride)));
        status.set("overlayAlpha",Json::number(double(overlay.alpha)));
        status.set("overlayVolumes",Json::fromBool(overlay.drawVolumes));
        status.set("fieldOverlay",Json::fromBool(overlay.enabled));
        status.set("igniteOnClick",Json::fromBool(preview.settings.igniteOnClick));
        status.set("quality",Json::number(int64_t(preview.settings.grassQuality)));
        status.set("volume",Json::number(double(preview.settings.volume)));
        status.set("grass",Json::fromBool(preview.settings.grass));
        status.set("flames",Json::fromBool(preview.settings.flames));
        status.set("sound",Json::fromBool(preview.settings.sound));
        return status;
    }

    void setDisplay(const Json& params) {
        const Json given=natureStep("display","patch",params); // only what was given, and right
        const auto flag=[&](const char* key,bool& to){if(given.has(key))to=given.getBool(key);};
        const auto whole=[&](const char* key,int& to){if(given.has(key))to=int(given.getInt(key));};
        const auto number=[&](const char* key,float& to){if(given.has(key))to=float(given[key].toDouble());};
        if (given.has("forestMask")) forestMask=render::wind::WindDebugView(given.getInt("forestMask"));
        treeGeometry=given.getStr("treeGeometry",treeGeometry);
        flag("hierarchical",hierarchical);
        number("lodScale",forestLodScale);
        flag("horizon",forestHorizon);
        flag("forest",forestEnabled);
        if (given.has("forest") && forestEnabled && !forestFramed) {
            // Start above the canopy, within the near forest preview's culling range.
            distance=std::max(distance,48.f);
            pitch=std::max(pitch,1.25f);
            forestFramed=true;
        }
        whole("overlayRadius",overlay.radiusCells);
        whole("overlayStride",overlay.stride);
        number("overlayAlpha",overlay.alpha);
        flag("overlayVolumes",overlay.drawVolumes);
        flag("fieldOverlay",overlay.enabled);
        int layer=int(overlay.layer),palette=int(overlay.palette);
        whole("layer",layer);
        whole("palette",palette);
        if (layer!=int(overlay.layer) || palette!=int(overlay.palette)) overlay.dirty=true;
        overlay.layer=static_cast<physis::DiagnosticLayer>(layer);
        overlay.palette=static_cast<physis::DebugPalette>(palette);
        whole("quality",preview.settings.grassQuality);
        number("volume",preview.settings.volume);
        flag("igniteOnClick",preview.settings.igniteOnClick);
        flag("grass",preview.settings.grass);
        flag("flames",preview.settings.flames);
        flag("sound",preview.settings.sound);
    }

    Json read(const Json& params) const {
        auto frame=editor::readPhysisGameFrame(preview.previewWorld(),params);
        if (!frame.getBool("active")) return frame;
        frame.set("presentation",displayStatus());
        Json wind=Json::object();
        wind.set("speed",Json::number(double(preview.settings.windSpeed)));
        wind.set("direction",Json::number(double(preview.settings.windDirectionDeg)));
        frame.set("previewWind",std::move(wind));
        const auto& config=preview.previewWorld()->resourceConst<physis::State>()->settings;
        Json grid=Json::object();
        grid.set("requestedMeters",Json::number(int64_t(preview.settings.previewCellMeters)));
        grid.set("shoreSand",Json::number(double(preview.settings.shoreSandMeters)));
        grid.set("humidity",Json::number(double(preview.settings.humidity)));
        grid.set("mapAvailable",Json::fromBool(preview.hasAuthoredGrid()));
        grid.set("meters",Json::number(int64_t(config.cellSizeMeters)));
        grid.set("width",Json::number(int64_t(config.width)));
        grid.set("height",Json::number(int64_t(config.height)));
        grid.set("baseHumidity",Json::number(config.baseHumidity));
        frame.set("previewGrid",std::move(grid));
        return frame;
    }

    Json apply(const std::string& action,const Json& params) {
        auto frame=read(params);
        if (action=="view") return frame;
        if (action=="step" || action=="step60") {
            preview.advance(action=="step"?1:60);
        } else if (action=="playback") {
            const Json given=fledge::editorStep("studio_nature","playback",params)["result"];
            preview.settings.speed=float(given[1].toDouble());
            preview.advanceElapsed(float(given[0].toDouble()));
        } else if (action=="wind") {
            const Json given=fledge::editorStep("studio_nature","breeze",params)["result"];
            preview.settings.windSpeed=float(given[0].toDouble());
            preview.settings.windDirectionDeg=float(given[1].toDouble());
            preview.applyWindSettings();
            overlay.dirty=true;
        } else if (action=="presentation") {
            setDisplay(params);
        } else if (action=="ignite") {
            if (!frame["cell"].getBool("available")) throw std::runtime_error("Select a PHYSIS cell first.");
            const auto* state=preview.previewWorld()->resourceConst<physis::State>();
            const float meters=float(state->settings.cellSizeMeters);
            std::string reason;
            if (!preview.ignite((params.getInt("cellX")+.5f)*meters,(params.getInt("cellZ")+.5f)*meters,&reason))
                throw std::runtime_error(reason);
            ++ignitionRevision;
        } else {
            throw std::runtime_error("Unknown nature preview action");
        }
        return read(params);
    }
};

} // namespace nemi::studio
