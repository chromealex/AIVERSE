#include "engine/world/ActorPersistentSession.h"
#include <filesystem>
#include <fstream>
#include "engine/actor/ActorDurableProjectile.h"
// Matches of people in Fledge (match_people.fdg) against the C++ before: whole matches with random rules, maps and keys, everything that a tick
// leaves behind (rows, thrown things, loot, cars, events, the checksum of the match) as one number a kind of match.
// With an argument: the time of a tick.
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/vehicles/VehicleSystems.h"
#include "engine/mechanics/VehiclePersistence.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include "engine/core/Hash.h"
#include "engine/pack/Sha256.h"
static std::FILE* T=nullptr;static bool NOBOT=true,LOCO=false,WIDE=false,PIECES=false;
#include <vector>
#include <cmath>

using namespace nemi;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
    void add(Vec3 v) {
        add(q16(v.x));
        add(q16(v.y));
        add(q16(v.z));
    }
};
std::string hundredths(int64_t v) {
    const int64_t a = v < 0 ? -v : v;
    return (v < 0 ? "-" : "") + std::to_string(a / 100) + "." + std::to_string(a / 10 % 10) + std::to_string(a % 10);
}
struct Dice {
    std::mt19937_64 numbers;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(numbers() % uint64_t(high - low + 1)); }
    bool one(int64_t of) { return in(1, of) == 1; }
    std::string part(int64_t low, int64_t high) { return hundredths(in(low, high)); }
};
std::string number(const char* key, int64_t v) { return std::string("\"") + key + "\":" + std::to_string(v); }

enum Kind { Plain, Mechanics, Bomb, Ring, LastStanding, Blades, Houses, Cars, Crowd, Programs, Alone, Hunters, Homes, Placed, Race, Grounds, Kinds };

const char* const kCar =
    R"({"id":1,"kind":"wheeled","wheeled":{"massMilli":1200000,"torque":[[900,170],[4500,260],[7000,200]],"idleRpm":900,"redlineRpm":7000)"
    R"(,"shiftUpRpm":6300,"shiftDownRpm":2000,"gearsMilli":[3200,2100,1500,1150,920],"finalDriveMilli":3700,"automatic":true,"shiftTicks")"
    R"(:12,"frictionMilli":1100,"lateralGrip":[[0,0],[20,1000],[80,850]],"longitudinalGrip":[[1000,1000],[2000,800]],"wheels":[{"offsetMi)"
    R"(lli":[-800,0,1300],"steered":true},{"offsetMilli":[800,0,1300],"steered":true},{"offsetMilli":[-800,0,-1300],"driven":true,"handbr)"
    R"(ake":true},{"offsetMilli":[800,0,-1300],"driven":true,"handbrake":true}]},"zones":[{"id":1,"centerMilli":[0,500,1500],"halfMilli":)"
    R"([900,500,700],"health":1000,"penalties":[{"stat":"steering","atZeroMilli":600},{"stat":"grip","atZeroMilli":800}]},{"id":2,"center)"
    R"(Milli":[0,500,-1500],"halfMilli":[900,500,700],"health":1200,"critical":true,"penalties":[{"stat":"engine","atZeroMilli":500}]}],")"
    R"(seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]},{"id)"
    R"(":2,"role":"passenger","entryMilli":[1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[2000,0,300]]}]})";

const char* const kSprung =
    R"(,{"id":4,"kind":"wheeled","wheeled":{"massMilli":900000,"maxSteerMilli":120,"suspension":{"stiffness":30000,"dampingMilli":2500000,"travelMilli":250,"antiRoll":4000}},"seats":[{"id":2,"role":"gunner","entryMilli":[-900,0,-300],"enterRadiusMilli":2500,"exitsMilli":[[-2000,0,0]]},{"id":5,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":2500,"exitsMilli":[[-2000,0,300],[2000,0,300],[0,1500,0]]}]})";
const char* const kOthers =
    R"(,{"id":2,"kind":"tracked","tracked":{"massMilli":20000000,"maxSpeedMilli":12000},"seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]}]})"
    R"(,{"id":7,"kind":"hover","maxExitSpeedMilli":9000,"seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]},{"id":3,"role":"passenger","enterRadiusMilli":9000,"exitsMilli":[[2000,0,0]]}]})"
    R"(,{"id":9,"kind":"flight","flight":{"massMilli":900000,"stallSpeedMilli":9000,"recoverSpeedMilli":12000},"seats":[{"id":1,"role":"driver","entryMilli":[-1200,0,300],"enterRadiusMilli":1500,"exitsMilli":[[-2000,0,300],[2000,0,300]]}]})";
const char* const kSurfaces = R"(,"surfaces":{"grass":{"gripMilli":600,"rollingMilli":2500},"oil":{"gripMilli":100}})";
const char* const kTypes[] = {"1", "4", "2", "7", "9"};
std::string raceRules(Dice& d) {
    std::string s = ",\"race\":{" + number("countdownTicks", d.in(0, 40)) + "," + number("finishGraceTicks", d.in(20, 120));
    if (d.one(4)) s += "," + number("timeoutTicks", d.in(60, 200));
    if (d.one(2)) s += "," + number("laps", d.in(1, 2));
    if (d.one(2)) s += ",\"crashDamage\":true";
    if (d.one(2)) s += ",\"vehicles\":{" + number("wrongWayTicks", d.in(5, 20)) + "," + number("respawnWrongWayTicks", d.in(20, 60)) + "," + number("stuckTicks", d.in(0, 1) * d.in(10, 50)) + "," + number("botSkillMilli", d.in(500, 1500)) + "," + number("botRubberBandMilli", d.in(0, 300)) + (d.one(2) ? ",\"raceLaps\":1" : "") + "}";
    return s + "}";
}
std::string trackOf(Dice& d, int people) {
    const int gates = int(d.in(3, 8)); const double far = double(d.in(10, 22));
    auto at = [](double v) { return hundredths(int64_t(std::lround(v * 100))); };
    std::string s = ",\"race\":{" + (d.one(2) ? number("laps", d.in(1, 3)) + "," : std::string()) + "\"checkpoints\":[";
    for (int i = 0; i < gates; ++i) { const double turn = double(i + 1) / gates, a = turn * 6.283185307; const double yaw = turn + 0.25 > 1 ? turn - 0.75 : turn + 0.25;
        s += std::string(i ? "," : "") + "{\"x\":" + at(std::sin(a) * far) + ",\"z\":" + at(std::cos(a) * far) + ",\"yaw\":" + at(yaw) + ",\"width\":" + at(double(d.in(8, 18))) + (d.one(4) ? ",\"respawn\":[" + at(std::sin(a) * far + 1) + "," + at(std::cos(a) * far) + "]" : "") + "}"; }
    s += "]";
    if (d.one(2)) { s += ",\"grid\":["; for (int i = 0; i < people; ++i) s += std::string(i ? "," : "") + "{\"x\":" + at(i % 2 * 4.5 - 6) + ",\"z\":" + at(far + 3 - i / 2 * 2.5) + ",\"yaw\":0.25}"; s += "]"; }
    s += ",\"line\":["; for (int i = 0; i < 16; ++i) { const double a = i / 16.0 * 6.283185307; s += std::string(i ? "," : "") + "[" + at(std::sin(a) * far) + "," + at(std::cos(a) * far) + "]"; }
    return s + "]}";
}
std::string flightOf(Dice& d) { // a chain of up to seven changes
    std::string s = "{\"radius\":" + d.part(0, 40) + ",\"maxDistance\":" + d.part(500, 9000) + ",\"lifetime\":" + d.part(5, 400) + "," + number("splitBudget", d.in(0, 40));
    if (d.one(3)) s += ",\"gravity\":" + d.part(0, 2000) + ",\"verticalSpeed\":" + d.part(-200, 900);
    if (d.one(2)) s += ",\"homing\":true";
    if (d.one(4)) s += ",\"blockTerrain\":false";
    s += ",\"modifiers\":[";
    for (int64_t i = 0, n = d.in(0, 7); i < n; ++i) {
        if (i) s += ",";
        switch (d.in(0, 6)) {
            case 0: s += R"({"kind":"damage","factor":)" + d.part(50, 250); break;
            case 1: s += R"({"kind":"speed","factor":)" + d.part(20, 200); break;
            case 2: s += R"({"kind":"radius","factor":)" + d.part(50, 300); break;
            case 3: s += R"({"kind":"split","count":)" + std::to_string(d.in(2, 5)) + ",\"angle\":" + d.part(0, 36000); break;
            case 4: s += R"({"kind":"split","trigger":"time","count":)" + std::to_string(d.in(2, 5)) + ",\"angle\":" + d.part(500, 9000) + ",\"after\":" + d.part(0, 60); break;
            case 5: s += R"({"kind":"ricochet","count":)" + std::to_string(d.in(1, 4)) + ",\"radius\":" + d.part(200, 3000); break;
            default: s += R"({"kind":"flyThrough","count":)" + std::to_string(d.in(1, 4)) + ",\"falloff\":" + d.part(20, 100);
        }
        s += "}";
    }
    return s + "]}";
}

