#pragma once
// The rules of tracks in the snow, written in Fledge: snow_tracks.fdg, which says what the numbers in these lists are. engine/physis is what
// other code uses.
#include <cstdint>
#include <span>

namespace nemi::fledge {

using TrackRules = std::span<const uint32_t, 7>;
using TrackBulk = std::span<uint64_t, 3>; // area, bulk, least bulk

uint64_t trackArea(uint64_t column, uint32_t parts, uint32_t x, uint32_t z);
uint32_t trackLimit(std::span<const uint64_t, 3> bulk, TrackRules rules);
void recoverTrack(std::span<uint32_t, 2> track, std::span<const uint64_t, 3> bulk, uint32_t fresh, TrackRules rules);
uint64_t pressTrack(TrackBulk bulk, std::span<uint32_t, 2> track, uint64_t place, uint64_t force, uint64_t covered, TrackRules rules);
bool soundTracks(std::span<const uint32_t> tracks, std::span<const uint64_t> rests, bool planet, TrackRules rules);
struct TracksTick {
    std::span<const uint32_t> tracks;
    std::span<const uint64_t> rests;
    std::span<uint64_t> columns; // six numbers of each
    std::span<const uint64_t> loads; // four numbers of each
    std::span<uint32_t> newTracks;
    std::span<uint64_t> newRests;
    int32_t counts[3]; // tracks, rests, places that sank
};
bool tickTracks(TracksTick& tick, bool planet, TrackRules rules);
uint32_t trackDepth(std::span<const uint32_t> tracks, uint64_t entity, uint32_t place);
// The tracks of a column as a smooth ground at (u, v) in 1/65536 of it, 0 at its edges.
int64_t trackRelief(std::span<const uint32_t> tracks, uint64_t entity, uint32_t u, uint32_t v, int32_t parts);
// The corners and `out`: place, force and area of each.
int32_t trackFootprint(const uint32_t (&corners)[4], uint64_t force, uint64_t column, TrackRules rules, std::span<uint64_t, 768> out);
int64_t spreadFootprint(std::span<uint64_t> places, uint64_t wanted);
int64_t forceOfImpulse(uint64_t impulse, uint32_t rate);
uint16_t trackPart(int64_t steps, int64_t side, uint32_t parts);

} // namespace nemi::fledge
