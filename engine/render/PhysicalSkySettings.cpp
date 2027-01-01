// The settings and the light of the sky: calls engine/fledge/air_sky.fdg for PhysicalSky.h.
#include "engine/render/PhysicalSky.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render {
using namespace fledge::detail;
namespace {

static_assert(offsetof(PhysicalSkySettings, planetRadius) == offsetof(AirSettings, radius) && offsetof(PhysicalSkySettings, moonTilt) == offsetof(AirSettings, moon_tilt));
static_assert(offsetof(PhysicalSkySettings, groundAlbedo) == offsetof(AirSettings, ground) && offsetof(PhysicalSkySettings, moon) == offsetof(AirSettings, has_moon));

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
AirSettings flat(const PhysicalSkySettings& s) { return std::bit_cast<AirSettings>(s); }

struct Block {
    JsonRows rows;
    explicit Block(const Json& j) { rows.add(j); }
    auto texts() const { return items(std::span(reinterpret_cast<const uint8_t*>(rows.texts.data()), rows.texts.size())); }
    auto spots() const { return items(std::span(reinterpret_cast<const TextSpot*>(rows.rows.data()), rows.rows.size())); }
};

} // namespace

float3 physicalSkyRotate(float3 v, float3 axis, float angle) { return std::bit_cast<float3>(nemi_fdg_air_sky_turn(flat(v), flat(axis), angle)); }

PhysicalSkyCelestial evaluatePhysicalSkyCelestial(const PhysicalSkySettings& s, float3 sunDir) {
    return std::bit_cast<PhysicalSkyCelestial>(nemi_fdg_air_sky_bodies(flat(s), flat(sunDir)));
}

float3 physicalSkyRadiance(const PhysicalSkySettings& s, float3 sunDir, float3 dir, float altitude, int steps, int lightSteps) {
    return std::bit_cast<float3>(nemi_fdg_air_sky_light(flat(s), flat(sunDir), flat(dir), altitude, steps, lightSteps));
}

PhysicalSkyBudget physicalSkyBudget(int quality) {
    const AirSteps n = nemi_fdg_air_sky_steps(quality);
    return {int(n.air), int(n.clouds), int(n.sun), int(n.rays)};
}

PhysicalSkySettings sanitizePhysicalSky(const PhysicalSkySettings& s) { return std::bit_cast<PhysicalSkySettings>(nemi_fdg_air_sky_limits(flat(s))); }

PhysicalSkySettings parsePhysicalSky(const Json& game, const Json& map, std::vector<std::string>* issues) {
    const Block first(game["physicalSky"]), second(map["physicalSky"]);
    const ThreadMemory memory;
    PhysicalSkySettings out;
    const auto wrong = texts(nemi_fdg_air_sky_read(first.texts(), first.spots(), second.texts(), second.spots(), items(std::span(reinterpret_cast<AirSettings*>(&out), 1))));
    if (issues) issues->insert(issues->end(), wrong.begin(), wrong.end());
    return out;
}

} // namespace nemi::render
