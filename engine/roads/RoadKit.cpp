#include "RoadKit.h"
#include "RoadView.h"
#include "engine/fledge/RoadPaint.h"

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

bool roadSurfacePainted(const RoadTypeDef& t) {
    if (t.forward.empty() && t.backward.empty()) return false;
    if (t.surface != RoadSurface::Asphalt && t.surface != RoadSurface::Concrete && t.surface != RoadSurface::Dirt && t.surface != RoadSurface::Gravel) return false;
    return t.drivable();   // lines or not: the wheel tracks (ruts on dirt and gravel)
}

float paintMargin(const RoadTypeDef& t) {
    const auto& v = t.forward.empty() ? t.backward : t.forward;
    return v.empty() ? 0.5f : float(v.back().width.toDouble());
}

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
    using V = RoadView;
    Material m;
    m.vertexColors = false;
    m.roughness = 0.9f;
    switch (mat) {
    case V::kAsphalt: m.name = "road_asphalt"; m.roughness = 0.86f; m.vertexColors = true; break;
    case V::kAsphaltWorn: m.name = "road_asphalt_worn"; m.roughness = 0.92f; m.vertexColors = true; break;
    case V::kConcrete: m.name = "road_concrete"; m.roughness = 0.8f; break;
    case V::kCobble: m.name = "road_cobble"; m.roughness = 0.75f; break;
    case V::kPaving: m.name = "road_paving"; m.roughness = 0.8f; break;
    case V::kGravel: m.name = "road_gravel"; m.roughness = 0.95f; break;
    case V::kDirt: m.name = "road_dirt"; m.roughness = 0.97f; break;
    case V::kGrass: m.name = "road_grass"; m.roughness = 0.95f; break;
    case V::kCurb: m.name = "road_curb"; m.roughness = 0.7f; m.baseColor = {1.08f, 1.08f, 1.08f, 1}; break;
    case V::kWhite: m.name = "road_marking"; m.roughness = 0.55f; m.baseColor = {0.85f, 0.85f, 0.82f, 1}; break;
    case V::kYellow: m.name = "road_marking_yellow"; m.roughness = 0.55f; m.baseColor = {0.85f, 0.58f, 0.08f, 1}; break;
    case V::kMetal: m.name = "road_metal"; m.metallic = 0.85f; m.roughness = 0.42f; m.baseColor = {0.55f, 0.57f, 0.6f, 1}; break;
    case V::kWood: m.name = "road_wood"; m.roughness = 0.85f; m.baseColor = {0.30f, 0.20f, 0.12f, 1}; break;
    case V::kLeaves: m.name = "road_leaves"; m.roughness = 0.9f; m.baseColor = {0.13f, 0.30f, 0.08f, 1}; break;
    case V::kBark: m.name = "road_bark"; m.roughness = 0.95f; m.baseColor = {0.22f, 0.15f, 0.09f, 1}; break;
    case V::kGlow: m.name = "road_lamp"; m.roughness = 0.3f; m.baseColor = {1, 0.95f, 0.85f, 1}; m.emissive = {1.0f, 0.85f, 0.6f}; m.emissiveStrength = 2.0f; m.castShadow = false; break;
    case V::kSoil: m.name = "road_soil"; break;
    case V::kBridge: m.name = "road_bridge"; m.roughness = 0.82f; m.baseColor = {0.92f, 0.92f, 0.92f, 1}; break;
    case V::kHedge: m.name = "road_hedge"; m.roughness = 0.95f; m.baseColor = {0.10f, 0.25f, 0.07f, 1}; break;
    case V::kDark: m.name = "road_dark"; m.roughness = 0.6f; m.baseColor = {0.08f, 0.08f, 0.09f, 1}; break;
    case V::kSignalRed: m.name = "road_signal_red"; m.roughness = 0.25f; m.baseColor = {0.5f, 0.03f, 0.02f, 1}; m.emissive = {1.0f, 0.08f, 0.04f}; m.emissiveStrength = 1.2f; break;
    case V::kSignalAmber: m.name = "road_signal_amber"; m.roughness = 0.25f; m.baseColor = {0.35f, 0.2f, 0.02f, 1}; break;
    case V::kGlass: m.name = "road_glass"; m.roughness = 0.1f; m.metallic = 0.2f; m.baseColor = {0.55f, 0.7f, 0.75f, 0.35f}; m.alpha = AlphaMode::Blend; m.castShadow = false; break;
    case V::kSign: m.name = "road_sign_red"; m.roughness = 0.4f; m.baseColor = {0.55f, 0.03f, 0.03f, 1}; break;
    case V::kSignalGreen: m.name = "road_signal_green"; m.roughness = 0.25f; m.baseColor = {0.02f, 0.25f, 0.08f, 1}; break;
    default: break;
    }
    return m;
}

void shape(const std::string& id, float s, std::vector<Tri>& out) {
    const std::vector<float> list = fledge::roadShape(id, s);
    for (size_t i = 0; i + 10 <= list.size(); i += 10) {
        const float* p = &list[i + 1];
        out.push_back({int(list[i]), {p[0], p[1], p[2]}, {p[3], p[4], p[5]}, {p[6], p[7], p[8]}});
    }
}

} // namespace nemi::roads::roadkit
