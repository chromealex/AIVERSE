// Calls lamp_grid.fdg for StaticLightGrid.h and LightGridCache.h.
#include "engine/render/LightGridCache.h"
#include "engine/render/Lights.h"
#include "engine/render/fledge/LitScene.h"

namespace nemi::render {
using namespace lit;
namespace {
size_t boxes(const StaticLightGrid& g) { return size_t(g.size.x) * size_t(g.size.y) * size_t(g.size.z); }

vec4 row(float4 v) { return {v.x, v.y, v.z, v.w}; }

void take(StaticLightGrid& g, const fl_arr_vec4& rows, const GridShape& shape) {
    g.texels = copiedAs<float4>(rows);
    g.origin = {shape.origin.x, shape.origin.y, shape.origin.z, shape.origin.w};
    g.size = {shape.size.x, shape.size.y, shape.size.z, shape.size.w};
    g.maxCellLights = shape.most;
}

// The probes of a field as lists. A view of another size than kPixels makes a list of the wrong length, which the build refuses.
struct Probes {
    std::vector<LitField> shape;
    std::vector<float4> rows;
    std::vector<float> distances, squares;
    std::vector<float3> normals;
    bool hidden = false;

    explicit Probes(const StaticDiffuseField* f) {
        if (!f) return;
        shape.push_back(field(*f));
        hidden = f->occludeAmbient;
        rows = rowsOf(*f);
        distances.reserve(f->probes.size() * kPixels);
        const bool moments = !f->probes.empty() && !f->probes[0].visibility.squares.empty();
        (moments ? squares.reserve(distances.capacity()) : normals.reserve(distances.capacity()));
        for (const auto& probe : f->probes) {
            const auto& seen = probe.visibility;
            if (seen.resolution != 4 || seen.distances.size() != kPixels || seen.squares.size() != (moments ? kPixels : 0) || seen.normals.size() != (moments ? 0 : kPixels))
                throw std::runtime_error("invalid diffuse visibility map");
            distances.insert(distances.end(), seen.distances.begin(), seen.distances.end());
            squares.insert(squares.end(), seen.squares.begin(), seen.squares.end());
            normals.insert(normals.end(), seen.normals.begin(), seen.normals.end());
        }
    }
};
} // namespace

void StaticLightGrid::build(const std::vector<PointLight>& lights, float cellSize, const std::vector<StaticPointShadow>* shadows, const StaticDiffuseField* diffuse) {
    *this = {};
    if (lights.empty() && !diffuse) return;
    const ThreadMemory memory;
    std::vector<GridMap> maps;
    std::vector<float> distances;
    std::vector<float3> normals;
    if (shadows) {
        if (shadows->size() != lights.size()) throw std::runtime_error("point shadow count mismatch");
        size_t all = 0;
        for (const auto& s : *shadows) all += s.distances.size();
        if (all > kMost) throw std::runtime_error("static shadow atlas budget exceeded");
        distances.reserve(all);
        for (const auto& s : *shadows) {
            maps.push_back({v3(s.emitterNormal), s.bias, s.resolution, int32_t(s.distances.size()), int32_t(s.normals.size()), s.fastFilter});
            if (!s.resolution) continue;
            distances.insert(distances.end(), s.distances.begin(), s.distances.end());
            normals.insert(normals.end(), s.normals.begin(), s.normals.end());
        }
    }
    const Probes probes(diffuse);
    GridShape shape{};
    fl_arr_vec4 rows;
    if (nemi_fdg_lamp_grid(listAs<fl_arr_PointLamp>(lights), cellSize, list(maps), list(distances), listAs<fl_arr_vec3>(normals), list(probes.shape),
                           listAs<fl_arr_vec4>(probes.rows), list(probes.distances), list(probes.squares), listAs<fl_arr_vec3>(probes.normals), probes.hidden, {&shape, 1}, &rows))
        throw std::runtime_error(nemi_fdg_error());
    take(*this, rows, shape);
}

size_t StaticLightGrid::indexLights(const std::vector<PointLight>& lights) {
    const ThreadMemory memory;
    lightRecords.assign(lights.size(), {});
    bakedRadiance.assign(lights.size(), float3{});
    const auto found = nemi_fdg_lamp_grid_find(listAs<fl_arr_vec4>(texels), int64_t(boxes(*this)), listAs<fl_arr_PointLamp>(lights));
    for (int64_t i = 0; i < found.len; i += 2) {
        const auto light = size_t(found.ptr[i]);
        const auto at = uint32_t(found.ptr[i + 1]);
        if (lightRecords[light].empty()) bakedRadiance[light] = {texels[at].x, texels[at].y, texels[at].z};
        lightRecords[light].push_back(at);
    }
    return size_t(found.len / 2);
}

bool StaticLightGrid::setLightScale(size_t light, float3 scale, std::vector<uint32_t>* changed) {
    if (light >= lightRecords.size()) return false;
    const auto& at = lightRecords[light];
    std::vector<uint32_t> none;
    auto& out = changed ? *changed : none;
    const size_t before = out.size();
    out.resize(before + at.size());
    const int n = nemi_fdg_lamp_grid_scale(listAs<fl_arr_vec4>(texels), list(at), v3(bakedRadiance[light]), v3(scale), items(std::span(out).subspan(before)));
    out.resize(before + size_t(n < 0 ? 0 : n));
    return n >= 0;
}

void StaticLightGrid::combineEnvironment(float3 sun, float3 sky) {
    const ThreadMemory memory;
    if (!nemi_fdg_lamp_grid_combine(listAs<fl_arr_vec4>(texels), int32_t(boxes(*this)), v3(sun), v3(sky))) throw std::runtime_error("invalid environment radiance");
}

std::string encodeLightGrid(const StaticLightGrid& g, uint64_t recipeKey) {
    const ThreadMemory memory;
    const auto bytes = nemi_fdg_lamp_grid_file(listAs<fl_arr_vec4>(g.texels), {row(g.origin), row(g.size), g.maxCellLights}, recipeKey);
    if (!bytes.len) throw std::runtime_error("invalid light cache size");
    return std::string(reinterpret_cast<const char*>(bytes.ptr), size_t(bytes.len));
}

StaticLightGrid decodeLightGrid(std::string_view bytes, uint64_t recipeKey) {
    const ThreadMemory memory;
    if (bytes.size() > kMost) throw std::runtime_error("invalid light cache header");
    GridShape shape{};
    fl_arr_vec4 rows;
    if (nemi_fdg_lamp_grid_read({reinterpret_cast<uint8_t*>(const_cast<char*>(bytes.data())), int64_t(bytes.size())}, recipeKey, {&shape, 1}, &rows))
        throw std::runtime_error(nemi_fdg_error());
    StaticLightGrid g;
    take(g, rows, shape);
    return g;
}
} // namespace nemi::render
