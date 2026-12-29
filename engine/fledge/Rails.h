// Trains on tracks in Fledge (rails.fdg, which says what each number is). Tracks are the structs of the caller, which Fledge reads where they lie.
#pragma once
#include "Encounters.h"

namespace nemi::fledge {

struct RailRows {
    EncounterMemory tracks, trains;
    std::span<int64_t> route; // of all trains; places of tracks are left in it
};
template <class S> bool soundTracks(EncounterMemory tracks);
template <class S> bool soundRails(const RailRows& r);
// The first number of what these give is -1 if something is not sound.
template <class S> void placedTrains(const RailRows& r, EncounterRow& out);
template <class S> void stepRails(const RailRows& r, EncounterMemory state, EncounterWords blocks, uint32_t tick, S dt, EncounterRow& out);

} // namespace nemi::fledge
