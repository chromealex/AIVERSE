#pragma once

#include "apps/editor/core/OverlayPreviewGrid.h"
#include "StudioDocumentIds.h"
#include "StudioSession.h"
#include "apps/editor/core/OverlayPreviewTerritory.h"
#include "engine/view/game/GameView.h"
#include "engine/view/game/PlanarMinimap.h"
#include "apps/editor/core/BrandingOps.h"
#include "apps/editor/fledge/EditorOps.h"
#include "StudioOverlayImages.h"
#include <set>

namespace nemi::studio {

inline void registerStudioOverlayPlan(StudioSession& session, StudioPngEncoder encode, std::function<void(const Json&, bool)> notify) {
    auto& ws = session.workspace();
    Json schema;
    for (const auto& op : ws.ops()) if (op.name == "overlay_preview") { schema = op.schema; break; }
    schema.member("properties").set("reveal", Json::parse(R"({"type":"boolean"})"));
    schema.member("properties").set("entry", Json::parse(R"({"type":"object","properties":{"id":{"type":"string"},"visible":{"type":"boolean"}},"required":["id","visible"]})"));
    ws.registerOp({"overlay_preview", "Show project overlays in the HTML Overlays panel. Supply ids, a structure type or map coordinates. off clears the preview. Empty arguments read the current selection.",
        schema, [&session, notify = std::move(notify), state = Json::object()](const Json& patch) mutable {
            const auto& ws = session.workspace();
            if (ws.project.dir.empty()) throw std::runtime_error("Open a project first");
            const auto& rules = ws.project.rules;
            Json asked = Json::object(), structures = Json::array(), size = Json::array();
            for (const auto& type : rules.types) if (type.structure) structures.push(Json::string(type.id));
            size.push(Json::number(int64_t(ws.map.data.w)));
            size.push(Json::number(int64_t(ws.map.data.h)));
            asked.set("state", state);
            asked.set("patch", patch);
            asked.set("epoch", Json::string(session.graphDocumentScope().getStr("epoch")));
            asked.set("structures", std::move(structures));
            asked.set("size", std::move(size));
            if (patch.has("ids") || patch.has("entry")) {
                Json allowed = Json::array();
                for (const auto& def : game::loadOverlaySet(rules, ws.project.rulesJson["overlays"], ws.project.manifest["overlays"]).defs) allowed.push(Json::string(def.id));
                asked.set("allowed", std::move(allowed));
            }
            state = fledge::editorStep("studio_overlays", "next", asked)["result"];
            if (!patch.size()) return state;
            notify(state, patch.getBool("reveal", true) && !patch.getBool("off"));
            return state;
        }, true});
    ws.registerOp({"overlay_plan_preview", "Preview ground, screen and minimap overlay definitions in project draw order on the map plan.",
        Json::parse(R"({"properties":{"ids":{"type":"array","items":{"type":"string"}},"placeType":{"type":"string"},"x":{"type":"number"},"z":{"type":"number"}}})"),
        [&ws, &session, encode](const Json& args) {
            const auto& map = ws.map.data;
            const auto& project = ws.project;
            const auto& rules = project.rules;
            if (ws.project.dir.empty()) throw std::runtime_error("Open a project first");
            auto set = game::loadOverlaySet(rules, project.rulesJson["overlays"], project.manifest["overlays"]);
            Json result = Json::object(), catalog = Json::array();
            std::set<std::string> ids;
            if (args.has("ids") && !args["ids"].isArray()) throw std::runtime_error("ids must be an array");
            for (const auto& id : args["ids"].items()) ids.insert(id.str());
            game::OverlaySet selected;
            std::vector<std::string> forced;
            for (const auto& def : set.defs) {
                catalog.push(Json::string(def.id));
                if (ids.erase(def.id)) { selected.defs.push_back(def); forced.push_back(def.id); }
            }
            if (!ids.empty()) throw std::runtime_error("Unavailable preview overlay: " + *ids.begin());
            result.set("catalog", catalog);
            if (selected.defs.empty()) return result;
            if (map.w <= 0 || map.h <= 0 || map.worldSpace || map.planet()) throw std::runtime_error("Open a planar tile map");
            auto coord = [&](const char* key, int extent) {
                if (!args.has(key)) return float(extent) * 0.5f;
                const double v = args[key].toDouble();
                if (!args[key].isNumber() || !std::isfinite(v) || v < 0 || v >= extent)
                    throw std::runtime_error(std::string(key) + " must be inside the map");
                return float(v);
            };
            game::OverlayContext context;
            context.player = 1;
            context.hasCursor = true;
            context.cursor = {coord("x", map.w), 0, coord("z", map.h)};
            context.preview = &forced;
            context.areas = &map.extra["areas"];
            game::MapGrid grid;
            grid.init(map.w, map.h);
            for (size_t i = 0; i < grid.flags.size(); ++i) editor::copyPreviewCell(map, rules, i, grid, i);
            editor::fillPreviewTerritory(map, rules, grid);
            if (!args.getStr("placeType").empty()) {
                const int idx = rules.findType(args.getStr("placeType"));
                if (idx < 0 || !rules.types[size_t(idx)].structure) throw std::runtime_error("Choose a structure type");
                const auto& type = rules.types[size_t(idx)];
                context.placeType = idx;
                context.placeAt = {editor::snapPlacementCenter(context.cursor.x, type.footprintW), 0,
                                   editor::snapPlacementCenter(context.cursor.z, type.footprintH)};
                context.placeOk = grid.areaBuildable(int(std::floor(context.placeAt.x-type.footprintW*.5f+.01f)),
                    int(std::floor(context.placeAt.z-type.footprintH*.5f+.01f)), type.footprintW, type.footprintH);
            }
            game::GameScene scene;
            Json objects = Json::array();
            size_t hovered = map.entities.size();
            float nearest = 1.0f;
            std::set<int> selectedEntities, hiddenEntities;
            for (const auto& id : session.selectedObjectIds()) selectedEntities.insert(studioMapEntityIndex(id, ws.map));
            for (const auto& id : session.hiddenIds()) hiddenEntities.insert(studioMapEntityIndex(id, ws.map));
            for (size_t i = 0; i < map.entities.size(); ++i) {
                if (hiddenEntities.count(int(i))) continue;
                const auto& e = map.entities[i];
                const int idx = rules.findType(e.type);
                if (idx < 0) continue;
                game::SceneObject o;
                o.type = uint16_t(idx); o.owner = e.owner < 0 ? game::kHostileNeutral : uint8_t(std::clamp(e.owner, 0, 16)); o.pos = {e.x, 0, e.z};
                o.selected = selectedEntities.count(int(i)) != 0;
                o.garrison = rules.types[size_t(idx)].garrisonMax > 0 ? std::max(0, int(e.garrison)) : -1;
                const float dx = e.x-context.cursor.x, dz = e.z-context.cursor.z;
                const float distance = dx*dx + dz*dz;
                if (distance < nearest) { nearest = distance; hovered = scene.objects.size(); }
                scene.objects.push_back(o);
                Json point = Json::array();
                point.push(Json::number(double(e.x))); point.push(Json::number(double(e.z)));
                objects.push(point);
            }
            if (hovered < scene.objects.size()) scene.objects[hovered].hovered = true;
            const bool minimap = std::any_of(selected.defs.begin(), selected.defs.end(), [](const auto& def) {
                return def.style.space == game::OvSpace::Minimap;
            });
            game::GameOverlays overlays;
            overlays.initPrepared(rules, std::move(selected), ws.project.dir);
            overlays.setContext(context);
            Json primitives = Json::array(), screen;
            for (const auto& primitive : overlays.groundPlan(scene, grid, 1.0, &screen)) {
                Json item = Json::array();
                item.push(Json::number(int64_t(primitive.color)));
                auto point = [&](render::float3 p) { item.push(Json::number(double(p.x))); item.push(Json::number(double(p.z))); };
                point(primitive.a); point(primitive.b);
                if (primitive.triangle) point(primitive.c);
                primitives.push(item);
            }
            result.set("width", Json::number(int64_t(map.w)));
            result.set("height", Json::number(int64_t(map.h)));
            // Bound the context image independently of the full-resolution predicate grid.
            const int stride = std::max(1, (std::max(map.w, map.h) + 95) / 96);
            Json terrain = Json::array();
            for (int z = 0; z < map.h; z += stride) {
                std::string row;
                for (int x = 0; x < map.w; x += stride) row += map.cells[size_t(z * map.w + x)];
                terrain.push(Json::string(row));
            }
            if (minimap) {
                const auto background = map.extra.getStr("minimapBackground", project.manifest.getStr("minimapBackground"));
                std::string bytes;
                std::vector<uint8_t> image;
                int iw = 0, ih = 0;
                if (!readStudioOverlayAsset(project.dir, background, bytes) || !render::decodeImage(bytes, iw, ih, image)) iw = ih = 0;
                // Same bounds, frame and raster as the game HUD (apps/client/Minimap.cpp).
                const auto layout = game::minimap::resolveLayout(map.extra, project.manifest, map.w, map.h);
                const auto raster = game::minimap::build(grid, layout, image, iw, ih);
                std::vector<uint32_t> pixels;
                game::minimap::rasterize(raster, grid, rules, scene, nullptr, &overlays.minimapMarks(), nullptr, pixels);
                const int width = raster.width, height = raster.height;
                std::vector<uint8_t> rgba;
                rgba.reserve(pixels.size()*4);
                for (auto pixel : pixels)
                    for (int shift : {0, 8, 16, 24}) rgba.push_back(uint8_t(pixel >> shift));
                result.set("minimap", Json::string("data:image/png;base64," +
                    editor::base64Encode(encode(rgba, width, height))));
            }
            result.set("terrain", terrain);
            studioOverlayImages(project.dir, screen, result, encode);
            result.set("stride", Json::number(int64_t(stride)));
            result.set("objects", objects);
            result.set("primitives", primitives);
            return result;
        }, true});
}

} // namespace nemi::studio
