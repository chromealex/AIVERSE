#include "SnowTracks.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::items;

// Functions without ThreadMemory take no memory.
uint64_t trackArea(uint64_t column, uint32_t parts, uint32_t x, uint32_t z) {
    return uint64_t(nemi_fdg_tracks_area(int64_t(column), int32_t(parts), int32_t(x), int32_t(z)));
}
uint32_t trackLimit(std::span<const uint64_t, 3> bulk, TrackRules rules) { return uint32_t(nemi_fdg_tracks_limit(items(bulk), items(rules))); }
void recoverTrack(std::span<uint32_t, 2> track, std::span<const uint64_t, 3> bulk, uint32_t fresh, TrackRules rules) {
    nemi_fdg_tracks_recover(items(track), items(bulk), int64_t(fresh), items(rules));
}
uint64_t pressTrack(TrackBulk bulk, std::span<uint32_t, 2> track, uint64_t place, uint64_t force, uint64_t covered, TrackRules rules) {
    return uint64_t(nemi_fdg_tracks_press(items(bulk), items(track), int64_t(place), int64_t(force), int64_t(covered), items(rules)));
}
bool soundTracks(std::span<const uint32_t> tracks, std::span<const uint64_t> rests, bool planet, TrackRules rules) {
    return nemi_fdg_tracks_sound(items(tracks), items(rests), planet, items(rules));
}
bool tickTracks(TracksTick& t, bool planet, TrackRules rules) {
    const SmallMemory memory;
    return nemi_fdg_tracks_tick(items(rules), planet, items(t.tracks), items(t.rests), items(t.columns), items(t.loads), items(t.newTracks), items(t.newRests), {t.counts, 3});
}
uint32_t trackDepth(std::span<const uint32_t> tracks, uint64_t entity, uint32_t place) {
    return uint32_t(nemi_fdg_tracks_depth(items(tracks), int64_t(entity), int64_t(place)));
}
int64_t trackRelief(std::span<const uint32_t> tracks, uint64_t entity, uint32_t u, uint32_t v, int32_t parts) {
    return nemi_fdg_tracks_relief(items(tracks), int64_t(entity), int64_t(u), int64_t(v), parts);
}
int32_t trackFootprint(const uint32_t (&c)[4], uint64_t force, uint64_t column, TrackRules rules, std::span<uint64_t, 768> out) {
    return nemi_fdg_tracks_footprint(int64_t(c[0]), int64_t(c[1]), int64_t(c[2]), int64_t(c[3]), int64_t(force), int64_t(column), items(rules), items(out));
}
int64_t spreadFootprint(std::span<uint64_t> places, uint64_t wanted) { return nemi_fdg_tracks_spread(items(places), int64_t(wanted)); }
int64_t forceOfImpulse(uint64_t impulse, uint32_t rate) { return nemi_fdg_tracks_pushes(int64_t(impulse), int64_t(rate)); }
uint16_t trackPart(int64_t steps, int64_t side, uint32_t parts) { return uint16_t(nemi_fdg_tracks_part(steps, side, int32_t(parts))); }
} // namespace nemi::fledge
