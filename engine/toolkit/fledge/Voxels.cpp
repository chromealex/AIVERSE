#include "engine/toolkit/fledge/Voxels.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;
namespace {
Items rows(const std::vector<int64_t>& list) { return items(std::span(list)); }
template <class T, size_t N> Items given(std::span<const T, N> list) { return items(std::span<const T>(list)); }
template <class Array> std::vector<uint8_t> bytes(const Array& list) { return copiedAs<uint8_t>(list); }
} // namespace

void makeVoxels(const VoxelPlan& p, std::array<int32_t, 3> at, VoxelBlocks blocks) {
    ThreadMemory memory;
    nemi_fdg_voxel_make(rows(p.settings), rows(p.lands), rows(p.ores), at[0], at[1], at[2], items(blocks));
}
int32_t voxelHeight(const VoxelPlan& p, int64_t x, int64_t z) {
    BriefMemory memory;
    return int32_t(nemi_fdg_voxel_height(rows(p.settings), rows(p.lands), x, z));
}
size_t voxelLand(const VoxelPlan& p, int64_t x, int64_t z) {
    BriefMemory memory;
    return size_t(nemi_fdg_voxel_land(rows(p.settings), rows(p.lands), x, z));
}
bool voxelCave(const VoxelPlan& p, int64_t x, int64_t y, int64_t z, int64_t ground) {
    BriefMemory memory;
    return nemi_fdg_voxel_cave(rows(p.settings), x, y, z, ground);
}
std::string voxelPlanWrong(const VoxelPlan& p, size_t blocks) {
    ThreadMemory memory;
    return text(nemi_fdg_voxel_wrong(rows(p.settings), rows(p.lands), rows(p.ores), int64_t(blocks)));
}
int64_t voxelNoise(int64_t seed, int64_t x, int64_t y, int64_t z, int64_t scale, int64_t salt) {
    BriefMemory memory;
    return nemi_fdg_voxel_noise(seed, x, y, z, scale, salt);
}

static size_t light(const VoxelLighting& how, bool piece, int32_t x, int32_t y, int32_t z) {
    ThreadMemory memory;
    return size_t(nemi_fdg_voxel_light(given(how.opacity), given(how.emission), how.highest, piece, x, y, z, {how.find, how.self}, {how.tell, how.self}));
}
size_t lightVoxelPiece(const VoxelLighting& how, int32_t x, int32_t y, int32_t z) { return light(how, true, x, y, z); }
size_t lightVoxelChange(const VoxelLighting& how, int32_t x, int32_t y, int32_t z) { return light(how, false, x, y, z); }

void voxelPicture(const VoxelRoom& r, void* to, void (*take)(void* to, int layer, const void* corners, size_t count, std::span<const uint32_t> triangles)) {
    ThreadMemory memory;
    std::array<int32_t, 3> counts{};
    auto all = nemi_fdg_voxel_faces(given(r.blocks), given(r.carried), given(r.light), given(r.there), given(r.kinds), r.merge, r.shade, r.smooth, r.closed,
                                    items(std::span(counts)));
    nemi_fdg_keep(); // the corners stay while there are triangles made
    for (int layer = 0; layer < 3; ++layer) {
        auto part = all;
        part.len = counts[size_t(layer)];
        all.ptr += part.len;
        if (!part.len) continue;
        const auto list = nemi_fdg_voxel_triangles(part);
        take(to, layer, part.ptr, size_t(part.len), {reinterpret_cast<const uint32_t*>(list.ptr), size_t(list.len)});
    }
}
std::vector<uint32_t> voxelSorted(const void* corners, size_t count, std::span<const uint32_t> triangles, float x, float y, float z) {
    ThreadMemory memory;
    decltype(nemi_fdg_voxel_faces({}, {}, {}, {}, {}, {}, {}, {}, {}, {})) all{};
    all.ptr = static_cast<decltype(all.ptr)>(const_cast<void*>(corners));
    all.len = int64_t(count);
    return copiedAs<uint32_t>(nemi_fdg_voxel_sorted(all, given(triangles), x, y, z));
}