// What a kind of match adds to another one: `Alone` and `Hunters` are last standing, `Homes` houses, `Placed` a crowd.
Kind likeness(Kind kind) { return kind == Alone || kind == Hunters ? LastStanding : kind == Homes ? Houses : kind == Placed ? Crowd : kind == Race || kind == Grounds ? Cars : kind; }
bool thinks(Kind kind, int k) { return !NOBOT && k > 2 || k > 2 && (kind == Alone || kind == Hunters || kind == Homes); } // nobody commands these

std::string locoOf(Dice& d) {
    std::string s = "{\"gravityMilli\":20000";
    const auto some = [&](const char* key, int64_t low, int64_t high) { if (d.one(3)) s += "," + number(key, d.in(low, high)); };
    const auto may = [&](const char* key) { if (d.one(4)) s += std::string(",\"") + key + "\":" + (d.one(2) ? "true" : "false"); };
    some("accelerationMilli", 5000, 90000); some("brakingMilli", 5000, 90000); some("coyoteTicks", 0, 9); some("bufferTicks", 0, 9); some("maxJumps", 1, 3); some("maxSlopeMilliDegrees", 0, 60000);
    some("ledgeMinHeightMilli", 300, 1300); some("ledgeMaxHeightMilli", 1500, 4000); some("ledgeShimmySpeedMilli", 0, 4000); some("ledgeClimbTicks", 2, 30); some("ledgeRegrabTicks", 0, 20);
    some("swimEnterDepthMilli", 1000, 1300); some("swimFloatDepthMilli", 1300, 1700); some("swimSpeedMilli", 500, 9000); some("buoyancyMilli", 0, 9000); some("waterJumpSpeedMilli", 0, 9000);
    some("dashSpeedMilli", 6000, 30000); some("dashTicks", 1, 12); some("dashCooldownTicks", 0, 30); some("airDashes", 0, 3); some("wallSlideSpeedMilli", 200, 5000); some("wallRunSpeedMilli", 4000, 15000);
    some("wallRunMinSpeedMilli", 0, 4000); some("wallRunGravityScaleMilli", 0, 1500); some("wallRunTicks", 1, 60); some("wallRunCooldownTicks", 0, 20); some("grappleMaxLengthMilli", 3000, 60000);
    some("grappleSpeedMilli", 2000, 40000); some("grappleArriveMilli", 100, 3000); some("grappleReelSpeedMilli", 0, 9000); some("grappleTicks", 5, 90); some("wallReattachTicks", 0, 30); some("glideFallSpeedMilli", 100, 5000);
    some("glideForwardSpeedMilli", 1000, 20000); some("wallJumpPushMilli", 0, 9000);
    for (const char* key : {"autoLedgeGrab", "dashEnabled", "wallSlideEnabled", "wallRunEnabled", "grappleEnabled", "grappleSwing", "grappleSwing", "glideEnabled"}) if (s.find(key) == std::string::npos) may(key);
    return s + "}";
}

std::string rulesOf(Dice& d, Kind as) {
    const Kind kind = likeness(as);
    const char* mode = kind == Bomb ? "bomb" : kind == Ring || kind == LastStanding ? "lastStanding" : d.one(3) ? "elimination" : "deathmatch";
    std::string s = std::string(R"({"actor":{"tickRate":20,"mode":")") + mode + "\",\"weapons\":[";
    const int guns = int(d.in(1, 4));
    for (int i = 0; i < guns; ++i) {
        if (i) s += ",";
        s += "{" + number("damage", d.in(5, 45)) + "," + number("magazine", d.in(3, 30)) + "," + number("reserve", d.in(0, 60)) + "," + number("intervalTicks", d.in(1, 6)) +
             "," + number("reloadTicks", d.in(1, 20)) + "," + number("switchTicks", d.in(1, 8)) + "," + number("price", d.in(0, 900)) + ",\"range\":" + d.part(1000, 9000);
        if (d.one(2)) s += ",\"spread\":" + d.part(0, 5) + ",\"hipSpread\":" + d.part(0, 4) + ",\"moveSpread\":" + d.part(0, 4);
        if (d.one(2)) s += ",\"recoil\":" + d.part(0, 2);
        if (d.one(3)) s += "," + number("pellets", d.in(2, 9));
        if (d.one(3)) s += ",\"automatic\":false";
        if (d.one(3)) s += ",\"penetration\":" + d.part(10, 300);
        if (kind == Programs) s += ",\"bulletSpeed\":" + d.part(300, 12000) + ",\"flight\":" + flightOf(d);
        else if (d.one(3)) {
            s += ",\"bulletSpeed\":" + d.part(3000, 30000) + ",\"bulletGravity\":" + d.part(0, 2000);
            if (d.one(3)) s += R"(,"flight":{"modifiers":[{"kind":"flyThrough","count":2,"falloff":0.5}]})";
        }
        s += "}";
    }
    s += "]," + number("respawnTicks", d.in(3, 40)) + "," + number("roundTicks", kind == LastStanding ? 20000 : d.in(200, 900)) + "," + number("rewindTicks", d.in(0, 12)) + "," +
         number("inputTimeout", d.in(2, 15));
    if (d.one(3)) s += ",\"friendlyFire\":true";
    if (kind == Ring) s += R"(,"zone":{"radius":60,"endRadius":2,"startTick":30,"durationTicks":300,"damagePerSecond":9,"center":[4,0,4]})";
    if (kind == Blades || (kind == Mechanics && d.one(3))) {
        s += ",\"melee\":{\"enabled\":true," + number("damage", d.in(10, 70)) + "," + number("windupTicks", d.in(0, 3)) + "," + number("activeTicks", d.in(1, 4)) + "," +
             number("recoveryTicks", d.in(0, 5)) + "," + number("parryTicks", d.in(0, 6)) + "," + number("staggerTicks", d.in(0, 12)) + ",\"range\":" + d.part(100, 400) +
             ",\"radius\":" + d.part(0, 80) + ",\"guardTurns\":" + d.part(5, 25) + ",\"lockRange\":" + d.part(500, 2000) + "}";
    }
    if (kind != Plain && kind != Ring && !(kind == Blades && d.one(2))) {
        s += R"(,"mechanics":{"enabled":true)";
        for (const char* key : {"healTicks", "reviveTicks", "grenadeFuse", "freezeTicks", "plantTicks", "defuseTicks"}) s += "," + number(key, d.in(1, 6));
        s += "," + number("bleedTicks", d.in(10, 80)) + "," + number("buyTicks", d.in(20, 200)) + "," + number("smokeTicks", d.in(5, 60)) + "," + number("flashTicks", d.in(5, 60)) +
             "," + number("bombTicks", d.in(20, 80)) + "," + number("roundsToWin", d.in(2, 6)) + "," + number("startArmor", d.in(0, 1) * d.in(0, 100)) + "," +
             number("startMoney", d.in(0, 3000)) + ",\"knockdown\":" + (d.one(2) ? "true" : "false") + "}";
        if (d.one(2) || kind == Houses) {
            s += R"(,"gear":[{"id":1,"slot":0,"tier":2,"durability":60,"reduction":400,"zones":1},{"id":2,"slot":1,"tier":2,"durability":40,"reduction":500,"zones":2},)"
                 R"({"id":3,"slot":1,"tier":3,"durability":150,"reduction":550,"zones":2},{"id":4,"slot":2,"tier":1,"durability":1,"wear":0,"capacity":4}])";
        }
    }
    if (LOCO) {
        s += ",\"locomotion\":" + locoOf(d);
        if (!d.one(3)) s += ",\"motor\":{\"jumpSpeed\":" + d.part(500, 1100) + ",\"gravity\":" + d.part(1200, 2500) + ",\"speed\":" + d.part(300, 640) + "}";
    }
    if (!NOBOT) {
        const char* presets[]={"normal","easy","hard","guard","rusher","survivor"};
        s += R"(,"bots":{)"; if(!d.one(5)) s += std::string(R"("preset":")")+presets[d.in(0,5)]+"\","; s += number("navigationBudget", d.one(3)?d.in(16,60):2048);
        if(d.one(3)) s += "," + number("reactionTicks", d.in(0,8)) + "," + number("memoryTicks", d.in(0,60)) + "," + number("sensorTicks", d.in(1,9)) + ",\"sightRange\":" + d.part(500,20000);
        if(d.one(3)) s += ",\"halfFov\":" + d.part(10,50) + ",\"turnPerTick\":" + d.part(1,50) + ",\"aimTolerance\":" + d.part(0,12) + ",\"aimError\":" + d.part(0,3);
        if(d.one(3)) s += ",\"preferredRange\":" + d.part(100,3000) + ",\"arrivalRadius\":" + d.part(10,300) + "," + number("retreatHealth", d.in(0,100)) + "," + number("strafe", d.in(0,1000));
        s += "}";
    }
    if (kind == Cars) s += std::string(R"(,"vehicleCollisions":true,"vehicleTypes":{"vehicles":[)") + kCar + (as == Cars ? "" : kSprung) + (as == Grounds ? kOthers : "") + "]" + (as == Grounds ? kSurfaces : "") + "}";
    if (kind == LastStanding) {
        s += R"(,"lastStanding":{"bounds":{"min":[-60,-60],"max":[60,60]},"zone":{"radius":90,"startTick":150,"phases":[{"wait":20,"shrink":60,"radius":30,"damage":5,"interval":5},)"
             R"({"wait":60,"shrink":60,"radius":0,"damage":30,"interval":5}]},"flight":{"speed":4,"altitude":40,"margin":20,"crossRadius":0,"doorOpen":5},)"
             R"("drop":{"autoDeployHeight":20,"minDeployHeight":10},"supplyDrops":{"firstTick":10,"interval":60,"maxDrops":3,"fall":20,"altitude":50})";
        if(d.one(2))s+=R"(,"bombardment":{"firstTick":130,"interval":40,"duration":30,"radius":25,"warning":10,"shellInterval":3,"shellsPerVolley":4,"shellRadius":9,"damage":20})";
        if(d.one(2))s+=std::string(R"(,"standings":{"knockdowns":)")+(d.one(2)?"true":"false")+",\"finishKnocked\":"+(d.one(2)?"true":"false")+",\"friendlyCredit\":"+(d.one(2)?"true":"false")+"}";
        s+="}";if(d.one(2))s+=R"(,"crate":[{"type":100,"count":1},{"type":3,"count":2}])";
    }
    std::string regions; if(WIDE){ regions=",\"regionOwnership\":{"; if(false) regions+="\"residency\":{"+number("radius",d.in(1,6))+","+number("maxTransitionsPerTick",d.in(1,3))+"}"; regions+="}"; }
    std::string lod; if(!NOBOT&&!d.one(3)) lod=",\"simulationLod\":{"+number("hotCells",d.in(0,1))+","+number("warmCells",d.in(1,9))+","+number("warmTicks",d.in(1,5))+","+number("coldTicks",d.in(5,12))+"}";
    return s + "}" + (as == Race ? raceRules(d) : std::string()) + lod + regions + "}";
}

