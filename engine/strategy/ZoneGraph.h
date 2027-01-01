#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::lib::strategy {
// Abilities are permanent bits. Doors are directed; a return path must be explicit.
struct ZoneDef {uint32_t grants=0;bool checkpoint=false,final=false;};
struct ZoneDoor {uint32_t from=0,to=0,required=0;};
struct ZoneGraph {std::vector<ZoneDef> zones;std::vector<ZoneDoor> doors;};
struct ZoneState {
    uint32_t zone=0,checkpoint=0,abilities=0;
    std::vector<uint32_t> visited;
    uint64_t lastCommand=0;
    bool operator==(const ZoneState&)const=default;
};
// The rules are in engine/fledge/zone_graph.fdg.
bool valid(const ZoneGraph& g);
bool valid(const ZoneState& s);
bool compatible(const ZoneGraph& g,const ZoneState& s);
std::optional<ZoneState> beginZones(const ZoneGraph& g,uint32_t start,uint32_t abilities=0);
bool moveZone(const ZoneGraph& g,ZoneState& s,uint32_t target,uint64_t sequence);
bool respawnZone(const ZoneGraph& g,ZoneState& s,uint64_t sequence);
enum class ZoneProofStatus {Safe,Softlock,NoFinal,Invalid,BudgetExceeded};
struct ZoneWitness {uint32_t zone=0,abilities=0,checkpoint=0;bool operator==(const ZoneWitness&)const=default;};
struct ZoneProof {ZoneProofStatus status=ZoneProofStatus::Invalid;std::vector<ZoneWitness> path;size_t explored=0;};
// Exhaustively explores (zone, permanent abilities, checkpoint), not just zone IDs.
// Respawn is optional: enabling it proves safety only when that command is always available.
ZoneProof proveZones(const ZoneGraph& g,const ZoneState& start,bool respawn=false,size_t budget=100000);
}
