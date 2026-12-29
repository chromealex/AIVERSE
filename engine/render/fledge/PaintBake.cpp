#include "PaintBake.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

static_assert(sizeof(BakeTri) == sizeof(PaintTri) && sizeof(BakeTexel) == sizeof(PaintTexel) && sizeof(BakeSample) == sizeof(PaintSample) &&
              sizeof(WearTexel) == sizeof(PaintWorn) && sizeof(BakeTraceSettings) == sizeof(PaintReach) && sizeof(WearLayer) == sizeof(PaintLayer) &&
              sizeof(BakeRayBox) == sizeof(RayNode) && sizeof(BakeRayFace) == sizeof(RayTri) && sizeof(BoxNode) == sizeof(FieldNode) &&
              sizeof(render::ModelVertex) == sizeof(DraftVertex) && sizeof(BakePicture) == sizeof(PaintPicture));

static PaintFrame frame(const render::mat4& m) {
    const auto column = [&](int c) { return vec3{m.at(0, c), m.at(1, c), m.at(2, c)}; };
    return {.x = column(0), .y = column(1), .z = column(2), .at = column(3)};
}

BakeSource bakeSource(std::span<const render::float3> points, std::span<const render::float3> normals, std::span<const float> bends,
                      std::span<const uint32_t> indices, uint32_t rays) {
    BakeSource s;
    const size_t most = indices.size() / 3;
    s.nodes.resize(2 * most);
    s.boxes.resize(2 * most);
    s.faces.resize(most);
    int32_t made[2]{};
    {
        const ThreadMemory memory;
        s.tris = copiedAs<BakeTri>(nemi_fdg_paint_source(items(points), items(normals), items(bends), view(indices), items(std::span(s.nodes)),
            items(std::span(s.boxes)), items(std::span(s.faces)), {made, 2}));
    }
    s.nodes.resize(size_t(made[0]));
    s.boxes.resize(size_t(made[1]));
    s.faces.resize(s.tris.size());
    s.directions.resize(rays);
    s.rotations.resize(kBakeRotations);
    nemi_fdg_paint_ways(items(std::span(s.directions)), items(std::span(s.rotations)));
    return s;
}

void bakeLook(const BakeSource& s, const BakeTraceSettings& reach, std::span<const BakeTexel> texels, std::span<BakeSample> out) {
    const ThreadMemory memory;
    nemi_fdg_paint_look(items(std::span(s.boxes)), items(std::span(s.faces)), items(std::span(s.tris)), items(std::span(s.directions)),
        items(std::span(s.rotations)), value(reach), items(texels), items(out));
}

float evenShare(uint32_t i) { return nemi_fdg_paint_even(i); }

void bakeWear(std::span<const BakeSample> samples, const WearSettings& w, std::span<WearTexel> out) {
    const auto layer = [](const WearLayer& l) {
        return PaintLayer{.colour = value(l.color), .amount = l.amount, .rough = l.roughness, .metal = l.metallic, .width = l.width};
    };
    const PaintWear wear{.colour = value(w.baseColor), .rough = w.roughness, .metal = w.metallic, .radius = w.curvatureRadius,
        .fine = w.noiseFrequency, .chips_fine = w.chipFrequency, .seed = w.seed, .edge = layer(w.edge), .dirt = layer(w.dirt), .chips = layer(w.chips)};
    const ThreadMemory memory;
    nemi_fdg_paint_wear(items(samples), wear, items(out));
}

void placeVertices(const render::mat4& matrix, std::span<render::ModelVertex> vertices) {
    const ThreadMemory memory;
    nemi_fdg_paint_put(frame(matrix), items(vertices));
}

BakeCover coverTexels(std::span<const render::ModelVertex> vertices, std::span<const uint32_t> indices, const render::mat4& matrix, int size) {
    BakeCover c;
    c.slot.resize(size_t(size) * size_t(size));
    int32_t outside = 0;
    const ThreadMemory memory;
    c.texels = copiedAs<BakeTexel>(nemi_fdg_paint_cover(items(vertices), view(indices), frame(matrix), size, items(std::span(c.slot)), {&outside, 1}));
    c.outside = uint32_t(outside);
    return c;
}

std::vector<uint8_t> bakePicture(const BakePicture& p, std::span<const BakeSample> samples, std::span<const WearTexel> worn,
                                 std::span<const uint32_t> slot) {
    std::vector<uint8_t> out(slot.size() * 4);
    const ThreadMemory memory;
    nemi_fdg_paint_picture(value(p), items(samples), items(worn), items(slot), items(std::span(out)));
    return out;
}

} // namespace nemi::fledge