std::string watersOf(Dice& d) {
    std::string one, two;
    const auto pair = [&] { return "[" + d.part(-1500, 1500) + "," + d.part(-1500, 1500) + "]"; };
    const auto heights = [&](int64_t up) { const int64_t top = d.in(80, up); return ",\"surfaceY\":" + hundredths(top) + ",\"bottomY\":" + hundredths(-d.in(10, 90)) + (d.one(2) ? "," + number("priority", d.in(-2, 2)) : ""); };
    const int n = int(d.in(1, 6));
    for (int i = 0; i < n; ++i) {
        std::string w = "{" + heights(330);
        w.erase(1, 1);
        switch (d.in(0, 5)) {
        case 0: w += ",\"kind\":\"lake\",\"shape\":\"disc\",\"center\":[" + d.part(-1200, 1200) + ",0," + d.part(-1200, 1200) + "],\"radius\":" + d.part(100, 900); break;
        case 1: w += ",\"shape\":\"polygon\",\"points\":[" + pair() + "," + pair() + "," + pair() + "," + pair() + "]"; break;
        case 2: case 3: {
            const auto p = [&] { auto q = pair(); q.back() = ','; return q + d.part(100, 500) + "]"; };
            w += ",\"kind\":\"river\",\"shape\":\"river\",\"points\":[" + p() + "," + p() + "," + p() + "]";
            if (d.one(2)) w += ",\"currentField\":{\"nodes\":[[1,0.2,0],[2,0,0.1],[1,0,0]]}";
            if (!d.one(3)) w += ",\"grade\":{\"origin\":" + pair() + ",\"risePerMetre\":[" + d.part(-9, 9) + "," + d.part(-9, 9) + "]}";
            break; }
        case 4: w += d.one(3) ? ",\"enabled\":false,\"shape\":\"infinite\"" : ",\"shape\":\"infinite\""; break;
        default: w += ",\"center\":[" + d.part(-1200, 1200) + ",0," + d.part(-1200, 1200) + "],\"halfExtents\":[" + d.part(100, 900) + "," + d.part(100, 900) + "]";
            if (d.one(2)) w += ",\"vortices\":[[1,2,3,1,0],[4,2,3,1,0.5]]";
        }
        one += std::string(i ? "," : "") + w + "}";
    }
    if (d.one(2)) two = ",\"entities\":[{\"pos\":" + pair() + ",\"components\":{\"Transform\":{\"y\":" + d.part(-20, 60) + "},\"NereidWater\":{\"surfaceY\":2,\"bottomY\":-1,\"shape\":\"disc\",\"radius\":5}}},{\"pos\":[1,1],\"components\":{}}]";
    return ",\"nereidWater\":{\"surfaces\":[" + one + "]}" + two;
}

