// Rules from files: whole examples and examples with one thing spoilt, 400 for
// each of the readers. What was read and what the faults say; the digests are
// those of the C++ before the move.
#include "Spoilt.h"
#include "engine/mechanics/PerksData.h"
#include "engine/mechanics/RaceSessionData.h"
#include "engine/mechanics/VehicleData.h"
#include "engine/mechanics/laststanding/Data.h"
#include "engine/mechanics/world/RegionResidencyConfig.h"
#include "engine/mechanics/world/SimulationLod.h"
#include "engine/toolkit/Gear.h"
#include "engine/toolkit/voxel/VoxelData.h"
#include "engine/toolkit/voxelgen/VoxelGenData.h"
#include "engine/toolkit/voxelticks/VoxelTicksData.h"
#include "nemilib/mechanics/CombatData.h"
#include "nemilib/mechanics/Data.h"
#include "nemilib/mechanics/EcologyData.h"
#include "nemilib/mechanics/EncounterData.h"
#include "nemilib/mechanics/InteractionData.h"
#include "nemilib/mechanics/MatchObjectivesData.h"
#include "nemilib/mechanics/SensesData.h"
#include "nemilib/mechanics/SportsData.h"
#include "nemilib/mechanics/WeaponData.h"
using namespace nemi;
using namespace nemi::lib::mechanics;
using namespace nemi::lib::systems;
using namespace spoilt;
namespace {
const char kFiles[] =
#include "rules_files.inc"
    ;
#define R(x) [](const Json &j, told::Told &t) { t(x); }
AttackSet attacks() {
  AttackSet s;
  for (int i = 1; i <= 3; ++i) {
    AttackDef d;
    d.windup = uint32_t(2 + i);
    d.active = uint32_t(4 + i);
    s[i] = d;
    s[i].id = i;
  }
  return s;
}
} // namespace
int main() {
  auto files = load(kFiles);
  static const AttackSet defs = attacks();
  static const BlockRegistry blocks = readBlockRegistry(files["blocks"][0]);
  static const VehicleSurfaceTable roads = defaultVehicleSurfaces();
  const Kind kinds[] = {
      {"perks", R(readPerkDefinitions(j))},
      {"summons", R(readSummonPoints(j))},
      {"deck", R(readBattleDeck(j))},
      {"vehicles", R(readVehicleDefinitions(j))},
      {"surfaces", R(readVehicleSurfaces(j, "way.surfaces"))},
      {"zones", R(readVehicleSurfaceZones(j, roads, "map.zones"))},
      {"wheeled",
       [](const Json &j, told::Told &t) {
         VehicleWheeledConfig w;
         vehicleDataDetail::wheeled(j, "a.wheeled", w);
         t(w);
       }},
      {"race", R(readRaceRules(j, "rules.race", 30))},
      {"track", R(readRaceTrack(j, "map.race", Real::fromRatio(5, 2)))},
      {"hits", R(readHitboxes(j, defs))},
      {"encounter", R(readEncounterData(j))},
      {"weapons", R(readWeaponDefinitions(j))},
      {"things", R(readInteractionDefinitions(j))},
      {"goals", R(readObjectiveLayout(j))},
      {"sports", R(readSportsDefinitions(j))},
      {"senses", R(readSenseDefinitions(j))},
      {"story", R(readStory(j))},
      {"last", R(readLastStanding(j))},
      {"ecology", R(readEcologyDefinitions(j))},
      {"animals", R(readEcologyAnimals(j))},
      {"growths", R(readEcologyResources(j))},
      {"blocks", R(readBlockRegistry(j))},
      {"world", R(readVoxelGen(j, blocks))},
      {"steps", R(readVoxelTicks(j, blocks))},
      {"gear", R(readGearCatalog(j, "rules.gear"))},
      {"awake1", R(nemi::world::readRegionResidencyBlock(j))},
      {"awake2", R(nemi::world::readRegionResidency(j))},
      {"awake3", R(nemi::world::readRegionResidencyConfig(j))},
      {"detail", R(nemi::world::readSimulationLod(j))}};
  const uint64_t expected[] = {
      0x97fc72ca21cef0a3ull, 0x54f346851e3b0eedull, 0xd7c4eff7524839bfull,
      0x17b001ab7120606bull, 0x6d190d5161e3dc7full, 0x805b84f40c18db02ull,
      0x9f16238e4a11c463ull, 0x545a701db0dd09dcull, 0x11fccc6c96f7bc2full,
      0x086aaabd771b0bf7ull, 0x33e481cb5d55d9a9ull, 0xfc015e25668e2777ull,
      0x0a1d198ba2ce9002ull, 0xc3ad6788e81dbcdeull, 0x97b730c14cbc0663ull,
      0x718e86e429e24afaull, 0x10013f3bc593f058ull, 0xe2634fb00a35ae82ull,
      0xf59f60aeecaf5539ull, 0xb282e02acc29f8d4ull, 0xd1e6b65b1a379d8full,
      0xd908ec6239e20ab3ull, 0xaf27178c48f2bd11ull, 0xe78b21c08446eb5eull,
      0xd739e657ce8ed00full, 0x3cf751b08e0e6100ull, 0x2e23f956ab7415d5ull,
      0x7667f656ab498d27ull, 0x3ed3e31f78168cefull};
  static_assert(std::size(kinds) == std::size(expected));
  return run("rules", files, kinds, expected);
}
