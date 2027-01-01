// Calls engine/fledge/picture_stones.fdg.
#include "PictureStones.h"
#include "engine/fledge/Call.h"
#include <array>
#include <cmath>

namespace nemi::render {
using namespace fledge::detail;
static_assert(sizeof(PictureStone) == 9 * sizeof(float)); // Fledge reads and writes it as numbers

std::vector<PictureStone> findPictureStones(uint32_t width, uint32_t height, std::span<const float> heights,
                                            std::span<const uint8_t> color, const PictureStoneSearch& s) {
    if (width > 8192 || height > 8192 || heights.size() > kMost || color.size() > kMost) return {};
    const ThreadMemory memory;
    const auto rows = nemi_fdg_stones_find(int32_t(width), int32_t(height), view(heights), {const_cast<uint8_t*>(color.data()), int64_t(color.size())},
                                           {.smallest = s.minSize, .largest = s.maxSize, .depth = s.depth, .high = s.minHigh, .wide = s.minWide, .full = s.minFill});
    std::vector<PictureStone> out(size_t(rows.len / 9));
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), rows.ptr, out.size() * sizeof(PictureStone));
    return out;
}

Json pictureStonesToJson(const std::vector<PictureStone>& stones) {
    Json root = Json::object(), list = Json::array();
    root.set("version", Json::number(int64_t(1)));
    for (const auto& s : stones) {
        Json row = Json::array();
        for (const float v : {s.u, s.v, s.size, s.wide, s.high, s.turn, s.color.x, s.color.y, s.color.z}) row.push(Json::number(double(v), 5));
        list.push(row);
    }
    root.set("stones", list);
    return root;
}

bool pictureStonesFromJson(const Json& json, std::vector<PictureStone>& out, std::string* error) {
    const auto fail = [&](const char* why) { if (error) *error = why; return false; };
    if (!json.isObject() || json.getInt("version", 0) != 1 || !json["stones"].isArray()) return fail("expected {version: 1, stones: [...]}");
    if (json["stones"].size() > 65536) return fail("more than 65536 stones");
    std::vector<PictureStone> list;
    list.reserve(json["stones"].size());
    for (const auto& row : json["stones"].items()) {
        if (!row.isArray() || row.size() != 9) return fail("a stone is [u, v, size, wide, high, turn, r, g, b]");
        std::array<float, 9> n{};
        for (size_t i = 0; i < n.size(); ++i) {
            const double v = row[i].toDouble(NAN);
            if (!row[i].isNumber() || !std::isfinite(v)) return fail("a stone holds a value that is no number");
            n[i] = float(v);
        }
        if (n[0] < 0 || n[0] > 1 || n[1] < 0 || n[1] > 1 || !(n[2] > 0) || n[2] > .5f || !(n[3] > 0) || n[3] > 1 || !(n[4] > 0) || n[4] > 2)
            return fail("a stone lies outside its limits: u, v 0..1, size 0..0.5, wide 0..1, high 0..2");
        list.push_back({n[0], n[1], n[2], n[3], n[4], n[5], {n[6], n[7], n[8]}});
    }
    out = std::move(list);
    return true;
}

void placePictureStones(std::span<const PictureStone> stones, double scale, bool stochastic, uint32_t seed,
                        double x0, double z0, double x1, double z1, std::vector<PlacedPictureStone>& out) {
    static_assert(sizeof(PlacedStone) == sizeof(PlacedPictureStone));
    static thread_local std::vector<PlacedStone> room(1024); // as many as one patch had at most
    const fl_arr_f32 rows{reinterpret_cast<float*>(const_cast<PictureStone*>(stones.data())), int64_t(stones.size() * 9)};
    const GroundPatch patch{.scale = scale, .x0 = x0, .z0 = z0, .x1 = x1, .z1 = z1, .seed = seed, .mixed = stochastic};
    const SmallMemory memory;
    auto count = size_t(nemi_fdg_stones_place(rows, patch, {room.data(), int64_t(room.size())}));
    if (count > room.size()) {
        room.resize(count);
        count = size_t(nemi_fdg_stones_place(rows, patch, {room.data(), int64_t(room.size())}));
    }
    const size_t before = out.size();
    out.resize(before + count);
    if (count) std::memcpy(static_cast<void*>(out.data() + before), room.data(), count * sizeof(PlacedStone));
}

} // namespace nemi::render