std::string mapOf(Dice& d, Kind as, int people) {
    const Kind kind = likeness(as);
    std::string players, spawns, boxes = WIDE ? R"({"id":1,"min":[-900,-2,-900],"max":[900,0,900]})" : R"({"id":1,"min":[-120,-2,-120],"max":[120,0,120]})", loot, cars;
    std::vector<std::pair<int64_t, int64_t>> starts;
    for (int i = 0; i < people; ++i) {
        const bool bot = i >= 2 && (!NOBOT || kind == LastStanding || kind == Houses || d.one(4));
        players += std::string(i ? "," : "") + "{" + number("team", kind == Bomb || i < 2 ? 1 + i % 2 : d.in(1, 4)) + (bot ? ",\"bot\":true}" : "}");
        const int64_t x = -1400 + 700 * (i % 5) + d.in(-150, 150), z = -1200 + 800 * (i / 5 % 4) + d.in(-150, 150);
        starts.push_back({x, z});
        spawns += std::string(i ? "," : "") + "[" + hundredths(x) + ",0.01," + hundredths(z) + "]";
    }
    for (int i = 0; i < (as == Race ? people + 1 : as == Grounds ? 8 : kind == Cars ? 5 : 3); ++i) {
        const int64_t x = d.in(-1500, 1500), z = d.in(-1500, 1500);
        starts.push_back({x, z});
        cars += std::string(i ? "," : "") + "{\"pos\":[" + hundredths(x) + ",0.01," + hundredths(z) + "]" + ((as == Race ? i < people : as == Grounds ? i < 7 : kind == Cars && i < 4) ? std::string(",\"type\":") + (as == Cars ? "1" : kTypes[d.in(0, as == Race ? 1 : 4)]) + ",\"yaw\":" + d.part(0, 99) : "") + "}";
    }
    for (int i = 0; i < (kind == Houses ? 0 : 40); ++i) {
        const int64_t x = d.in(-1800, 1800), z = d.in(-1800, 1800);
        const auto at = hundredths;
        bool free = true;
        for (const auto& p : starts) free &= p.first < x - 250 || p.first > x + 550 || p.second < z - 250 || p.second > z + 550;
        if (!free) continue;
        boxes += R"(,{"id":)" + std::to_string(i + 2) + ",\"min\":[" + at(x) + ",0," + at(z) + "],\"max\":[" + at(x + d.in(20, 300)) + "," + d.part(40, 350) + "," +
                 at(z + d.in(20, 300)) + "]" + (d.one(2) ? ",\"penetration\":" + d.part(10, 200) : "") + (as == Grounds && d.one(3) ? std::string(",\"surface\":\"") + (d.one(2) ? "oil" : "ice") + "\"" : "") + (LOCO && d.one(2) ? ",\"ledge\":true" : "") + "}";
    }
    for (int i = 0; i < 30; ++i) {
        const int64_t type = d.one(3) ? 100 : d.in(1, 9);
        loot += std::string(i ? "," : "") + "{\"pos\":[" + d.part(-1500, 1500) + ",0.01," + d.part(-1500, 1500) + "]," + number("type", type) + "," + number("count", d.in(1, 4)) + "}";
    }
    if (WIDE) for (int i = 0; i < 25; ++i) {
        loot += ",{\"pos\":[" + d.part(-70000, 70000) + ",0.01," + d.part(-70000, 70000) + "]," + number("type", d.in(1, 9)) + "," + number("count", d.in(1, 4)) + "}";
        if (i < 8) cars += ",{\"pos\":[" + d.part(-70000, 70000) + ",0.01," + d.part(-70000, 70000) + "]" + (kind == Cars && as != Race && d.one(2) ? ",\"type\":1}" : "}");
    }
    std::string s = "{\"players\":[" + players + "],\"spawns\":[" + spawns + "],\"colliders\":[" + boxes + "]";
    if (kind != Plain && kind != Ring && kind != Blades)
        s += ",\"loot\":[" + loot + "],\"vehicles\":[" + cars + R"(],"ladders":[{"min":[-3,0,-3],"max":[0,5,0]}],"bombSites":[{"min":[-8,0,-8],"max":[8,3,8]}])";
    if (LOCO && !d.one(4)) s += watersOf(d);
    if (as == Race) s += trackOf(d, people);
    if (as == Grounds) s += R"(,"surfaces":[{"surface":"grass","min":[-9.5,-20],"max":[2,20]},{"surface":"oil","min":[-3,-3],"max":[6,9]}])";
    if (kind == Houses) {
        s += ",\"buildings\":[";
        const char* places[] = {"[19,0,-20]", "[19,0,4]", "[-33,0,-20]", "[-33,0,6]"};
        for (int i = 0; i < 4; ++i)
            s += std::string(i ? "," : "") + "{\"pos\":" + places[i] + "," + number("yaw", d.in(0, 3)) + "," + number("seed", d.in(1, 90)) + ",\"building\":{" + number("floors", d.in(2, 4)) +
                 "},\"loot\":[1,2,9,1,2,9,201,202,203,204,1,2,9]}";
        s += "]";
    }
    return s + "}";
}

struct Seen {
    int64_t shots = 0, hits = 0, downed = 0, dead = 0, thrown = 0, driven = 0, climbed = 0, planted = 0, rounds = 0, ended = 0, events = 0, acting = 0, staggered = 0, upstairs = 0, struck = 0, split = 0, jumped = 0;
};

// The C++ found out only on waking that it does not know a part: Fledge says so when it reads.
bool knows(const std::string& b) {
    Archive a(b); uint32_t schema = 0, count = 0; a(schema, count);
    for (uint32_t i = 0; i < count && a.ok(); ++i) {
        uint64_t id, revision; int32_t x, y, z; uint32_t parts, version, size; std::string name, bytes;
        a(id, x, y, z, revision, parts); world::regionColdBytes(a, name, 128); a(version); world::regionColdBytes(a, bytes, 1024); size = uint32_t(bytes.size());
        if (parts != 1 || version != 1 || size != (name == "aiverse.actor.loot" ? 45u : name == "aiverse.actor.vehicle" ? 73u : 0u) || !size) return false;
    }
    return a.ok();
}

void leave(Digest& all, Simulation& sim, Seen& seen) {
    auto& host = actor::host(sim);
    for (const auto& a : host.snapshots(sim)) {
        all.add(a.pos);
        all.add(a.velocity);
        for (const int64_t v : {int64_t(a.slot), int64_t(a.team), int64_t(a.life), int64_t(a.health), int64_t(a.armor), int64_t(a.ammo), int64_t(a.reserve), int64_t(a.money),
                                int64_t(a.weaponIndex), int64_t(a.owned), int64_t(a.downed), int64_t(a.shots), int64_t(a.hits), int64_t(a.kills), int64_t(a.nextFire),
                                int64_t(a.reloadUntil), int64_t(a.switchUntil), int64_t(a.respawnAt), int64_t(a.bleedUntil), int64_t(a.blindUntil), int64_t(a.lastDamage),
                                int64_t(a.vehicle), int64_t(a.climbing), int64_t(a.frozen), int64_t(a.crouched), int64_t(a.prone), int64_t(a.aiming), int64_t(a.fireHeld),
                                int64_t(a.activeAction), int64_t(a.actionUntil), int64_t(a.actionTarget), int64_t(a.parryUntil), int64_t(a.staggerUntil), int64_t(a.lockTarget),
                                int64_t(a.blockHeld), int64_t(a.meleeHasTip), int64_t(a.melee.attack), int64_t(a.melee.started), q16(a.recoil), q16(a.yaw), q16(a.pitch)})
            all.add(v);
        for (int i = 0; i < 4; ++i) all.add(int64_t(a.storedAmmo[i]) << 32 | int64_t(a.storedReserve[i]) << 8 | int64_t(a.attachments[i]));
        all.add(a.meleeTip);
        all.add(a.actionOrigin);
        for (const auto& i : a.bag) all.add(int64_t(i.type) << 32 | i.count);
        seen.downed += a.downed;
        seen.dead += a.health <= 0;
        seen.upstairs += a.pos.y > 2_fx && a.grounded;
        seen.climbed += a.climbing;
        seen.driven += a.vehicle != 0;
        seen.acting += a.activeAction != actor::Action::None;
        seen.staggered += a.staggerUntil > sim.tick();
    }
    for (const auto& p : host.projectiles(sim)) {
        all.add(p.pos);
        all.add(p.velocity);
        all.add(int64_t(p.id) << 32 | p.expires);
        all.add(int64_t(p.kind) << 32 | p.damage);
        all.add(q16(p.remaining));
        all.add(q16(p.penetration));
        for (size_t i = 0; i < p.piercedCount; ++i) all.add(p.pierced[i]);
        seen.thrown += p.kind != 0;
        seen.split += p.program.origin == projectile::FlightOrigin::Split;
        seen.jumped += p.program.origin == projectile::FlightOrigin::Ricochet;
    }
    for (const auto& l : host.loot(sim)) {
        all.add(l.pos);
        all.add(int64_t(l.id) << 40 | int64_t(l.type) << 20 | l.count);
        all.add(int64_t(l.ammo) << 32 | l.reserve);
        all.add(l.attachments);
    }
    for (const auto& v : host.vehicles(sim)) {
        all.add(v.pos);
        all.add(int64_t(v.driver) << 32 | v.health);
    }
    if (auto* hits = sim.world().resource<GridHits>()) {
        for (const auto& h : hits->queue) all.add(int64_t(h.target.index) << 40 | int64_t(h.slot) << 32 | uint32_t(h.amount)), ++seen.struck;
        hits->queue.clear();
    }
    const auto& s = host.state(sim);
    for (const int64_t v : {int64_t(s.round), int64_t(s.winner), int64_t(s.nextObject), int64_t(s.match.start), int64_t(s.match.end), int64_t(s.match.bombExplodes),
                            int64_t(s.match.scoreA), int64_t(s.match.scoreB), int64_t(s.match.winner), int64_t(s.match.planted), int64_t(s.match.carrier), int64_t(s.history.size())})
        all.add(v);
    for (const auto v : s.lastStanding.lastAttacker) all.add(v);
    for (const auto v : s.lastStanding.lastWeapon) all.add(v);
    for (const auto& e : sim.events()) {
        all.add(int64_t(e.type) << 32 | e.player);
        all.add(e.value);
        all.add(e.pos);
        ++seen.events;
    }
    all.add(int64_t(sim.checksum()));
    seen.planted += s.match.planted;
}

