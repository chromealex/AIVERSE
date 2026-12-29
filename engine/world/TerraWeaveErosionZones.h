// Authored erosion zones: physical areas where the ground erodes with a given
// coefficient (x erodibility) and optional soil class. Pure deterministic
// integer data, shared by the editor (authoring + gizmos) and the native
// NEREID -> TerraWeave bank bridge (NereidBankProbe::soil / ratePermille).
//
// JSON (map "erosionZones", metres):
//   [{"id":"bank-1","shape":"circle","x":260,"z":205,"radius":12,
//     "soil":"sand","coefficient":2.5},
//    {"id":"rock-ledge","shape":"polygon","points":[[x,z],...],
//     "soil":"rock","coefficient":0}]
// coefficient 0..10 (1 = default rate), soil sand|silt|loam|clay|gravel|rock
// (omitted = keep the probe's soil). Later zones override earlier ones.
// Read and asked in Fledge: engine/fledge/zones.fdg, ErosionZones.cpp.
#pragma once
#include "engine/data/Json.h"
#include "engine/world/nereid/NereidErosion.h"
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::terraweave {

struct ErosionZoneHit {
    bool inside = false;
    std::optional<lib::nereid::ShoreSoil> soil;
    uint32_t ratePermille = 1000; // coefficient x 1000, 0..10000
};

const char* erosionSoilName(lib::nereid::ShoreSoil soil);
std::optional<lib::nereid::ShoreSoil> erosionSoilFromName(const std::string& name);

class ErosionZoneSet {
public:
    // Throws JsonError with what is wrong.
    static ErosionZoneSet parse(const Json& zones);
    ErosionZoneHit at(int64_t xCm, int64_t zCm) const;
    // For x and z of many places at once: the soil or -1, and the rate or -1 for a place that is in no zone.
    void mark(std::span<const int64_t> places, std::span<int32_t> out) const;
    size_t count() const { return rates_.size(); }
    bool empty() const { return rates_.empty(); }

private:
    std::vector<int64_t> shapes_, corners_; // as zones.fdg has them
    std::vector<int32_t> rates_;
};

} // namespace nemi::terraweave