std::vector<uint8_t> packVoxels(std::span<const uint16_t, 4096> blocks, std::span<const uint8_t, 4096> carried, uint32_t version) {
    ThreadMemory memory;
    return bytes(nemi_fdg_voxel_pack(given(blocks), given(carried), version));
}
std::optional<uint32_t> unpackVoxels(std::span<const uint8_t> from, size_t known, VoxelBlocks blocks, VoxelBytes4096 carried) {
    ThreadMemory memory;
    const int64_t version = nemi_fdg_voxel_unpack(given(from), int64_t(known), items(blocks), items(carried));
    if (version < 0) return {};
    return uint32_t(version);
}
uint16_t countVoxels(std::span<const uint16_t, 4096> blocks) {
    BriefMemory memory;
    return uint16_t(nemi_fdg_voxel_count(given(blocks)));
}
std::vector<uint8_t> packVoxelRegion(std::span<const int32_t> places, std::span<const int32_t> ends, std::span<const uint8_t> from) {
    ThreadMemory memory;
    return bytes(nemi_fdg_voxel_pack_region(given(places), given(ends), given(from)));
}
std::optional<std::vector<int32_t>> unpackVoxelRegion(std::span<const uint8_t> from, size_t known, size_t most) {
    ThreadMemory memory;
    fl_arr_int found{};
    if (nemi_fdg_voxel_unpack_region(given(from), int64_t(known), int64_t(most), &found) != 0) return {};
    return copiedAs<int32_t>(found);
}

std::vector<int64_t> packVoxelWorld(std::array<int64_t, 4> shape, std::span<const int32_t> here, std::span<const int32_t> places, std::span<const int32_t> ends,
                                    std::span<const uint8_t> from) {
    ThreadMemory memory;
    return copiedAs<int64_t>(nemi_fdg_voxel_save(items(std::span(shape)), given(here), given(places), given(ends), given(from)));
}
std::optional<std::vector<int32_t>> unpackVoxelWorld(std::span<const int64_t> row, size_t known, size_t most) {
    ThreadMemory memory;
    fl_arr_int found{};
    if (nemi_fdg_voxel_load(given(row), int64_t(known), int64_t(most), &found) != 0) return {};
    return copiedAs<int32_t>(found);
}
bool voxelTurnsGood(std::span<const int64_t> row, size_t most) {
    BriefMemory memory;
    return nemi_fdg_voxel_turns_good(given(row), int64_t(most));
}

#define VOXEL_WORK(w) given((w).kinds), given((w).meets), (w).fallWait, {(w).what, (w).self}, {(w).set, (w).self}, {(w).later, (w).self}
void voxelTurn(const VoxelWork& w, int32_t x, int32_t y, int32_t z) {
    BriefMemory memory;
    nemi_fdg_voxel_turn(VOXEL_WORK(w), x, y, z);
}
void voxelNotify(const VoxelWork& w, int32_t x, int32_t y, int32_t z) {
    BriefMemory memory;
    nemi_fdg_voxel_notify(VOXEL_WORK(w), x, y, z);
}
void voxelGrow(const VoxelWork& w, int32_t x, int32_t y, int32_t z, uint32_t times, std::array<uint64_t, 2>& chance) {
    BriefMemory memory;
    nemi_fdg_voxel_grow(VOXEL_WORK(w), x, y, z, int32_t(times), items(std::span(chance)));
}
#undef VOXEL_WORK

VoxelMeeting voxelLine(const Vec3& from, const Vec3& by, int32_t most, VoxelAsk stops) {
    BriefMemory memory;
    const std::array<Real, 3> a{from.x, from.y, from.z}, d{by.x, by.y, by.z};
    std::array<int32_t, 7> out{};
    VoxelMeeting m{};
    m.met = pick<Real>(nemi_fdg_voxel_line, nemi_fdg_voxel_line_float)(items(std::span(a)), items(std::span(d)), most, {stops.fn, stops.self}, items(std::span(out)),
                                                                       items(std::span(&m.t, 1)));
    m.at = {out[0], out[1], out[2]};
    m.before = {out[3], out[4], out[5]};
    m.side = out[6];
    return m;
}
bool voxelBlocked(std::span<const Real, 6> box, VoxelAsk solid) {
    BriefMemory memory;
    return pick<Real>(nemi_fdg_voxel_blocked, nemi_fdg_voxel_blocked_float)(given(box), {solid.fn, solid.self});
}
int32_t voxelGo(std::span<Real, 6> box, std::span<Real, 3> by, Real longest, VoxelAsk solid) {
    BriefMemory memory;
    return pick<Real>(nemi_fdg_voxel_go, nemi_fdg_voxel_go_float)(items(box), items(by), value(longest), {solid.fn, solid.self});
}

} // namespace nemi::fledge
