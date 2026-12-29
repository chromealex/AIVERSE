// Calls of view_ground.fdg, view_ground_fine.fdg, view_water.fdg and view_cells.fdg.
#include "ViewGround.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::copiedAs;
using detail::items;
using detail::value;

namespace {
static_assert(sizeof(GroundVertex) == sizeof(::GroundPoint) && sizeof(WaterVertex) == sizeof(::WaterPoint));
static_assert(sizeof(GroundShape) == sizeof(::FineShape) && offsetof(GroundShape, rough) == offsetof(::FineShape, rough));
static_assert(sizeof(SeasonField) == sizeof(::CoverField) && offsetof(SeasonField, usual) == offsetof(::CoverField, usual));
static_assert(sizeof(GroundWater) == sizeof(::WaterLook) && offsetof(GroundWater, hasFine) == offsetof(::WaterLook, has_fine));

struct Buffers {
    std::vector<GroundVertex> points;
    std::vector<uint32_t> corners;
    void room(size_t most) {
        if (points.size() < most) points.resize(most);
        if (corners.size() < most * 6) corners.resize(most * 6);
    }
    GroundMesh got(int64_t told) const {
        return {std::span(points).first(size_t(uint32_t(told))), std::span(corners).first(size_t(told >> 32))};
    }
};
Buffers& buffers() {
    static thread_local Buffers b;
    return b;
}

template <class F> auto with(const GroundCells& g, F&& call) {
    return call(g.w, g.h, items(g.flags), items(g.level), items(g.height), items(g.dig), items(g.corner), g.raised);
}

int stations(int from, int to, int step) { return (to - from + step - 1) / step + 1; }
} // namespace

uint64_t groundMark(const GroundCells& g, GroundArea area) {
    const SmallMemory memory;
    return with(g, [&](auto... cells) { return nemi_fdg_ground_mark(cells..., value(area)); });
}

GroundMesh groundLevels(const GroundCells& g, GroundArea a, const GroundKinds& kinds, GroundBox& box) {
    const ThreadMemory memory;
    const int wide = a.x1 - a.x0, high = a.y1 - a.y0;
    Buffers& b = buffers();
    b.room(size_t(4 * (3 * wide * high + 2 * (wide + high))));
    return b.got(with(g, [&](auto... cells) {
        return nemi_fdg_ground_levels(cells..., value(a), items(std::span(kinds)), items(std::span(b.points)), items(std::span(b.corners)), {&box.low.x, 6});
    }));
}

std::vector<uint32_t> groundCornerColours(const GroundCells& g, GroundArea a, const GroundKinds& kinds) {
    const ThreadMemory memory;
    std::vector<uint32_t> out(size_t(a.x1 - a.x0 + 1) * size_t(a.y1 - a.y0 + 1));
    with(g, [&](auto... cells) { nemi_fdg_ground_corner_colours(cells..., value(a), items(std::span(kinds)), items(std::span(out))); });
    return out;
}

GroundMesh groundHeights(const GroundCells& g, GroundArea a, std::span<const uint32_t> tints, int step, bool last, bool alone, GroundBox& box) {
    const SmallMemory memory;
    const int wide = stations(a.x0, a.x1, step), high = stations(a.y0, a.y1, step);
    Buffers& b = buffers();
    b.room(size_t(wide * high + 16 * (wide + high)));
    return b.got(with(g, [&](auto... cells) {
        return nemi_fdg_ground_heights(cells..., value(a), items(tints), step, last, alone, items(std::span(b.points)), items(std::span(b.corners)), {&box.low.x, 6});
    }));
}

GroundMesh groundAround(float w, float h, float far) {
    const SmallMemory memory;
    Buffers& b = buffers();
    b.room(16);
    nemi_fdg_ground_around(w, h, far, items(std::span(b.points)), items(std::span(b.corners)));
    return b.got(16 | int64_t(24) << 32);
}

void groundColours(const GroundCells& g, const GroundKinds& kinds, std::span<render::float3> out) {
    const SmallMemory memory;
    with(g, [&](auto... cells) { nemi_fdg_ground_colours(cells..., items(std::span(kinds)), items(out)); });
}

