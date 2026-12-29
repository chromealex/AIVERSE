// The C++ side of engine/fledge/lift_frames.fdg.
#include "engine/buildings/BuildingLiftCommandWire.h"
#include "engine/buildings/BuildingLiftReplication.h"
#include "engine/fledge/Call.h"

namespace nemi::building {
using namespace fledge::detail;
static_assert(sizeof(BuildingLiftSnapshot) == sizeof(LiftNow) && offsetof(BuildingLiftSnapshot, targetFloor) == offsetof(LiftNow, wanted) &&
              offsetof(BuildingLiftSnapshot, platformYmm) == offsetof(LiftNow, height) && offsetof(BuildingLiftSnapshot, phaseElapsedMs) == offsetof(LiftNow, elapsed) &&
              offsetof(BuildingLiftSnapshot, revision) == offsetof(LiftNow, revision) && offsetof(BuildingLiftSnapshot, passengerCount) == offsetof(LiftNow, riders));
static_assert(sizeof(BuildingLiftPassengerWire) == sizeof(LiftRider) && offsetof(BuildingLiftPassengerWire, liftFeature) == offsetof(LiftRider, lift));

namespace {
bool told(std::string* error, std::string why) {
    const bool good = why.empty();
    if (error) *error = std::move(why);
    return good;
}
}

bool validateBuildingLiftStateFrame(const BuildingLiftStateFrame& frame, std::string* error) {
    const ThreadMemory memory;
    return told(error, text(nemi_fdg_lift_fault(frame.sceneId, items(std::span(frame.lifts)), items(std::span(frame.passengers)))));
}

bool encodeBuildingLiftStateFrame(const BuildingLiftStateFrame& frame, std::vector<uint8_t>& data, std::string* error) {
    if (!validateBuildingLiftStateFrame(frame, error)) return false;
    const ThreadMemory memory;
    data = copiedAs<uint8_t>(nemi_fdg_lift_packed(frame.sceneId, frame.serverTick, items(std::span(frame.lifts)), items(std::span(frame.passengers))));
    return true;
}

bool decodeBuildingLiftStateFrame(std::span<const uint8_t> data, BuildingLiftStateFrame& frame, std::string* error) {
    const ThreadMemory memory;
    LiftFrame head{};
    if (nemi_fdg_lift_head(items(data), &head)) return told(error, nemi_fdg_error());
    BuildingLiftStateFrame next;
    next.sceneId = head.scene;
    next.serverTick = head.tick;
    next.lifts.resize(size_t(head.lifts));
    next.passengers.resize(size_t(head.riders));
    bool good = false;
    if (nemi_fdg_lift_read(items(data), items(std::span(next.lifts)), items(std::span(next.passengers)), &good)) return told(error, nemi_fdg_error());
    frame = std::move(next);
    return told(error, "");
}

namespace {
LiftAsk asked(const BuildingLiftCommand& c) {
    LiftAsk a{};
    a.scene = c.sceneId, a.actor = c.actorId, a.turn = c.sequence, a.lift = c.liftFeature, a.floor = c.floor, a.what = uint8_t(c.kind);
    return a;
}
}

bool validBuildingLiftCommand(const BuildingLiftCommand& command) {
    const SmallMemory memory;
    return nemi_fdg_lift_ask_good(asked(command));
}

bool encodeBuildingLiftCommand(const BuildingLiftCommand& command, std::vector<uint8_t>& out, std::string* error) {
    if (!validBuildingLiftCommand(command)) return told(error, "Invalid building lift client command");
    const ThreadMemory memory;
    out = copiedAs<uint8_t>(nemi_fdg_lift_ask_packed(asked(command)));
    return told(error, "");
}

bool decodeBuildingLiftCommand(std::span<const uint8_t> data, BuildingLiftCommand& out, std::string* error) {
    const ThreadMemory memory;
    LiftAsk a{};
    if (nemi_fdg_lift_ask_read(items(data), &a)) return told(error, nemi_fdg_error());
    out = {a.scene, a.actor, a.turn, a.lift, a.floor, BuildingLiftCommandKind(a.what)};
    return told(error, "");
}

} // namespace nemi::building
