// game/core_access.fdg owns GameCore's system declarations. Bind its type names to this process's ECS ids.
#include "DeformationCollision.h"
#include "engine/game/ObjectDeformation.h"
#include "engine/game/MapZone.h"
#include "Internal.h"
#include "Native.h"
#include "Arsenal.h"
#include "CampaignFight.h"
#include "Career.h"
#include "Commerce.h"
#include "DirectControl.h"
#include "Driving.h"
#include "Encounters.h"
#include "Environment.h"
#include "FieldOps.h"
#include "GridFields.h"
#include "Mech.h"
#include "ModesData.h"
#include "Progression.h"
#include "Prompts.h"
#include "Raid.h"
#include "RaidData.h"
#include "Script.h"
#include "Sensors.h"
#include "ServiceState.h"
#include "Traffic.h"
#include "engine/sim/CommonComponents.h"
#include "engine/vehicles/VehicleRace.h"
#include "engine/vehicles/Vehicles.h"
#include "fledge/generated/nemi_game_fdg.h"
#include <algorithm>
#include <iterator>
#include <map>
#include <new>
#include <stdexcept>
#include <string>
#include <string_view>

namespace nemi::game {
namespace {

AccessId typeId(std::string_view name) {
    // Sorted by native spelling. Resolve only referenced types, in declaration order.
    struct Type { std::string_view name; AccessId (*id)(); };
#define NEMI_ID(T) {#T, &accessId<T>}
    static constexpr Type types[] = {
        NEMI_ID(AbilityState), NEMI_ID(Advancer), NEMI_ID(Altitude), NEMI_ID(Ammo), NEMI_ID(Area),
        NEMI_ID(ArsenalCrate), NEMI_ID(ArsenalRules), NEMI_ID(ArsenalStore), NEMI_ID(AutoTrainState), NEMI_ID(Belt),
        NEMI_ID(Boarded), NEMI_ID(BridgeLaid), NEMI_ID(Buffs), NEMI_ID(CampaignFight), NEMI_ID(Capture),
        NEMI_ID(CareerRules), NEMI_ID(Cargo), NEMI_ID(Carrier), NEMI_ID(Channel), NEMI_ID(CharacterUnit),
        NEMI_ID(ClaimState), NEMI_ID(Combat), NEMI_ID(CommerceRules), NEMI_ID(CommerceStore), NEMI_ID(Construction),
        NEMI_ID(CoreScratch), NEMI_ID(Crafter), NEMI_ID(CrossingWait), NEMI_ID(CustodyCar), NEMI_ID(DamageTaken),
        NEMI_ID(DefeatGuard), NEMI_ID(DeformationContacts), NEMI_ID(DirectControlConfig),
        NEMI_ID(DirectControlPilot), NEMI_ID(DirectControlStore), NEMI_ID(DrivingConfig), NEMI_ID(DrivingDecks),
        NEMI_ID(DungeonRooms), NEMI_ID(Eater), NEMI_ID(EncAdd), NEMI_ID(EncBossState), NEMI_ID(EncMobState),
        NEMI_ID(EncPreferred), NEMI_ID(EncounterCasts), NEMI_ID(EncounterConfig), NEMI_ID(EncounterStore),
        NEMI_ID(EnvBlizzard), NEMI_ID(EnvState), NEMI_ID(EnvironmentConfig), NEMI_ID(Extractor),
        NEMI_ID(FieldAttackRun), NEMI_ID(FieldOpsRules), NEMI_ID(FieldOpsStore), NEMI_ID(FieldSelfDestruct),
        NEMI_ID(FieldStockpile), NEMI_ID(Footprint), NEMI_ID(Formation), NEMI_ID(GameState), NEMI_ID(Garrison),
        NEMI_ID(GarrisonGrowthMod), NEMI_ID(GridBody), NEMI_ID(GridFieldStore), NEMI_ID(GridFieldsConfig),
        NEMI_ID(GroupTag), NEMI_ID(GrowState), NEMI_ID(Guard), NEMI_ID(Hero), NEMI_ID(InCustody),
        NEMI_ID(Inventory), NEMI_ID(ItemBag), NEMI_ID(LaneNetwork), NEMI_ID(LaneWalker), NEMI_ID(MapRegion),
        NEMI_ID(MapWave), NEMI_ID(MapZone), NEMI_ID(MapZoneIndex), NEMI_ID(MatchOutcome), NEMI_ID(Merging),
        NEMI_ID(Mobile), NEMI_ID(ModePointStats), NEMI_ID(ModesConfig), NEMI_ID(Morale), NEMI_ID(NativeStore),
        NEMI_ID(Needs), NEMI_ID(NeutralSide), NEMI_ID(NeutralSideOf<DirectControlPilot>),
        NEMI_ID(NeutralSideOf<SideAbilities>), NEMI_ID(NeutralSideOf<SideCareer>), NEMI_ID(NeutralSideOf<SideDeck>),
        NEMI_ID(NeutralSideOf<SideFogMemory>), NEMI_ID(NeutralSideOf<SideFogSeen>),
        NEMI_ID(NeutralSideOf<SideMatch>), NEMI_ID(NeutralSideOf<SidePossessed>),
        NEMI_ID(NeutralSideOf<SideProgression>), NEMI_ID(NeutralSideOf<SidePrompt>),
        NEMI_ID(NeutralSideOf<SideRoomCells>), NEMI_ID(NeutralSideOf<SideTerritory>),
        NEMI_ID(NeutralSideOf<SideVisibleCells>), NEMI_ID(NeutralSideOf<SideVision>), NEMI_ID(ObjectDeformation),
        NEMI_ID(Orders), NEMI_ID(Owner), NEMI_ID(PlayerEconomy), NEMI_ID(PlayerInfo), NEMI_ID(PlayerRoster),
        NEMI_ID(PortalState), NEMI_ID(Possessed), NEMI_ID(Production), NEMI_ID(ProgUnit),
        NEMI_ID(ProgressionConfig), NEMI_ID(ProgressionStore), NEMI_ID(Projectile), NEMI_ID(PromptStore),
        NEMI_ID(Pulled), NEMI_ID(RaidPlayer), NEMI_ID(RaidRules), NEMI_ID(RaidStore), NEMI_ID(RaidUse),
        NEMI_ID(RallyPath), NEMI_ID(ResourceStock), NEMI_ID(ResurfaceQueue), NEMI_ID(Retreating),
        NEMI_ID(RoutesConfig), NEMI_ID(RulesConfig), NEMI_ID(ScriptAreaMembership), NEMI_ID(ScriptCommandsConfig),
        NEMI_ID(ScriptCooldowns), NEMI_ID(ScriptData), NEMI_ID(ScriptStats), NEMI_ID(ScriptStore),
        NEMI_ID(ScriptTimers), NEMI_ID(SendGate), NEMI_ID(SensorContacts), NEMI_ID(SensorRules),
        NEMI_ID(ServiceCrew), NEMI_ID(ServiceHold), NEMI_ID(ServiceLedger), NEMI_ID(ServicePassenger),
        NEMI_ID(SettlerRoads), NEMI_ID(Shield), NEMI_ID(SideAbilities), NEMI_ID(SideAllyRequests),
        NEMI_ID(SideAutoBuilt), NEMI_ID(SideCareer), NEMI_ID(SideDeck), NEMI_ID(SideFogMemory),
        NEMI_ID(SideFogSeen), NEMI_ID(SideHand), NEMI_ID(SideMatch), NEMI_ID(SidePossessed),
        NEMI_ID(SideProgression), NEMI_ID(SidePrompt), NEMI_ID(SideRoomCells), NEMI_ID(SideRoster),
        NEMI_ID(SideTerritory), NEMI_ID(SideVisibleCells), NEMI_ID(SideVision), NEMI_ID(SpeedModifier),
        NEMI_ID(Squad), NEMI_ID(Stance), NEMI_ID(StandIn), NEMI_ID(Statuses), NEMI_ID(Summon), NEMI_ID(Suppression),
        NEMI_ID(TeleportBack), NEMI_ID(Trader), NEMI_ID(TrafficCar), NEMI_ID(TrafficConfig), NEMI_ID(TrafficPerson),
        NEMI_ID(TrafficStore), NEMI_ID(Transfer), NEMI_ID(Transform), NEMI_ID(Transit), NEMI_ID(Transport),
        NEMI_ID(TrapState), NEMI_ID(TriggerState), NEMI_ID(TriggersConfig), NEMI_ID(TurnBudget), NEMI_ID(Turret),
        NEMI_ID(Unit), NEMI_ID(UpgradeModifier), NEMI_ID(Veteran), NEMI_ID(VisionScratch), NEMI_ID(Weathering),
        NEMI_ID(Workshop), NEMI_ID(vehicles::RaceState), NEMI_ID(vehicles::VehicleDrive),
        NEMI_ID(vehicles::VehicleOccupant)
    };
#undef NEMI_ID
    const auto it = std::lower_bound(std::begin(types), std::end(types), name,
                                     [](const Type& type, std::string_view key) { return type.name < key; });
    if (it == std::end(types) || it->name != name)
        throw std::logic_error("Unknown GameCore access type: " + std::string(name));
    return it->id();
}

SystemAccess decodeAccess(const std::string& name) {
    // Keep temporary rows out of any active match arena. Only owned strings and ids leave this scope.
    auto* memory = nemi_game_fdg_memory_new(0);
    if (!memory) throw std::bad_alloc();
    struct Restore {
        fl_memory *previous, *memory;
        ~Restore() {
            nemi_game_fdg_memory_use(previous);
            nemi_game_fdg_memory_free(memory);
        }
    } restore{nemi_game_fdg_memory_use(memory), memory};

    const auto rows = nemi_game_fdg_core_access({name.data(), int64_t(name.size())});
    if (const char* error = nemi_game_fdg_error()) throw std::runtime_error(error);
    if (!rows.len) throw std::logic_error("GameCore system without an access declaration: " + name);
    auto malformed = [&] { return std::logic_error("Invalid GameCore access declaration: " + name); };
    if (!rows.ptr || rows.len < 6) throw malformed();
    auto row = [&](int64_t i) -> std::string_view {
        const auto text = rows.ptr[i];
        if (!text.len) return {};
        if (!text.ptr || text.len < 0) throw malformed();
        return {text.ptr, size_t(text.len)};
    };
    auto flag = [&](int i) {
        auto value = row(i);
        if (value != "0" && value != "1") throw malformed();
        return value == "1";
    };
    SystemAccess access;
    if (name != "commands") access.name = name; // setCommandAccess supplies its own name.
    access.structural = flag(0);
    access.orderedSideEffects = flag(1);
    access.stageName = row(2);
    std::vector<AccessId>* groups[] = {&access.reads, &access.writes, &access.resourceReads, &access.resourceWrites};
    size_t group = 0;
    for (int64_t i = 3; i < rows.len; ++i) {
        const auto type = row(i);
        if (type.empty()) {
            if (++group == std::size(groups)) throw malformed();
        } else {
            groups[group]->push_back(typeId(type));
        }
    }
    if (group + 1 != std::size(groups)) throw malformed();
    return access;
}

} // namespace

SystemAccess coreSystemAccess(const std::string& name) {
    // Each caller can extend its copy independently. Failed lookups never populate the cache.
    static thread_local std::map<std::string, SystemAccess> cache;
    if (auto it = cache.find(name); it != cache.end()) return it->second;
    return cache.emplace(name, decodeAccess(name)).first->second;
}

} // namespace nemi::game
