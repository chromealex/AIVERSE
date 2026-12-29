// Volumes of distances and the little clouds of particles over distance_lattice.fdg and volume_files.fdg.
#include "engine/fledge/Call.h"
#include "engine/data/Json.h"
#include "engine/fx/SpectraParticleVolumeTexture.h"
#include "engine/fx/SpectraSdfBinary.h"
#include <algorithm>
#include <cstddef>

namespace nemi::fx {
namespace {

using namespace fledge::detail;

static_assert(offsetof(StaticSdfVolume, spacing) == offsetof(StaticSdfVolume, origin) + 12);

// The origin and the spacing: four numbers in a row.
fl_arr_f32 head(const StaticSdfVolume& v) { return {const_cast<float*>(&v.origin.x), 4}; }
fl_arr_int bits(const fl_arr_f32& list) { return {reinterpret_cast<int32_t*>(list.ptr), list.len}; }
fl_arr_f32 samples(const StaticSdfVolume& v) { return view(std::span<const float>(v.samples)); }
fl_arr_u8 bytes(const void* first, size_t count) { return {static_cast<uint8_t*>(const_cast<void*>(first)), int64_t(count)}; }

} // namespace

bool StaticSdfVolume::valid() const {
    if (!dimension) return samples.empty();
    const BriefMemory memory;
    return samples.size() <= kStaticSdfMaxSamples && nemi_fdg_distances_sound(int32_t(dimension), head(*this), bits(fx::samples(*this)));
}

bool StaticSdfVolume::sample(render::float3 p, float& distance, render::float3& gradient) const {
    if (dimension < 3 || dimension > kStaticSdfMaxDimension || spacing <= 0 || samples.size() != size_t(dimension) * dimension * dimension) return false;
    const BriefMemory memory;
    float to[4];
    if (!nemi_fdg_distances_near(int32_t(dimension), head(*this), fx::samples(*this), p.x, p.y, p.z, {to, 4})) return false;
    distance = to[0];
    gradient = {to[1], to[2], to[3]};
    return true;
}

void StaticSdfVolume::walls(render::float3 from, float cell, uint32_t side, std::vector<uint8_t>& to) const {
    to.assign(size_t(side) * side * side, 0);
    if (!dimension || !valid()) return;
    const BriefMemory memory;
    float cells[4] = {from.x, from.y, from.z, cell};
    nemi_fdg_distances_walls(int32_t(dimension), head(*this), fx::samples(*this), {cells, 4}, int32_t(side), bytes(to.data(), to.size()));
}

bool encodeSdfBinary(const StaticSdfVolume& sdf, std::string& output) {
    if (!sdf.dimension || sdf.samples.size() > kStaticSdfMaxSamples) return false;
    const ThreadMemory memory;
    const fl_arr_u8 file = nemi_fdg_distances_write(int32_t(sdf.dimension), head(sdf), bits(head(sdf)), bits(samples(sdf)));
    if (!file.len) return false;
    output.assign(reinterpret_cast<const char*>(file.ptr), size_t(file.len));
    return true;
}

bool decodeSdfBinary(std::string_view file, StaticSdfVolume& output, std::string* error) {
    const ThreadMemory memory;
    const fl_arr_u8 from = bytes(file.data(), std::min(file.size(), kSdfBinaryMaxBytes + 1));
    int32_t answer = nemi_fdg_distances_count(from);
    StaticSdfVolume next;
    if (answer > 0) {
        next.samples.resize(size_t(answer));
        answer = nemi_fdg_distances_read(from, head(next), bits(head(next)), bits(samples(next)));
    }
    if (error) *error = answer > 0 ? std::string() : text(nemi_fdg_distances_fault(-answer));
    if (answer <= 0) return false;
    next.dimension = uint32_t(answer);
    output = std::move(next);
    return true;
}

Json staticSdfToJson(const StaticSdfVolume& sdf) {
    if (!sdf.dimension || sdf.dimension > kStaticSdfInlineMaxDimension) return {};
    const ThreadMemory memory;
    const std::string json = text(nemi_fdg_distances_text(int32_t(sdf.dimension), head(sdf), samples(sdf), bits(samples(sdf))));
    return json.empty() ? Json() : Json::parse(json);
}

} // namespace nemi::fx

namespace nemi::spectra {
namespace {

using namespace fledge::detail;

fl_arr_u8 bytes(const void* first, size_t count) { return {static_cast<uint8_t*>(const_cast<void*>(first)), int64_t(count)}; }

} // namespace

bool ParticleVolumeTexture::valid() const {
    return density.size() <= kParticleVolumeTextureMaxBytes && nemi_fdg_cloud_sound(int32_t(dimension), int32_t(frames), int32_t(density.size()));
}

bool buildSparseParticleVolume(const ParticleVolumeTexture& input, SparseParticleVolume& out) {
    if (!input.valid()) return false;
    const ThreadMemory memory;
    int32_t size[5] = {};
    const fl_arr_u8 all = nemi_fdg_cloud_bricks(bytes(input.density.data(), input.density.size()), int32_t(input.dimension), int32_t(input.frames), {size, 5});
    if (!all.len) return false;
    const uint32_t side = uint32_t(size[0]);
    uint8_t* const atlas = all.ptr + size_t(side) * side * side * input.frames * 4;
    out = {side, uint32_t(size[1]), uint32_t(size[2]), uint32_t(size[3]), uint32_t(size[4]), {all.ptr, atlas}, {atlas, all.ptr + all.len}};
    return true;
}

bool encodeParticleVolumeTexture(const ParticleVolumeTexture& a, std::string& out) {
    if (!a.valid()) return false;
    const ThreadMemory memory;
    const fl_arr_u8 file = nemi_fdg_cloud_write(bytes(a.density.data(), a.density.size()), int32_t(a.dimension), int32_t(a.frames));
    out.assign(reinterpret_cast<const char*>(file.ptr), size_t(file.len));
    return true;
}

bool decodeParticleVolumeTexture(std::string_view file, ParticleVolumeTexture& out, std::string& error) {
    const ThreadMemory memory;
    int32_t size[2] = {};
    error = text(nemi_fdg_cloud_check(bytes(file.data(), std::min(file.size(), kParticleVolumeTextureMaxBytes + 1)), {size, 2}));
    if (!error.empty()) return false;
    out = {uint32_t(size[0]), uint32_t(size[1]), {file.begin() + 20, file.end() - 4}};
    return true;
}

} // namespace nemi::spectra
