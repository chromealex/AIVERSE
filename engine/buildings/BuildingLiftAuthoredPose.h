#pragma once
// Immutable synthetic BIM pose binding for the existing lift controller.
// This is derived presentation data, not a second controller or collider owner.
#include "engine/toolkit/BuildingCirculationRuntime.h"
#include "engine/data/Json.h"
#include "engine/core/Fixed.h"
#include <array>
#include <cmath>
#include <optional>
#include <string>
#include <vector>

namespace nemi::building {
struct BuildingLiftAuthoredNodePose {
    std::string id;
    std::array<double,3> translationM{};
    float openFraction=0;
    Vec3 translationFixed{}; // derived from the same rational position as presentation
};
struct BuildingLiftAuthoredFrame {
    std::vector<BuildingLiftAuthoredNodePose> nodes;
    uint64_t revision=0;
};

class BuildingLiftAuthoredLayout {
    using Controller=lib::systems::BuildingLiftController;
    using Pose=lib::systems::BuildingLiftPlatformPose;
public:
    // The feature index belongs to the existing host, never to an imported ID.
    static std::optional<BuildingLiftAuthoredLayout> read(const Json& j,uint32_t feature,std::string* error=nullptr);
    // Exact imported platform footprint in fixed-point coordinates.
    // These are support bounds, not a claim about overhead/door clearance.
    bool supportsPassenger(const Controller& controller,Vec3 minimum,Vec3 maximum,Real feetTolerance)const;
    // Active landing leaves are resolved by stop mask, not naming conventions.
    // Order is negative slide then positive slide along the opening axis.
    struct DoorPair { std::string negative,positive; bool alongX=false; };
    std::optional<DoorPair> landingDoorPair(uint32_t floor)const;
    bool initialize(Controller& controller,std::string* error=nullptr)const{
        return controller.initializeAuthored(floors_,platform_,error);
    }
    // Read the existing authoritative owner. No commands, movement, collision,
    // permission or persistence mutations occur here.
    std::optional<BuildingLiftAuthoredFrame> project(const Controller& controller)const;
    const std::vector<std::string>& parts()const{return names_;}
private:
    std::vector<int64_t> row_; // engine/fledge/lift_layout.fdg
    Pose platform_{};
    std::vector<int64_t> floors_;
    std::vector<std::string> names_; // of the parts, in the order of row_
};
} // namespace nemi::building
