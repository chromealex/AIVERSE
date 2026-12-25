// The game client on a server (GameClient::remote_), and the seat of a shared match it plays from above:
//   AiverseGame --project DIR --module game --connect udp://host:27100 [--map N] [--session-token-file FILE]
// The server is a character client with --listen or aiverse_actor_server (docs/fps.md, "Commanders").
#include "GameClient.h"
#include "engine/platform/ContentReader.h"
#if defined(AIVERSE_CLIENT_COMMANDER)   // desktop clients with actor systems
#include "engine/actor/Project.h"
#include "engine/net/authority/Commander.h"
#include <aiverselib/net/Admission.h>
#endif
#include <chrono>
#include <stdexcept>
#include <thread>

namespace aiverse::client {
#if defined(AIVERSE_CLIENT_COMMANDER)   // desktop clients with actor systems
namespace {
class CommanderMatch final : public RemoteMatch {
public:
    explicit CommanderMatch(std::unique_ptr<net::authority::Commander> c) : commander_(std::move(c)) {}
    WorldRole role() const override { return WorldRole::LockstepPeer; }
    uint8_t seat() const override { return commander_->header().slot; }
    std::optional<uint64_t> seed() const override { return commander_->header().seed; }
    void attach(Simulation& sim) override {
        std::string error;
        if (!commander_->attach(sim, &error)) throw std::runtime_error("server: the match cannot be loaded: " + error);
    }
    void update(double dt) override { commander_->poll(net::nowMs()); commander_->update(dt); }
    float alpha() const override { return commander_->alpha(); }
    bool connected() const override { return commander_->connected(); }
    const char* lostNotice() const override { return "Connection to the server is lost"; }
private:
    std::unique_ptr<net::authority::Commander> commander_;
};
}

std::shared_ptr<RemoteMatch> GameClient::joinCommander(Json& rules, Json& map, size_t mapIndex) {
    // The content exactly as the server reads it: no seats, deck or variables of a local match.
    actor::Project project = actor::readProject([](const std::string& path, std::string& out) { return platform::readContentFile(path, out); }, mapIndex);
    if (!project.rules["actor"].getBool("commanders") || !GameCore::gridContent(project.rules, project.map))
        throw std::runtime_error("this map has no seats for a view from above on a server (rules actor.commanders)");
    auto connection = net::connectTo(remoteAddress_);
    if (!connection) throw std::runtime_error("invalid server address: " + remoteAddress_);
    if (!remoteToken_.empty()) connection = std::make_unique<lib::session::ClientAdmission>(std::move(connection), remoteToken_);
    auto commander = std::make_unique<net::authority::Commander>(project.rules, project.map, std::move(connection));
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (!commander->ready()) {
        commander->poll(net::nowMs());
        if (!commander->connected()) throw std::runtime_error("the server refused (other content, or no free seat)");
        if (std::chrono::steady_clock::now() > until) throw std::runtime_error("no answer from " + remoteAddress_);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    rules = std::move(project.rules);
    map = std::move(project.map);
    return std::make_shared<CommanderMatch>(std::move(commander));
}
#else
std::shared_ptr<RemoteMatch> GameClient::joinCommander(Json&, Json&, size_t) {
    throw std::runtime_error("--connect needs a desktop build with actor systems (packaging.engineModules: actor-systems)");
}
#endif

// Before the simulation is set up: the connection and the seat the server gave.
void GameClient::remotePrepare(Json& rules, Json& map, size_t mapIndex) {
    remote_.reset();
    auto joined = remoteAddress_.empty() ? joinCity(rules, map) : joinCommander(rules, map, mapIndex);
    if (!joined) return;
    human_ = joined->seat();
    spectator_ = false;
    remote_ = std::move(joined);
}

void GameClient::remoteAttach() {
    if (!remote_ || !sim_) return;
    remote_->attach(*sim_);
    bots_.clear();
}

// One frame instead of Simulation::advance. Returns the interpolation factor for the scene.
float GameClient::remoteFrame(double dt) {
    if (!remote_) return 0;
    remote_->update(dt);
    processEvents();   // drain every event batch, even if the latest batch is empty
    if (!remote_->connected() && !remote_->told) { remote_->told = true; notice(remote_->lostNotice()); }
    return remote_->alpha();
}
}
