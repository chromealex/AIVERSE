#include "engine/roads/fledge/RoadLooks.h"
#include "engine/fledge/Call.h"
#include "engine/render/SpriteBatch.h"

namespace nemi::fledge {
using namespace detail;

namespace {
static_assert(sizeof(RoadStuff) == sizeof(::RoadStuff) && offsetof(RoadStuff, roughness) == offsetof(::RoadStuff, rough) &&
              offsetof(RoadStuff, light) == offsetof(::RoadStuff, light_red) && offsetof(RoadStuff, shadow) == offsetof(::RoadStuff, shadow));
static_assert(sizeof(RoadBridgeSize) == sizeof(::RoadBridgeSize) && offsetof(RoadBridgeSize, open) == offsetof(::RoadBridgeSize, open));
static_assert(sizeof(RoadPuddleSpot) == sizeof(RoadPuddle) && offsetof(RoadPuddleSpot, dir) == offsetof(RoadPuddle, along_x) &&
              offsetof(RoadPuddleSpot, from) == offsetof(RoadPuddle, from) && offsetof(RoadPuddleSpot, dirt) == offsetof(RoadPuddle, dirt));
static_assert(sizeof(render::SpriteVertex) == sizeof(SpriteCorner) && offsetof(render::SpriteVertex, color) == offsetof(SpriteCorner, color));

template <class Out, class In> Out same(const In& from) {
    static_assert(sizeof(Out) == sizeof(In));
    Out out;
    std::memcpy(&out, &from, sizeof(out));
    return out;
}
} // namespace

std::string roadStuffName(int mat) {
    const ThreadMemory memory;
    return text(nemi_fdg_road_stuff_name(mat));
}
RoadStuff roadStuff(int mat) { return same<RoadStuff>(nemi_fdg_road_stuff(mat)); }
std::string roadBridgePartName(int part) {
    const ThreadMemory memory;
    return text(nemi_fdg_road_part_name(part));
}
RoadStuff roadBridgePart(int part) { return same<RoadStuff>(nemi_fdg_road_part(part)); }
int roadBridgeStuff(std::string_view part) { return nemi_fdg_road_part_stuff(given(part)); }
RoadBridgeSize roadBridgeSize(const RoadBridgeSize& wanted) {
    return same<RoadBridgeSize>(nemi_fdg_road_bridge_size(same<::RoadBridgeSize>(wanted)));
}

int roadRainStep(float level) { return nemi_fdg_road_rain_step(level); }
void wetRoads(int step, std::vector<render::SpriteVertex>& film) {
    nemi_fdg_road_wet(step, {reinterpret_cast<SpriteCorner*>(film.data()), int64_t(film.size())});
}
float roadPuddleGrown(float from, float level) { return nemi_fdg_road_puddle_grown(from, level); }
std::vector<render::SpriteVertex> roadPuddles(std::span<const RoadPuddleSpot> spots, int step) {
    const ThreadMemory memory;
    return copiedAs<render::SpriteVertex>(
        nemi_fdg_road_puddles({reinterpret_cast<RoadPuddle*>(const_cast<RoadPuddleSpot*>(spots.data())), int64_t(spots.size())}, step));
}

void RoadGround::add(int x, int z, std::span<const int16_t> heights) {
    tiles.push_back(int64_t(uint64_t(int64_t(x)) << 32) ^ (int64_t(z) & 0xffffffff));
    steps.insert(steps.end(), heights.begin(), heights.end());
}
float RoadGround::at(float x, float z, float ground) const {
    return nemi_fdg_road_height(items(std::span(tiles)), items(std::span(steps)), x, z, ground);
}

} // namespace nemi::fledge
