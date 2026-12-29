#include "RoadKit.h"
#include "engine/fledge/RoadPaint.h"
#include "engine/roads/fledge/RoadLooks.h"

namespace nemi::roads::roadkit {

using namespace render;

Image texture(int mat, int size) {
    Image img;
    img.rgba = fledge::roadTile(mat, size);
    if (img.rgba.empty()) return img;
    img.name = "#road-kit-" + std::to_string(mat);
    img.width = img.height = size;
    img.repeat = true;
    return img;
}

std::vector<uint32_t> markingAtlas(int cell) { return fledge::roadMarks(cell); }
std::vector<uint32_t> vergeAtlas(int cell) { return fledge::roadVerges(cell); }

Image roadSurface(const RoadTypeDef& t, int variant) {
    fledge::RoadStrip road;
    for (const auto& lane : t.forward) {
        road.lanes.forward.push_back(float(lane.width.toDouble()));
        road.lanes.forwardUse.push_back(int32_t(lane.use));
    }
    for (const auto& lane : t.backward) {
        road.lanes.backward.push_back(float(lane.width.toDouble()));
        road.lanes.backwardUse.push_back(int32_t(lane.use));
    }
    road.median = float(t.median.toDouble());
    road.left = float(t.carriageway(-1).toDouble());
    road.right = float(t.carriageway(1).toDouble());
    road.surface = int(t.surface);
    road.centre = int(t.centre);
    road.laneLines = t.laneLines;
    road.medianCurb = t.look["median"].getBool("curb", false);
    Image img;
    img.rgba = fledge::roadStrip(road, variant);
    img.name = "#road-surface-" + t.id + "-" + std::to_string(variant);
    img.height = img.rgba.empty() ? 0 : 256;
    img.width = int(img.rgba.size() / (256 * 4));
    img.repeat = true;
    return img;
}

Material material(int mat) {
    const fledge::RoadStuff look = fledge::roadStuff(mat);
    Material m;
    m.name = fledge::roadStuffName(mat);
    m.baseColor = {look.color[0], look.color[1], look.color[2], look.color[3]};
    m.roughness = look.roughness;
    m.metallic = look.metallic;
    m.emissive = {look.light[0], look.light[1], look.light[2]};
    m.emissiveStrength = look.lightStrength;
    m.vertexColors = look.tinted;
    m.castShadow = look.shadow;
    if (look.seeThrough) m.alpha = AlphaMode::Blend;
    return m;
}

} // namespace nemi::roads::roadkit
