#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: the driver's controls -> pedals, one mapping for every host and client (docs/races.md § Hosts,
// AGENTS.md "no game-specific split"). A host never invents its own mapping: it reads the player's input in one of these
// shapes and hands the VehicleInput to stepVehicle.
//
//  * Axes (keyboard / gamepad sticks, first or third person): forward / back = throttle / brake (the automatic
//    gearbox reverses from a standstill), right steers, the handbrake button, pitch for flight.
//  * Screen stick (top-down camera: +x right, +z down the screen; touch joystick or WASD as a direction), two modes:
//    Tank - stick up = throttle, down = brake / reverse, sideways = steering (diagonals count in full);
//    Steer - the car turns toward the stick direction and accelerates; let go and it rolls to a stop.
// The rules are in Fledge (engine/fledge/vehicle.fdg); the results feed authoritative simulation.
#include "engine/mechanics/VehicleControllers.h"
namespace nemi::lib::mechanics {
struct DriveAxes{Real forward{},right{},pitch{};bool handbrake=false;};   // forward / right in -1..1, pitch in turns
// A turn to the driver's right is a negative yaw, so a negative steer.
inline VehicleInput vehicleInputFromAxes(const DriveAxes& a){
    const auto p=fledge::pedalsFromAxes(a.forward,a.right,a.pitch);
    VehicleInput in;
    in.throttle=p[0];in.brake=p[1];in.steer=p[2];in.pitch=p[3];in.yaw=p[4];in.handbrake=a.handbrake;
    return in;
}
enum class DriveStick:uint8_t{Tank,Steer};
// angle: stick direction in turns (0 = +z, a quarter = +x); magnitude 0..1.
struct DriveScreenStick{Real angle{},magnitude{};bool handbrake=false;};
inline VehicleInput vehicleInputFromStick(DriveStick mode,const DriveScreenStick& s,const VehicleState& car){
    const auto p=fledge::pedalsFromStick(mode==DriveStick::Tank,s.angle,s.magnitude,car.yaw,car.velocity.x,car.velocity.z);
    VehicleInput in;
    in.throttle=p[0];in.brake=p[1];in.steer=p[2];in.handbrake=s.handbrake;
    return in;
}
}