Real towards(Dice& d, Vec3 way) { // the turn that looks along `way`, a little off
    Real best = {}, most = -1000000_fx;
    for (int i = 0; i < 64; ++i) {
        const Real yaw = Real::fromRatio(i, 64);
        const Vec3 look = actor::direction(yaw, {});
        const Real same = look.x * way.x + look.z * way.z;
        if (most < same) most = same, best = yaw;
    }
    return best + fromQ16(d.in(-600, 600));
}

std::string sha(const std::string& s) { const auto h = pack::sha256(s.data(), s.size()); return pack::toHex(h.data(), h.size()); }
// A world in pieces over the map: ground that fits along the edges, walls, triangles. `files` gets their texts.
std::string worldOf(uint64_t seed, std::map<std::string, std::string>& files) {
    Dice d{std::mt19937_64(seed * 31 + 7)};
    const int side = int(d.in(0, 2)) == 0 ? 64 : d.one(2) ? 128 : 200, n = int(d.in(2, 6)), most = 640 / side;
    const auto high = [&](int64_t x, int64_t z) { std::mt19937_64 g(uint64_t(x * 7919 + z * 104729) ^ seed); g(); return hundredths(int64_t(g() % 90) - 60); };
    std::string chunks, assets;
    for (int x = -most; x <= most; ++x) for (int z = -most; z <= most; ++z) {
        if (d.one(7)) continue;
        std::string t = "{";
        if (!d.one(3)) {
            t += "\"terrain\":{\"resolution\":" + std::to_string(n) + ",\"heights\":[";
            for (int j = 0; j < n; ++j) for (int i = 0; i < n; ++i) t += (i || j ? "," : "") + high(int64_t(x) * (n - 1) + i, int64_t(z) * (n - 1) + j);
            t += "]}";
        }
        if (!d.one(4)) {
            t += std::string(t.size() > 1 ? "," : "") + "\"boxes\":[";
            for (int i = 0, c = int(d.in(1, 9)); i < c; ++i) {
                const int64_t bx = d.in(0, side * 100 - 700), bz = d.in(0, side * 100 - 700), by = d.in(-100, 50);
                t += std::string(i ? "," : "") + "{\"min\":[" + hundredths(bx) + "," + hundredths(by) + "," + hundredths(bz) + "],\"max\":[" + hundredths(bx + d.in(20, 700)) + "," + hundredths(by + d.in(20, 400)) + "," + hundredths(bz + d.in(20, 700)) + "]}";
            }
            t += "]";
        }
        if (d.one(3)) {
            t += std::string(t.size() > 1 ? "," : "") + "\"collision\":{\"vertices\":[";
            for (int i = 0; i < 5; ++i) t += std::string(i ? "," : "") + "[" + hundredths(1000 + i * 131 + d.in(0, 100)) + "," + hundredths(d.in(0, 300)) + "," + hundredths(1000 + i * i * 97 + d.in(0, 90)) + "]";
            t += "],\"indices\":[0,1,2,1,2,3,2,3,4]}";
        }
        t += "}";
        const std::string name = "p" + std::to_string(x + most) + "_" + std::to_string(z + most) + ".json";
        files[name] = t;
        assets += (assets.empty() ? "\"" : ",\"") + name + "\":\"" + sha(t) + "\"";
        chunks += (chunks.empty() ? "{" : ",{") + std::string("\"cell\":[") + std::to_string(x) + ",0," + std::to_string(z) + "],\"file\":\"" + name + "\",\"reservedBytes\":1048576}";
    }
    return ",\"world\":{\"async\":true,\"cellSize\":" + std::to_string(side) + ",\"maxResidentBytes\":1073741824,\"maxResidentChunks\":" + std::to_string(d.one(12) ? 12 : 4096) + ",\"maxJobs\":" + std::to_string(d.in(2, 6)) +
        ",\"maxStagingBytes\":" + std::to_string(d.in(2, 6) * 1048576) + ",\"retryUpdates\":" + std::to_string(d.in(1, 3)) + ",\"assets\":{" + assets + "},\"chunks\":[" + chunks + "]}}";
}