void groundFineLevels(const GroundCells& g, const GroundShape& shape, int k, std::span<float> heights, GroundArea samples) {
    const ThreadMemory memory;
    with(g, [&](auto... cells) { nemi_fdg_ground_fine_levels(cells..., value(shape), k, items(heights), value(samples)); });
}

void groundFineCorners(const GroundCells& g, const GroundShape& shape, int k, std::span<float> heights, GroundArea samples) {
    const ThreadMemory memory;
    with(g, [&](auto... cells) { nemi_fdg_ground_fine_corners(cells..., value(shape), k, items(heights), value(samples)); });
}

int groundFineReach(const GroundShape& shape, int k) {
    const SmallMemory memory;
    return nemi_fdg_ground_fine_reach(value(shape), k);
}

void groundFineResampled(const GroundSamples& from, int k, std::span<float> to) {
    const SmallMemory memory;
    nemi_fdg_ground_fine_resampled(from.w, from.h, from.k, items(from.heights), k, items(to));
}

void groundFineRead(std::span<const int16_t> steps, std::span<float> heights) {
    const SmallMemory memory;
    nemi_fdg_ground_fine_read(items(steps), items(heights));
}

void groundFineWrite(std::span<const float> heights, std::span<int16_t> steps) {
    const SmallMemory memory;
    nemi_fdg_ground_fine_write(items(heights), items(steps));
}

bool groundFineDiffers(std::span<const float> was, std::span<const float> now, std::span<const uint8_t> wasMix, std::span<const uint8_t> mix, int wide, GroundArea& out) {
    const SmallMemory memory;
    const auto samples = [](std::span<const uint8_t> bytes) {
        return fl_arr_u32{const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(bytes.data())), int64_t(bytes.size() / 4)};
    };
    return nemi_fdg_ground_fine_differs(items(was), items(now), samples(wasMix), samples(mix), wide, {&out.x0, 4});
}

uint64_t groundFineMark(const GroundSamples& s, GroundArea cells, GroundSpan& span) {
    const SmallMemory memory;
    return nemi_fdg_ground_fine_mark(s.w, s.h, s.k, items(s.heights), items(s.heights), value(cells), {&span.low, 2});
}

GroundMesh groundFineMesh(const GroundSamples& s, std::span<const render::float3> colours, GroundArea a, int step, bool last) {
    const SmallMemory memory;
    const int wide = stations(a.x0 * s.k, a.x1 * s.k, step), high = stations(a.y0 * s.k, a.y1 * s.k, step);
    Buffers& b = buffers();
    b.room(size_t(wide * high + 8 * (wide + high)));
    return b.got(nemi_fdg_ground_fine_mesh(s.w, s.h, s.k, items(s.heights), items(colours), value(a), step, last, items(std::span(b.points)), items(std::span(b.corners))));
}

void groundFinePaint(const GroundSamples& s, const GroundPictures& p) {
    const ThreadMemory memory;
    nemi_fdg_ground_fine_paint(s.w, s.h, s.k, items(s.heights), p.wide, p.high, value(p.area), items(p.normals), items(p.mix), items(p.ownMix), items(p.painted), items(p.usual),
                               p.materials);
}

bool waterIsSheet(const GroundWater& look) {
    const SmallMemory memory;
    return nemi_fdg_water_is_sheet(value(look));
}

bool waterHasDeep(std::span<const uint8_t> flags) {
    const SmallMemory memory;
    return nemi_fdg_water_has_deep(items(flags));
}

std::vector<GroundLake> waterLakes(int w, int h, std::span<const uint8_t> flags, const GroundWater& look, const std::function<float(float, float)>& ground,
                                   const std::function<float(int, int)>& corner) {
    const ThreadMemory memory;
    using Ground = std::function<float(float, float)>;
    using Corner = std::function<float(int, int)>;
    const fl_fn_f32_f32__f32 onGround{[](void* f, float x, float z) { return (*static_cast<const Ground*>(f))(x, z); }, const_cast<Ground*>(&ground)};
    const fl_fn_int_int__f32 atCorner{[](void* f, int32_t x, int32_t z) { return (*static_cast<const Corner*>(f))(x, z); }, const_cast<Corner*>(&corner)};
    const fl_arr_int row = nemi_fdg_water_lakes(w, h, items(flags), value(look), onGround, atCorner);
    std::vector<GroundLake> out;
    for (const int32_t *p = row.ptr, *end = p + row.len; p < end;) {
        GroundLake lake;
        std::memcpy(&lake.level, p, 4);
        const int32_t *water = p + 3, *cells = water + p[1];
        lake.water.assign(water, cells);
        lake.cells.assign(cells, cells + p[2]);
        p = cells + p[2];
        out.push_back(std::move(lake));
    }
    return out;
}

