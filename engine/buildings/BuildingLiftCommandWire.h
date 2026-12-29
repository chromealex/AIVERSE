#pragma once
// Bounded command codec for the EXISTING authenticated game transport.
// Client -> server request ONLY. This codec does not authenticate a peer,
// open sockets, assign ECS identity or apply state. Server must pass the
// authenticated connection identity to BuildingLiftAuthority::execute.
// Protocol deliberately separate from server->client lift state snapshots.
// engine/fledge/lift_frames.fdg
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::building {
enum class BuildingLiftCommandKind : uint8_t {
    Call, Board, SelectFloor, Exit
};
struct BuildingLiftCommand {
    uint64_t sceneId=0;
    uint64_t actorId=0; // existing ECS Entity::packed()
    uint64_t sequence=0; // strictly increasing per-actor request nonce
    uint32_t liftFeature=0;
    uint32_t floor=0;
    BuildingLiftCommandKind kind=BuildingLiftCommandKind::Call;
};
bool validBuildingLiftCommand(const BuildingLiftCommand&);
bool encodeBuildingLiftCommand(const BuildingLiftCommand&,std::vector<uint8_t>& out,std::string* error=nullptr);
bool decodeBuildingLiftCommand(std::span<const uint8_t> data,BuildingLiftCommand& out,std::string* error=nullptr);
} // namespace nemi::building
