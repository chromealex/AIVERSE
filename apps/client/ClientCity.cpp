// The game client in a persistent city (docs/city-server.md): the simulation is not stepped here, the server's
// city is shown in it (net::city::Mirror) and every command goes to the server.
//   AIVERSE_CITY=host:port   connect when a match starts (the same map and seats as the server)
//   AIVERSE_CITY_SEATS=N     the server's --seats (default 1)
//   AIVERSE_CITY_PLAYER=id   who this is; AIVERSE_CITY_TICKET=hex: the ticket of the login service (a server with a key)
//   AIVERSE_CITY_PREDICT=0   draw the own hero where the server says (no prediction)
#include <chrono>
#include <cstdlib>
#include <thread>
#include "GameClient.h"
#include "engine/net/city/CityMirror.h"

namespace aiverse::client {

namespace {
class CityMatch final : public RemoteMatch {
public:
    std::unique_ptr<net::city::Client> client;
    std::unique_ptr<net::city::Mirror> mirror;   // after the client: it goes first
    WorldRole role() const override { return WorldRole::Mirror; }
    uint8_t seat() const override { return client->slot(); }
    void attach(Simulation& sim) override {   // from now on it shows the server's city
        mirror = std::make_unique<net::city::Mirror>(sim, *client);
        if (const char* p = std::getenv("AIVERSE_CITY_PREDICT"); p && *p == '0') mirror->setPrediction(false);
    }
    void update(double dt) override {
        client->poll(net::nowMs());
        mirror->update(dt);
    }
    float alpha() const override { return mirror->alpha(); }
    bool connected() const override { return client->connected(); }
    const char* lostNotice() const override { return "Connection to the city is lost"; }
};
}

// Before the simulation is set up: the city's seats in the map, the connection, the seat the server gave.
std::shared_ptr<RemoteMatch> GameClient::joinCity(Json& rules, Json& map) {
    const char* address = std::getenv("AIVERSE_CITY");
    if (!address || !*address) return {};
    const std::string target = address;
    const char* seats = std::getenv("AIVERSE_CITY_SEATS");
    net::city::prepare(rules, map, seats ? std::max(1, std::atoi(seats)) : 1);
    auto conn = net::connectTo(target);
    if (!conn) throw std::runtime_error("AIVERSE_CITY: host:port");
    auto link = std::make_shared<CityMatch>();
    const char* player = std::getenv("AIVERSE_CITY_PLAYER");
    const char* ticket = std::getenv("AIVERSE_CITY_TICKET");
    link->client = std::make_unique<net::city::Client>(std::move(conn), net::city::contentId(rules, map), player ? player : "", ticket ? net::city::fromHex(ticket) : std::vector<uint8_t>{});
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(8);
    while (!link->client->ready()) {   // a few round trips: the handshake, hello, welcome
        link->client->poll(net::nowMs());
        if (!link->client->connected()) throw std::runtime_error("city: the server refused (another map, other seats, or no free seat)");
        if (std::chrono::steady_clock::now() > until) throw std::runtime_error("city: no answer from " + target);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    return link;
}
}
