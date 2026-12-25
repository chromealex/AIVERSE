// A match that runs on a server and is shown in the game client's own Simulation (GameClient::remote_).
#pragma once
#include "engine/sim/Execution.h"
#include <cstdint>
#include <optional>

namespace aiverse { class Simulation; }
namespace aiverse::client {
class RemoteMatch {
public:
    virtual ~RemoteMatch() = default;
    virtual WorldRole role() const = 0;                          // of the local simulation
    virtual uint8_t seat() const = 0;
    virtual std::optional<uint64_t> seed() const { return {}; }  // the simulation is set up with it
    virtual void attach(Simulation&) = 0;                        // after its setup
    virtual void update(double seconds) = 0;                     // once per frame instead of Simulation::advance
    virtual float alpha() const = 0;                             // interpolation of the scene
    virtual bool connected() const = 0;
    virtual const char* lostNotice() const = 0;
    bool told = false;                                           // the player knows that the connection is lost
};
}
