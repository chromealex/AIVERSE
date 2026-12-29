#include "TerraWeaveOps.h"
#include "TerraWeaveRecipe.h"
#include "Workspace.h"
#include "engine/world/TerraWeaveEarthworks.h"
#include "engine/world/TerraWeaveGeometryClipmapManifest.h"
#include "engine/world/TerraWeaveGrassSpeciesJson.h"
#include "engine/world/TerraWeaveLayer.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace nemi::editor {
namespace {
using terraweave::EarthworkMode;

Json whole(int64_t n) { return Json::number(n); }

Json heights(const Json& with) {
    const auto recipe = readTerraWeaveRecipe(with["recipe"]);
    const auto& at = with["places"].items();
    Json out = Json::array();
    for (size_t i = 0; i + 1 < at.size(); i += 2) out.push(whole(terraweave::heightAtCm(recipe.terrain, at[i].integer(), at[i + 1].integer())));
    return out;
}

// Hills instead of what the map has. `before` has the recipe of the hills that are there now: then only these go and what somebody has built
// on them moves along. The map does not change before all of it is ready.
Json generate(MapDoc& map, const Json& with) {
    MapData& d = map.data;
    const int w = d.w, h = d.h;
    if (d.planet()) throw std::invalid_argument("TerraWeave flat MapDoc adapter does not support planets");
    const auto made = readTerraWeaveRecipe(with["recipe"]);
    Json out = Json::object(), recipe = with["recipe"];
    std::string mark;
    if (const Json& before = with["before"]; before.isObject()) {
        const auto old = readTerraWeaveRecipe(before);
        const auto previous = terraweave::generateLegacyCorners(old.terrain, w, h, old.origin);
        if (terraweave::legacyBaseFingerprint(previous, w, h) != before.getStr("baseFingerprint"))
            throw std::invalid_argument("TerraWeave previous recipe fingerprint changed; refusing to lose authored edits");
        const auto next = terraweave::generateLegacyCorners(made.terrain, w, h, made.origin);
        mark = terraweave::legacyBaseFingerprint(next, w, h);
        if ((d.detailScale > 0 && d.detail.empty()) || (d.detailScale == 0 && (!d.detail.empty() || !d.detailSplat.empty())) ||
            (!d.detailSplat.empty() && d.detailSplat.size() != d.detail.size() * 4))
            throw std::invalid_argument("TerraWeave rebase: inconsistent detail/splat layers");
        auto moved = terraweave::rebaseLegacyHeightfield(d.corners, d.detail, w, h, d.detailScale, previous, next);
        Json kept = Json::object();
        kept.set("preservedAuthoredCorners", whole(int64_t(moved.authoredCorners)));
        kept.set("shiftedCorners", whole(int64_t(moved.shiftedCorners)));
        kept.set("shiftedDetail", whole(int64_t(moved.shiftedDetail)));
        kept.set("preservedDetail", Json::fromBool(!d.detail.empty()));
        out.set("moved", std::move(kept));
        map.beginEdit();
        d.corners = std::move(moved.corners);
        if (!d.detail.empty()) d.detail = std::move(moved.detail);
    } else {
        // The renderer takes the fine heights first, so they would hide the new hills.
        if (!with.getBool("overwrite") && (!d.corners.empty() || (d.detailScale > 0 && !d.detail.empty())))
            throw std::invalid_argument("TerraWeave refuses to overwrite authored terrain/detail");
        auto corners = terraweave::generateLegacyCorners(made.terrain, w, h, made.origin);
        mark = terraweave::legacyBaseFingerprint(corners, w, h);
        map.beginEdit();
        d.corners = std::move(corners);
        d.detailScale = 0;
        d.detail.clear();
        d.detailSplat.clear();
        d.detailFile.clear();
    }
    recipe.set("baseFingerprint", Json::string(mark));
    d.extra.set("terraweave", std::move(recipe));
    map.touched();
    out.set("corners", whole(int64_t(d.corners.size())));
    out.set("revision", whole(int64_t(map.revision)));
    return out;
}

// Corners of a map are sixteenths of a metre.
int16_t cornerOf(int32_t cm) {
    const int64_t scaled = int64_t(cm) * 16, value = (scaled >= 0 ? scaled + 50 : scaled - 50) / 100;
    if (value < std::numeric_limits<int16_t>::min() || value > std::numeric_limits<int16_t>::max())
        throw std::out_of_range("TerraWeave Earthworks legacy R16 height");
    return int16_t(value);
}
int32_t cmOf(int16_t corner) {
    const int64_t cm = int64_t(corner) * 100;
    return int32_t((cm >= 0 ? cm + 8 : cm - 8) / 16);
}

Json dig(MapDoc& map, const Json& with) {
    MapData& d = map.data;
    const int64_t w = d.w, h = d.h, step = with.getInt("cell"), x0 = with.getInt("x0"), z0 = with.getInt("z0");
    if (d.corners.size() != size_t((w + 1) * (h + 1))) throw std::invalid_argument("TerraWeave Earthworks requires a complete heightfield");
    terraweave::EarthworksLayer layer(int32_t(step), [&](int64_t x, int64_t z) {
        return cmOf(d.corners[size_t(std::clamp<int64_t>((z - z0) / step, 0, h) * (w + 1) + std::clamp<int64_t>((x - x0) / step, 0, w))]);
    });
    const auto done = layer.sculpt({with.getInt("x"), with.getInt("z"), int32_t(with.getInt("radius")), int32_t(with.getInt("depth")),
                                    with.getBool("dig") ? EarthworkMode::Dig : EarthworkMode::Fill});
    auto corners = d.corners;
    int64_t changed = 0;
    for (const auto& edit : done.vertices) {
        const int64_t x = edit.vertex.x * step - x0, z = edit.vertex.z * step - z0;
        if (x < 0 || z < 0 || x > w * step || z > h * step) continue;
        int16_t& corner = corners[size_t(z / step * (w + 1) + x / step)];
        const int16_t next = cornerOf(edit.afterCm);
        changed += next != corner;
        corner = next;
    }
    Json out = Json::object();
    out.set("changed", whole(changed));
    if (!changed) return out;
    // The fine heights that somebody has painted go up and down with the corners.
    std::vector<int16_t> detail;
    if (!d.detail.empty()) detail = terraweave::rebaseLegacyHeightfield(d.corners, d.detail, d.w, d.h, d.detailScale, d.corners, corners).detail;
    map.beginEdit();
    d.corners = std::move(corners);
    if (!detail.empty()) d.detail = std::move(detail);
    map.touched();
    out.set("volume", whole(int64_t(std::min<uint64_t>(done.movedVolumeCm3, uint64_t(std::numeric_limits<int64_t>::max())))));
    out.set("revision", whole(int64_t(map.revision)));
    return out;
}

Json paint(const Json& with) {
    const auto loaded = readTerraWeaveSparse(with);
    terraweave::EarthworksLayer earth(loaded.soil.spacingCm, [base = loaded.baseHeightCm](int64_t, int64_t) { return base; }, loaded.soil.bedrockCm);
    earth.setSnapshot(loaded.soil);
    terraweave::SparseTerrainAuthoring painter(earth, loaded.chunkMetres);
    painter.restore(loaded.chunks);
    const std::string mode = with.getStr("mode");
    if (mode == "create") painter.ensure(with.getInt("x"), with.getInt("z"));
    else painter.paint({with.getInt("x"), with.getInt("z"), int32_t(with.getInt("radius")), int32_t(with.getInt("depth")),
                        mode == "raise" ? EarthworkMode::Fill : EarthworkMode::Dig});
    Json out = Json::object(), chunks = Json::array(), points = Json::array();
    for (const char* key : {"chunkMetres", "spacingCm", "baseHeightCm"}) out.set(key, with[key]);
    out.set("revision", whole(int64_t(earth.revision())));
    for (const auto& c : painter.chunks()) { chunks.push(whole(c.x)); chunks.push(whole(c.z)); }
    for (const auto& [at, height] : earth.overrides()) { points.push(whole(at.x)); points.push(whole(at.z)); points.push(whole(height)); }
    out.set("chunks", std::move(chunks));
    out.set("heights", std::move(points));
    return out;
}

Json rings(const Json& manifest) {
    using Mode = render::GeometryClipmapRouteMode;
    const auto found = world::geometryClipmapFromManifest(manifest);
    const auto grid = found ? found->topology : render::GeometryClipmapSettings{};
    const auto mode = found ? found->mode : Mode::Disabled;
    Json out = Json::object();
    out.set("authored", Json::fromBool(found.has_value()));
    out.set("mode", Json::string(mode == Mode::PreferClipmap ? "preferClipmap" : mode == Mode::Auto ? "auto" : "disabled"));
    out.set("quarterCells", whole(grid.quarterCells));
    out.set("levels", whole(grid.levels));
    out.set("baseSpacingCm", whole(grid.baseSpacingCm));
    return out;
}

} // namespace

std::optional<Json> terraWeaveAnswer(Workspace& ws, const std::string& what, const Json& with) {
    if (what == "terraweave.heights") return heights(with);
    if (what == "terraweave.generate") return generate(ws.map, with);
    if (what == "terraweave.dig") return dig(ws.map, with);
    if (what == "terraweave.paint") return paint(with);
    if (what == "terraweave.rings") return rings(with);
    if (what == "terraweave.meadow") { (void)terraweave::parseGrassMeadow(with); return Json::fromBool(true); }
    return {};
}

} // namespace nemi::editor