std::map<std::string,int> HANDED;
void sealed(const std::string& dir) {
    std::vector<std::string> names; for (const auto& f : std::filesystem::directory_iterator(dir)) names.push_back(f.path().filename().string());
    std::sort(names.begin(), names.end()); std::string all;
    for (const auto& n : names) { std::ifstream f(dir + "/" + n, std::ios::binary); all += n + "\n" + std::string(std::istreambuf_iterator<char>(f), {}); }
    std::fprintf(T, "E %s\n", sha(all).c_str());
}
double play(Digest& all, Seen& seen, uint64_t seed, Kind as, int people, int ticks, bool look) {
    const Kind kind = likeness(as);
    Dice d{std::mt19937_64(seed)};
    const std::string rt=rulesOf(d,as);std::string mt=mapOf(d,as,people);std::map<std::string,std::string> files;if(PIECES){mt.pop_back();mt+=worldOf(seed,files);} const auto rules = Json::parse(rt), map = Json::parse(mt);
    std::fprintf(T,"M %llu %d %d %d\n%s\n%s\n",(unsigned long long)seed,int(as),int(actor::readConfig(rules).tickRate),(kind==Crowd||kind==Programs||as==Placed||(!NOBOT&&as==Homes))?1:0,rt.c_str(),mt.c_str());
    auto sim = std::make_unique<Simulation>(SimConfig{seed, actor::readConfig(rules).tickRate, 0}, std::make_unique<game::GameCore>());
    if (kind==Crowd||kind==Programs||as==Placed||(!NOBOT&&as==Homes)){sim->world().setResource<SharedMatch>(SharedMatch{});sim->world().setResource<GridHits>(GridHits{});}
    try { sim->setup(rules, map); } catch (const std::logic_error& e) { if (!PIECES) throw; std::fprintf(stderr, "at the beginning: %s\n", e.what()); return 0; } // a driver behind the border of a region
    actor::ActorHost* H = &actor::host(*sim);
    if (PIECES) {
        for (const auto& [name, text] : files) std::fprintf(T, "N %s %s\n", name.c_str(), text.c_str());
        H->setContentReader([files](const std::string& f, std::string& out) { const auto it = files.find(f); if (it == files.end()) return false; out = it->second; return true; });
    }
    std::vector<Entity> units;
    const std::string content = "match " + std::to_string(seed), dir = std::string(std::getenv("DISK")) + "/" + std::to_string(int(as)) + "_" + std::to_string(seed);
    bool wrongKeys = false; const bool later = std::getenv("ASYNC") != nullptr;
    std::array<uint8_t,16> uuid; for (int i = 0; i < 16; ++i) uuid[size_t(i)] = uint8_t(seed >> (i % 3) | 1);
    auto keep = std::make_unique<actor::ActorPersistentSession>(*sim, *H, content, size_t(64) << 20);
    std::filesystem::create_directories(dir);
    if (!keep->start(dir, uuid, false, later)) { std::fprintf(stderr, "cannot start\n"); std::fprintf(T, "J n\n"); return 0; }
    std::string id; for (auto x : uuid) id += " " + std::to_string(int(x));
    std::fprintf(T, "O %s %d%s\n", dir.c_str(), int(later), id.c_str());
    if (kind == Crowd || kind == Programs || (!NOBOT&&as==Homes)) {
        sim->world().setResource<GridHits>(GridHits{});
        for (int i = 0; i < 30; ++i) {
            units.push_back(sim->world().create());
            sim->world().add<GridBody>(units.back(), GridBody{});
        }
    }
    const auto set = [&](int i) { // a unit that stands around, or a building, now and then right on somebody
        GridBody b;
        b.team = uint8_t(d.in(0, 3));
        b.structure = i % 5 == 0;
        const Vec3 at = b.structure && d.one(3) ? H->character(*sim, uint8_t(d.in(1, people))).pos : Vec3{fromQ16(d.in(-14 * 65536, 14 * 65536)), {}, fromQ16(d.in(-14 * 65536, 14 * 65536))};
        const Real wide = fromQ16(b.structure ? d.in(65536, 3 * 65536) : d.in(20000, 90000));
        b.radius = b.structure ? Real{} : wide;
        b.min = at - Vec3{wide, {}, wide};
        b.max = at + Vec3{wide, fromQ16(d.in(65536, 3 * 65536)), wide};
        *sim->world().tryGet<GridBody>(units[size_t(i)]) = b;
        std::fprintf(T,"U %d %d %d %lld %lld %lld %lld %lld %lld %lld\n",i,int(b.team),int(b.structure),(long long)q16(b.radius),(long long)q16(b.min.x),(long long)q16(b.min.y),(long long)q16(b.min.z),(long long)q16(b.max.x),(long long)q16(b.max.y),(long long)q16(b.max.z));
    };
    for (size_t i = 0; i < units.size(); ++i) set(int(i));
    double spent = 0;
    std::vector<uint32_t> sequence(size_t(people), 0);
    std::vector<int64_t> still(size_t(people), 0);
    std::vector<uint8_t> aim(size_t(people), 1);
    for (int t = 0; t < ticks && !sim->result(); ++t) {
        for (int k = 1; k <= people; ++k) {
            if (thinks(as, k)) continue;
            if (d.one(6)) aim[size_t(k - 1)] = uint8_t(d.in(1, people));
            if (kind != Cars && d.one(40)) still[size_t(k - 1)] = d.in(5, 25); // stands for a while: heals, plants, helps, climbs
            if (d.one(4)) continue; // nothing new from this one
            const auto me = H->character(*sim, uint8_t(k)), other = H->character(*sim, aim[size_t(k - 1)]);
            const Vec3 way = other.pos - me.pos;
            actor::Input i;
            i.sequence = ++sequence[size_t(k - 1)];
            i.viewTick = sim->tick() - uint32_t(d.in(0, std::min<int64_t>(6, sim->tick())));
            i.yaw = towards(d, way);
            i.pitch = d.one(5) ? fromQ16(d.in(-8000, 8000)) : fromQ16(d.in(-700, 300));
            i.forward = d.one(3) ? 0 : int32_t(d.in(-300, 1000));
            i.right = d.one(2) ? 0 : int32_t(d.in(-1000, 1000));
            i.buttons = 0;
            for (uint32_t bit = 0; bit < 13; ++bit)
                if (d.one(bit == 0 ? 2 : 9)) i.buttons |= 1u << bit;
            if (LOCO) for (uint32_t bit : {1u, 13u, 14u, 15u}) if (d.one(bit == 14 ? 9 : 3)) i.buttons |= 1u << bit;
            if (LOCO && d.one(8)) i.action = actor::Action::Interact;
            if (LOCO && d.one(2)) i.pitch = fromQ16(d.in(-1000, 12000)), i.forward = int32_t(d.in(300, 1000)), i.buttons &= ~uint32_t(actor::Crouch | actor::Prone);
            if (d.one(2)) i.buttons |= actor::Fire;
            if (d.one(5)) i.action = actor::Action(d.in(1, 10));
            if (still[size_t(k - 1)] > 0) {
                --still[size_t(k - 1)];
                if (me.climbing && d.one(2)) i.forward = int32_t(d.in(-1000, 1000)), i.right = 0;
                else i.forward = i.right = 0;
                i.buttons &= actor::Crouch | actor::Prone | actor::Aim;
                i.action = me.activeAction != actor::Action::None ? actor::Action::None : d.one(3) ? actor::Action::Plant : d.one(2) ? actor::Action::Heal : actor::Action::Interact;
                if (false && !me.climbing && me.activeAction == actor::Action::None && d.one(8)) {
                    auto moved = H->character(*sim, uint8_t(k));
                    if (d.one(2)) moved.pos = {fromQ16(d.in(-2 * 65536, -65536)), Real::fromRatio(1, 100), fromQ16(d.in(-2 * 65536, -65536))}; // the ladder within the site
                    else moved.pos = other.pos + Vec3{1_fx, {}, {}};
std::fprintf(T,"W %d %lld %lld %lld\n",k,(long long)q16(moved.pos.x),(long long)q16(moved.pos.y),(long long)q16(moved.pos.z));
                }
            }
            i.argument = uint32_t(d.one(3) ? d.in(5, 8) : d.in(0, 4));
            auto c = actor::command(uint8_t(k), i);
            c.tick = sim->tick() + (d.one(9) ? uint32_t(d.in(1, 4)) : 0u); { actor::Input back; if (!actor::decodeInput(c, back)) { if (!d.one(300)) continue; wrongKeys = true; } }
            {std::fprintf(T,"C %d %u %u",k,unsigned(c.tick),unsigned(c.seq));for(auto v:c.args)std::fprintf(T," %lld",(long long)v);std::fprintf(T,"\n");}
sim->inject(c);
        }
        if (false && (((kind == Plain || kind == Mechanics) && seed % 3 != 0 && t % 70 == 0) || (as == Homes && t % 50 == 5)))
            for (int k = 1; k <= people; ++k) { // far from each other, or into the houses
                auto me = H->character(*sim, uint8_t(k));
                if (me.vehicle || me.health <= 0) continue;
                if (as == Homes) { static const int px[]={19,19,-33,-33}, pz[]={-20,4,-20,6}; const int w = int(d.in(0,3)); me.pos = {Real::fromInt(px[w]) + fromQ16(d.in(65536, 9*65536)), d.one(2) ? Real::fromRatio(1,100) : Real::fromRatio(int64_t(d.in(300,340)),100), Real::fromInt(pz[w]) + fromQ16(d.in(65536, 9*65536))}; }
                else if (me.health = 100, std::fprintf(T,"H %d 100\n",k), true) me.pos = {Real::fromInt(k == 3 ? 112 : -112) + fromQ16(d.in(-65536*5,65536*5)), Real::fromRatio(1,100), Real::fromInt(k == 3 ? 112 : -112) + fromQ16(d.in(-65536*5,65536*5))};
                std::fprintf(T,"W %d %lld %lld %lld\n",k,(long long)q16(me.pos.x),(long long)q16(me.pos.y),(long long)q16(me.pos.z));
            }
        if (!units.empty() && d.one(2)) set(int(d.in(0, 29)));
        if (false)
            for (int k = 1; k <= people; ++k) { // into the cars, and off
                auto me = H->character(*sim, uint8_t(k));
                if (me.vehicle || me.health <= 0 || !d.one(4)) continue;
                const auto cars = H->vehicles(*sim);
                me.pos = cars[size_t(d.in(0, int64_t(cars.size()) - 1))].pos + Vec3{Real::fromRatio(-15, 10), Real::fromRatio(1, 100), {}};
                std::fprintf(T,"W %d %lld %lld %lld\n",k,(long long)q16(me.pos.x),(long long)q16(me.pos.y),(long long)q16(me.pos.z));actor::Input i;
                i.sequence = ++sequence[size_t(k - 1)];
                i.viewTick = sim->tick();
                i.action = actor::Action::Interact;
                auto c = actor::command(uint8_t(k), i);
                c.tick = sim->tick();
                {std::fprintf(T,"C %d %u",k,unsigned(c.seq));for(auto v:c.args)std::fprintf(T," %lld",(long long)v);std::fprintf(T,"\n");}
sim->inject(c);
            }
        if (false) {const int k=int(d.in(1,people)),v=int(d.in(1,20));H->character(*sim, uint8_t(k)).health = v;std::fprintf(T,"H %d %d\n",k,v);}
        if (std::getenv("SAVES") && t % 23 == 11) {
            const auto sum = [](const std::string& b) { Hasher h; h.str(b); return (unsigned long long)h.value(); };
            const auto put = [&] { std::string b; Archive a(&b); a.formatVersion = 13; if (!H->serializeState(*sim, a)) std::fprintf(stderr, "no save\n"); return b; };
            const auto get = [&](const std::string& b) { Archive a(static_cast<const std::string&>(b)); a.formatVersion = 13; try { return H->serializeState(*sim, a); } catch (const std::exception&) { return false; } };
            const std::string good = put();
            std::fprintf(T, "F %zu %llu", good.size(), sum(good));
            for (int i = 0; i < 40; ++i) {
                std::string bad = good;
                // Every second change close to the begin: rows of people, shots, cars; the rest anywhere.
                const size_t at = size_t(d.in(0, i % 2 ? std::min<int64_t>(int64_t(good.size()) - 1, 2500) : int64_t(good.size()) - 1));
                const int64_t kinds[] = {0, 1, uint8_t(good[at]) + 1, uint8_t(good[at]) - 1, d.in(0, 255)};
                bad[at] = char(uint8_t(kinds[d.in(0, 4)]));
                const bool took = get(bad);
                std::fprintf(T, " %zu %d %d %llu %d", at, int(uint8_t(bad[at])), int(took), took ? sum(put()) : 0ull, int(took && H->validatePortableWorld(sim->world(), sim->tick())));
                if (took && std::getenv("WHY")) { const auto b = put(); if (b != bad) { std::fprintf(stderr, "at %zu size %zu %zu:", at, bad.size(), b.size()); int n = 0; for (size_t q = 0; q < std::min(b.size(), bad.size()) && n < 6; ++q) if (b[q] != bad[q]) ++n, std::fprintf(stderr, " %zu %d %d %d", q, int(uint8_t(good[q])), int(uint8_t(bad[q])), int(uint8_t(b[q]))); std::fprintf(stderr, "\n"); } }
                get(good);
            }
            std::fprintf(T, "\n");
        }
        if (t && d.one(30)) { const uint64_t back = d.one(3) ? UINT64_MAX : uint64_t(d.in(0, 40)); const size_t most = d.one(3) ? 2 : 1000;
            const bool ok = keep->checkpoint(back, most); while (keep->checkpointPending() && !keep->pollCheckpoint()) if (keep->failed()) break;
            std::fprintf(T, "J c %llu %zu %d\n", (unsigned long long)back, most, int(ok && !keep->failed())); }
        if (t && d.one(40)) {
            keep.reset(); sim = std::make_unique<Simulation>(SimConfig{seed, actor::readConfig(rules).tickRate, 0}, std::make_unique<game::GameCore>()); sim->setup(rules, map); H = &actor::host(*sim);
            keep = std::make_unique<actor::ActorPersistentSession>(*sim, *H, content, size_t(64) << 20);
            bool ok;
            if (d.one(2)) { ok = keep->beginRecovery(dir, uuid, later) == actor::ActorPersistentSession::RecoveryResult::Loading; while (ok && keep->recovering()) { const auto r = keep->pollRecovery(); if (r == actor::ActorPersistentSession::RecoveryResult::Loading) continue; ok = r == actor::ActorPersistentSession::RecoveryResult::Ready; } }
            else ok = keep->start(dir, uuid, true, later);
            std::fprintf(T, "J r %d\n", int(ok)); if (!ok) { std::fprintf(stderr, "no way back\n"); return spent; }
        }
        if (WIDE && std::getenv("HANDS")) { // a car given to another region between two ticks
            World& w = sim->world(); std::vector<std::pair<uint64_t, Entity>> cars;
            static_cast<const World&>(w).eachExistingConst<actor::Vehicle>([&](Entity e, const actor::Vehicle&) { if (!static_cast<const World&>(w).has<world::RegionDormant>(e)) cars.push_back({e.packed(), e}); });
            std::sort(cars.begin(), cars.end(), [](auto& a, auto& b) { return a.first < b.first; });
            if (!cars.empty() && d.one(4)) {
                const Entity e = cars[size_t(d.in(0, int64_t(cars.size()) - 1))].second;
                auto* car = w.tryGet<actor::Vehicle>(e); const Vec3 was = car->pos;
                if (!d.one(4)) car->pos = car->pos + Vec3{Real::fromInt(d.in(-50, 50)), {}, Real::fromInt(d.in(-50, 50))};
                const auto tag = static_cast<const World&>(w).tryGetConst<world::RegionStableIdentity>(e);
                const auto* row = tag ? w.resourceConst<world::RegionEntityLedger>()->find(tag->id) : nullptr;
                world::Cell from = row && !d.one(8) ? row->owner : world::Cell{int(d.in(-2, 2)), 0, int(d.in(-2, 2))}, to = world::SpatialWorld(32).cell(car->pos); if (d.one(8)) to.x += 1;
                std::string why; const bool took = H->transferVehicleRegion(*sim, e, from, to, &why);
                std::string b; { Archive a(&b); io(a, *w.resource<world::RegionEntityLedger>()); } Hasher h; h.str(b);
                std::fprintf(T, "Y %u %u %lld %lld %lld %d %d %d %d %d %d %llu %d %s\n", e.index, e.gen, (long long)q16(car->pos.x), (long long)q16(car->pos.y), (long long)q16(car->pos.z), from.x, from.y, from.z, to.x, to.y, to.z, (unsigned long long)h.value(), int(took), why.c_str());
                ++HANDED[why];
                w.tryGet<actor::Vehicle>(e)->pos = was;
            }
        }
        if (std::getenv("HANDS")) {
            const auto all = H->projectiles(*sim);
            std::fprintf(T, "K %u\n", H->minimumSaveVersion(*sim));
            if (!all.empty() && d.one(3)) {
                auto p = all[size_t(d.in(0, int64_t(all.size()) - 1))]; const bool from = !d.one(4);
                const auto put = [&](actor::Projectile& x, bool& ok) { std::string b; { Archive a(&b); ok = actor::ioDurableProjectile(a, x, from); } return b; };
                const auto sum = [](const std::string& b) { Hasher h; h.str(b); return (unsigned long long)h.value(); };
                bool ok; const auto good = put(p, ok);
                std::fprintf(T, "Z %d %d %d %zu %llu", p.id, int(from), int(ok), good.size(), sum(good)); ++HANDED[ok ? "shot" : "no shot"];
                for (int i = 0; ok && i < 30; ++i) {
                    std::string bad = good; const size_t at = size_t(d.in(0, i % 2 ? 40 : int64_t(good.size()) - 1)) % good.size(), rear = good.size() - 1 - at;
                    const int64_t kinds[] = {0, 1, uint8_t(good[rear]) + 1, uint8_t(good[rear]) - 1, d.in(0, 255)}; bad[rear] = char(uint8_t(kinds[d.in(0, 4)]));
                    actor::Projectile q; bool took; { Archive a(static_cast<const std::string&>(bad)); took = actor::ioDurableProjectile(a, q, from); }
                    bool again = false; const auto c = took ? put(q, again) : std::string();
                    std::fprintf(T, " %zu %d %d %llu", rear, int(uint8_t(bad[rear])), int(took), took ? sum(c) : 0ull);
                }
                std::fprintf(T, "\n");
            }
        }
        const auto from = std::chrono::steady_clock::now();
        if (PIECES) {
            const auto before = sim->tick();
            int waits = -1;
            do { sim->step(); ++waits; } while (sim->tick() == before && waits < 300);
            const auto& s = *H->streamingStatus();
            Digest land;
            for (const auto& [id, c] : H->collision().colliders()) { if (id >= 1610612736u && id < 2147483648u) continue; land.add(int64_t(id)); land.add(c.bounds.min); land.add(c.bounds.max); }
            std::fprintf(T, "A %d %zu %zu %zu %zu %zu %zu %zu %zu %llu;%s;%s;%s\n", waits, s.selection.wanted, s.selection.resident, s.selection.reservedBytes, s.selection.pending, s.selection.budgetBlocked, s.ready, s.stagingBytes, s.discarded,
                         (unsigned long long)land.value, s.error.c_str(), H->collisionAdmissionError().c_str(), H->navigationReadinessError().c_str());
            if (sim->tick() == before) return spent;
        } else {
            using R = world::NativeWorldFinality::Result; R r;
            do r = keep->step(); while (r == R::WaitingForDurability);
            if (r != R::Committed) { std::fprintf(T, "J x %d\n", int(wrongKeys)); ++HANDED[wrongKeys ? "keys" : "driver"]; keep.reset(); sealed(dir); return spent; }
        }
        spent += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count();
        {Hasher h;H->hashState(*sim,h);Digest e;for(const auto& x:sim->events()){e.add(int64_t(x.type)<<32|x.player);e.add(x.value);e.add(x.pos);}
        if (auto* hits = sim->world().resource<GridHits>()) for (const auto& x : hits->queue) e.add(int64_t(x.slot) << 32 | uint32_t(x.amount));
        if (WIDE) {
            World& w = sim->world();
            const auto sum = [](const std::string& b) { Hasher h; h.str(b); return (unsigned long long)h.value(); };
            const auto part = [&](auto* x) {
                if (!x) { std::fprintf(T, " -"); return; }
                std::string b; { Archive a(&b); io(a, *x); }
                std::fprintf(T, " %llu", sum(b));
                if (std::getenv("SHOW")) std::fprintf(stderr, "t%d %zu %llu\n", t, b.size(), sum(b));
                if (t % 23 != 7) return;
                std::fprintf(T, ";%zu", b.size());
                for (int i = 0; i < 12; ++i) {
                    std::string bad = b;
                    const size_t at = size_t(d.in(0, i % 2 ? std::min<int64_t>(int64_t(b.size()) - 1, 60) : int64_t(b.size()) - 1));
                    const int64_t kinds[] = {0, 1, uint8_t(b[at]) + 1, uint8_t(b[at]) - 1, d.in(0, 255)};
                    bad[at] = char(uint8_t(kinds[d.in(0, 4)]));
                    auto y = *x; bool ok; { Archive a(static_cast<const std::string&>(bad)); io(a, y); ok = a.ok() && a.remaining() == 0; }
                    if constexpr (std::is_same_v<std::decay_t<decltype(*x)>, world::RegionColdStore>) ok = ok && knows(bad);
                    std::string c; if (ok) { Archive a(&c); io(a, y); }
                    std::fprintf(T, ";%zu;%d;%d;%llu", at, int(uint8_t(bad[at])), int(ok), ok ? sum(c) : 0ull);
                }
            };
            std::fprintf(T, "G");
            part(w.resource<world::RegionEntityLedger>()); part(w.resource<world::RegionDirtyQueue>()); part(w.resource<world::RegionMoveRequests>());
            part(w.resource<world::RegionActivationQueue>()); part(w.resource<world::RegionColdStore>());
            Hasher ids; std::vector<std::pair<uint64_t, uint64_t>> all; size_t asleep = 0;
            static_cast<const World&>(w).eachExistingConst<world::RegionStableIdentity>([&](Entity e, const world::RegionStableIdentity& x) { all.push_back({e.packed(), x.id}); });
            static_cast<const World&>(w).eachExistingConst<world::RegionDormant>([&](Entity, const world::RegionDormant&) { ++asleep; });
            std::sort(all.begin(), all.end()); { std::string b; Archive a(&b); for (auto [e, id] : all) a(e, id); ids.str(b); }
            std::fprintf(T, " %llu %zu\n", (unsigned long long)ids.value(), asleep);
        }
        std::fprintf(T,"S %llu %llu %lld\n",(unsigned long long)h.value(),(unsigned long long)e.value,(long long)sim->result());
        if (std::getenv("SHOW")) {
          auto hex=[&](const char* n,auto&... v){std::string b;Archive a(&b);a(v...);std::fprintf(T,"# %s ",n);for(unsigned char c:b)std::fprintf(T,"%02x",c);std::fprintf(T,"\n");};
          for(auto a:H->snapshots(*sim)){hex("P",a);std::string b;Archive m(&b);ioMelee(m,a);std::fprintf(T,"# B ");for(unsigned char c:b)std::fprintf(T,"%02x",c);std::fprintf(T,"\n");}
          for(auto a:H->projectiles(*sim)){hex("S",a);if(a.program.enabled)hex("G",a.program,a.programSpeed,a.programTarget);}
          for(auto a:H->loot(*sim))hex("L",a);
          for(auto a:H->vehicles(*sim))hex("V",a);
          {const World& w=sim->world();for(Entity e:vehicles::vehicleEntities(w)){const auto& c=*vehicles::driveOf(w,e);const auto& q=c.controller;std::fprintf(T,"# D %u %u %u %u",e.index,e.gen,c.driver.index,unsigned(c.player));
            for(Real f:{q.position.x,q.position.y,q.position.z,q.velocity.x,q.velocity.y,q.velocity.z,q.yaw,q.yawRate,q.pitch,q.roll,q.steer,q.rpm,q.airspeed,q.sink,q.longAccel,q.trackLeft,q.trackRight})std::fprintf(T," %lld",(long long)q16(f));
            std::fprintf(T," g%d s%u m%u t%u b%d%d%d%d l%d |",q.gear,q.shiftUntil,q.slipMask,q.lastTick,int(q.grounded),int(q.drifting),int(q.stalled),int(q.initialized),int(c.locked));for(auto [i,o]:c.seats.occupants)std::fprintf(T," %d:%d",int(i),int(o));std::fprintf(T," %d %d %u %d %d\n",int(c.seats.team),int(c.seats.lastRequest),c.seats.lastTick,int(c.seats.locked),int(c.seats.initialized));}
          if(const auto* rs=vehicles::VehicleRace::state(w)){std::fprintf(T,"# Q %d %d",int(rs->started),rs->winnerTeam);for(Entity e:rs->racers)std::fprintf(T," %u",e.index);std::fprintf(T,"\n");auto g=rs->grid;hex("QG",g);auto x=rs->session;std::string b;Archive m(&b);lib::mechanics::io(m,x);std::fprintf(T,"# QS ");for(unsigned char c:b)std::fprintf(T,"%02x",c);std::fprintf(T,"\n");}}
          auto& st=const_cast<actor::State&>(H->state(*sim));hex("R",st.round,st.winner,st.nextObject,st.match);
          for(int k=1;k<=people;++k)if(auto* g=H->gear(*sim,uint8_t(k)))std::fprintf(T,"# E %llu\n",(unsigned long long)lib::systems::gearHash(*g));
          for(const auto& x:sim->events())std::fprintf(T,"# X %d %d %lld %lld %lld %lld\n",int(x.type),int(x.player),(long long)x.value,(long long)q16(x.pos.x),(long long)q16(x.pos.y),(long long)q16(x.pos.z));
          if (auto* hits = sim->world().resource<GridHits>()) for (const auto& x : hits->queue)std::fprintf(T,"# H %d %d\n",int(x.slot),int(x.amount));
        }
        std::fprintf(T,"#\n");}
        if (auto* hits = sim->world().resource<GridHits>()) hits->queue.clear();
        if (look) leave(all, *sim, seen);
    }
    keep.reset(); sealed(dir);
    for (const auto& a : H->snapshots(*sim)) seen.shots += a.shots, seen.hits += a.hits;
    seen.rounds += H->state(*sim).round;
    seen.ended += sim->result() != 0;
    return spent;
}
} // namespace

int main(int argc,char** argv){
    T=std::fopen(argv[1],"w");if(std::getenv("FLUSH"))std::setvbuf(T,nullptr,_IOLBF,1<<20);const int n=std::atoi(argv[2]);const int one=std::getenv("SHOW")?std::atoi(std::getenv("SHOW")):-1;NOBOT=!std::getenv("BOTS");LOCO=std::getenv("LOCO")!=nullptr;WIDE=std::getenv("REGIONS")!=nullptr;PIECES=std::getenv("PIECES")!=nullptr;
    for(int a=3;a<argc;++a)for(int x=1;x<=n;++x){if(one>=0&&x-1!=one)continue;Digest all;Seen seen;const int kind=std::atoi(argv[a]);play(all,seen,uint64_t((x+(std::getenv("FROM")?std::atoi(std::getenv("FROM")):0))*77+kind),Kind(kind),3+x%8,std::getenv("TICKS")?std::atoi(std::getenv("TICKS")):300,true);}
    std::fclose(T);for(auto& [k,v]:HANDED)std::fprintf(stderr,"%d x %s; ",v,k.empty()?"went":k.c_str());std::fprintf(stderr,"\n");}
