#pragma once
#include "apps/editor/core/Workspace.h"
#include "engine/world/TerraWeaveGeometryClipmapManifest.h"

namespace aiverse::editor {
inline void registerTerraWeaveClipmapOps(Workspace& ws) {
    auto key = [&ws]() { return ws.map.data.worldSpace ? "world" : "streamedWorld"; };
    auto inspect = [&ws,key](const Json&) {
        const Json& manifest = ws.map.data.extra[key()];
        const auto settings = world::geometryClipmapFromManifest(manifest);
        Json result = Json::object();
        result.set("map", Json::string(ws.map.path));
        result.set("manifestKey", Json::string(key()));
        result.set("asyncWorld", Json::fromBool(manifest.getBool("async")));
        result.set("authored", Json::fromBool(settings.has_value()));
        const render::GeometryClipmapSettings topology = settings ? settings->topology : render::GeometryClipmapSettings{};
        const auto mode = settings ? settings->mode : render::GeometryClipmapRouteMode::Disabled;
        result.set("mode", Json::string(mode == render::GeometryClipmapRouteMode::PreferClipmap ? "preferClipmap" : mode == render::GeometryClipmapRouteMode::Auto ? "auto" : "disabled"));
        result.set("quarterCells", Json::number(int64_t(topology.quarterCells)));
        result.set("levels", Json::number(int64_t(topology.levels)));
        result.set("baseSpacingCm", Json::number(int64_t(topology.baseSpacingCm)));
        return result;
    };
    ws.registerOp({"terraweave_clipmap_get", "Inspect the current map's WorldScene clipmap declaration and topology.",
        Json::parse(R"({"type":"object","properties":{}})"), inspect});
    const auto schema = Json::parse(R"({"type":"object","properties":{"expectedMap":{"type":"string"},"mode":{"type":"string","enum":["disabled","auto","preferClipmap"]},"quarterCells":{"type":"integer","enum":[4,8,16,32,64]},"levels":{"type":"integer","minimum":1,"maximum":16},"baseSpacingCm":{"type":"integer","minimum":1,"maximum":1000000},"clear":{"type":"boolean"}},"additionalProperties":false})");
    ws.registerOp({"terraweave_clipmap_set", "Patch the current map's WorldScene clipmap settings or clear its declaration. Undoable; save with map_save.", schema,
        [&ws,inspect,key](const Json& args) {
            if (ws.map.path.empty() || (args.has("expectedMap") && args.getStr("expectedMap") != ws.map.path))
                throw std::invalid_argument("Clipmap edit requires the selected map");
            const Json& original = ws.map.data.extra[key()];
            if (!original.isNull() && !original.isObject()) throw JsonError("Invalid WorldScene manifest");
            auto manifest = original.isNull() ? Json::object() : original;
            const auto* name = world::geometryClipmapKey;
            bool edits = false;
            for (const auto& [field, value] : args.members()) {
                if (field == "expectedMap" || field == "clear") continue;
                if (field != "mode" && field != "quarterCells" && field != "levels" && field != "baseSpacingCm")
                    throw JsonError("Unknown clipmap field: " + field);
                edits = true;
                if (!manifest.has(name)) {
                    auto block = Json::object();
                    block.set("mode", Json::string("disabled"));
                    manifest.set(name, std::move(block));
                }
                manifest.find(name)->set(field, value);
            }
            if (args.has("clear") && args["clear"].type() != Json::Type::Bool) throw JsonError("clear must be boolean");
            if (args.getBool("clear")) {
                if (edits) throw JsonError("Clear and patch must be separate edits");
                if (!manifest.erase(name)) return inspect(args);
            } else if (!edits) return inspect(args);
            (void)world::geometryClipmapFromManifest(manifest);
            if (manifest != original) {
                ws.map.beginEdit();
                ws.map.data.extra.set(key(), manifest);
                ws.map.touched();
                ws.note({Change::Map,0,0,-1,-1,-1,"Terrain clipmap settings changed"});
            }
            return inspect(args);
        }});
}
} // namespace aiverse::editor