WaterMesh waterSurface(int w, int h, std::span<const uint8_t> flags, std::span<const int> cells, float level, std::span<uint32_t> tints) {
    const SmallMemory memory;
    static thread_local std::vector<WaterVertex> points;
    static thread_local std::vector<uint32_t> corners;
    if (points.size() < cells.size() * 4) {
        points.resize(cells.size() * 4);
        corners.resize(cells.size() * 6);
    }
    nemi_fdg_water_surface(w, h, items(flags), items(cells), level, items(tints), items(std::span(points)), items(std::span(corners)));
    return {std::span(points).first(cells.size() * 4), std::span(corners).first(cells.size() * 6)};
}

void cellsPaint(const GroundCells& g, const GroundKinds& kinds, std::span<const int, 8> layers, int count, std::span<const uint8_t> painted, std::span<uint8_t> pixels,
                std::span<uint8_t> usual, std::span<uint8_t> mix) {
    const SmallMemory memory;
    with(g, [&](auto... cells) {
        nemi_fdg_cells_paint(cells..., items(std::span(kinds)), items(layers), count, items(painted), {reinterpret_cast<uint32_t*>(pixels.data()), int64_t(pixels.size() / 4)},
                             items(usual), fl_arr_u32{reinterpret_cast<uint32_t*>(mix.data()), int64_t(mix.size() / 4)});
    });
}

bool cellsChange(int w, int h, std::span<const int16_t> field, std::span<const Real> amount, std::span<const uint8_t> creep, std::span<const uint8_t> cover,
                 std::span<uint8_t> pixels, int first, int rows, CellRows& changed) {
    const SmallMemory memory;
    return detail::pick<Real>(nemi_fdg_cells_change, nemi_fdg_cells_change_float)(w, h, items(field), items(amount), items(creep), items(cover),
                                                                                  {reinterpret_cast<uint32_t*>(pixels.data()), int64_t(pixels.size() / 4)}, first, rows, {&changed.first, 2});
}

bool cellsSight(int w, int h, std::span<const uint8_t> seen, std::span<uint8_t> pixels, bool fresh, CellRows& changed) {
    const SmallMemory memory;
    return nemi_fdg_cells_sight(w, h, items(seen), items(pixels), fresh, {&changed.first, 2});
}

float seasonMean(std::span<const float> numbers) {
    const SmallMemory memory;
    return nemi_fdg_season_mean(items(numbers));
}

float seasonAt(const SeasonGrid& grid, std::span<const float> numbers, float x, float z) {
    const SmallMemory memory;
    return nemi_fdg_season_at(value(grid), items(numbers), x, z);
}

uint64_t seasonPattern(uint64_t from, std::span<const float> numbers, float usual, float range) {
    const SmallMemory memory;
    return nemi_fdg_season_pattern(from, items(numbers), usual, range);
}

void seasonCover(int w, int h, std::span<const uint8_t> flags, const SeasonField& snow, std::span<const int32_t> snows, const SeasonField& ice,
                 std::span<const int32_t> ices, const SeasonGrid& grid, std::span<const float> pack, std::span<const float> frozen, std::span<uint8_t> out) {
    const SmallMemory memory;
    nemi_fdg_season_cover(w, h, items(flags), value(snow), value(ice), items(snows), items(ices), value(grid), items(pack), items(frozen), items(out));
}

GroundSpan groundPicture(const GroundCells& g, const GroundSamples& s, int wide, int high, std::span<uint8_t> pixels) {
    const ThreadMemory memory;
    GroundSpan span;
    with(g, [&](auto... cells) { nemi_fdg_ground_picture(cells..., s.k, items(s.heights), wide, high, items(pixels), {&span.low, 2}); });
    return span;
}

} // namespace nemi::fledge
