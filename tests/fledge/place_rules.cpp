// The door of a place server, a player's link to it and players without a person (PlaceRules.h).
#include "engine/spatial/fledge/PlaceRules.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>

using namespace nemi;
namespace place = fledge::place;

namespace {
void door() {
    const std::vector<uint8_t> ticket(300, 7);
    const auto hello = place::hello("Zoe <script>", ticket);
    const auto read = place::readHello(hello);
    NEMI_TEST_CHECK(read.good && read.name == 9 && read.ticket == 16 && read.ticketSize == 300 && hello.size() == 316);
    for (size_t n = 0; n < hello.size(); ++n) NEMI_TEST_CHECK(!place::readHello(std::span(hello).first(n)).good);
    auto longer = hello;
    longer.push_back(0);
    NEMI_TEST_CHECK(!place::readHello(longer).good && !place::readHello({}).good);
    NEMI_TEST_CHECK(place::hello(std::string(99, 'a'), std::vector<uint8_t>(600)).size() == 7 + 24 + 512);
    NEMI_TEST_CHECK(place::guestName("Zoe <script>") == "Zoescript" && place::guestName("").empty());

    const std::vector<uint8_t> number(32, 1), name{3, 'A', 'n', 'n'}, reason{4};
    const auto challenge = place::message(place::kChallenge, number);
    NEMI_TEST_CHECK(place::reply(challenge, true).kind == place::kChallenge);
    NEMI_TEST_CHECK(place::reply(challenge, false).kind == place::kReject && place::reply(challenge, false).reason == 5);
    NEMI_TEST_CHECK(place::reply(place::message(place::kAdmit, name), true).kind == place::kAdmit);
    NEMI_TEST_CHECK(place::reply(place::message(place::kAdmit, std::span(name).first(3)), true).reason == 5);
    NEMI_TEST_CHECK(place::reply(place::message(place::kReject, reason), true).reason == 4 && place::reply({}, true).reason == 5);
    NEMI_TEST_CHECK(place::isProof(place::message(place::kProof, number), 32) && !place::isProof(challenge, 32));

    NEMI_TEST_CHECK(place::source("udp 1.2.3.4:5 (x)") == "1.2.3.4" && place::source("ws [::1]:5") == "[::1]");
    NEMI_TEST_CHECK(place::source("ws ::1") == "::1" && place::source("") == "" && place::source("ws [::1") == "");

    place::Bucket bucket{2, 1000};
    NEMI_TEST_CHECK(place::may(bucket, 1, 2, 1000) && place::may(bucket, 1, 2, 1000) && !place::may(bucket, 1, 2, 1500));
    NEMI_TEST_CHECK(place::may(bucket, 1, 2, 2000) && !place::full(bucket, 1, 2, 3999) && place::full(bucket, 1, 2, 4000));
    NEMI_TEST_CHECK(!place::may(bucket, 1, 2, 0)); // a clock that went back
}

void link() {
    const place::Patience patience{1000, 4000, 12000, 500, 8000, 3000};
    auto trip = place::tripStart(5);
    place::tripDial(trip, 100);
    NEMI_TEST_CHECK(trip.status == 0 && trip.attempts == 1);
    place::Sight sight{0, 0, false, true, false};
    NEMI_TEST_CHECK(place::tripLook(trip, patience, sight, 200) == place::Look::GoOn && trip.status == 0);
    sight = {1, 40, true, true, true};
    NEMI_TEST_CHECK(place::tripLook(trip, patience, sight, 300) == place::Look::Began && trip.status == 1 && trip.reconnects == 0);
    sight.ping = 30;
    NEMI_TEST_CHECK(place::tripLook(trip, patience, sight, 1400) == place::Look::GoOn && trip.status == 2);
    NEMI_TEST_CHECK(place::tripLook(trip, patience, sight, 4301) == place::Look::Lost);
    uint64_t wait = 500;
    for (int i = 0; i < 8; ++i) { // each wait is twice the last one, up to 8 s, a quarter more or less
        place::tripLost(trip, patience, 5000, 3);
        NEMI_TEST_CHECK(trip.backoff == wait && trip.retryAt - 5000 >= wait * 3 / 4 && trip.retryAt - 5000 <= wait * 5 / 4);
        wait = std::min<uint64_t>(wait * 2, 8000);
    }
    place::tripDial(trip, 9000);
    NEMI_TEST_CHECK(place::tripLook(trip, patience, sight, 9100) == place::Look::Began && trip.reconnects == 1 && trip.backoff == 0);
    place::tripSuspend(trip, 9200);
    NEMI_TEST_CHECK(trip.status == 4 && !place::tripResume(trip, patience, 12200) && trip.status == 3 && trip.snapshotAt == 12200);
    place::tripSuspend(trip, 13000);
    NEMI_TEST_CHECK(place::tripResume(trip, patience, 16001) && !place::tripResume(trip, patience, 16002) && place::tripPing(trip) == 30);
    place::tripLost(trip, patience, 17000, 6);
    place::tripSuspend(trip, 18000);
    NEMI_TEST_CHECK(trip.status == 6 && trip.suspendedAt == 0);
}

void bots() {
    auto bot = place::botStart(3), twin = place::botStart(3), other = place::botStart(4);
    NEMI_TEST_CHECK(bot.yaw == twin.yaw && bot.yaw != other.yaw && std::abs(bot.yaw) <= 3.14f && bot.spawnAt >= 300 && bot.spawnAt < 900);
    float x = 0, z = 0;
    int reached = 0, spawns = 0, jumps = 0;
    const render::float3 way[] = {{6, 0, 0}, {6, 0, 6}, {0, 0, 6}, {0, 0, 0}};
    for (int i = 0; i < 1200; ++i) { // from corner to corner
        place::botTick(bot, 0, true);
        const auto move = place::botThink(bot, {{x, 0, z}, way[reached % 4], true, true, true, true, true});
        NEMI_TEST_CHECK(!move.run && !move.push && !move.jump && !move.spawn && std::abs(move.yaw) <= 3.1416f);
        x -= std::sin(move.yaw) * .075f;
        z -= std::cos(move.yaw) * .075f;
        reached += move.reached;
    }
    NEMI_TEST_CHECK(reached >= 8);
    NEMI_TEST_CHECK(place::botTick(twin, 0, true) && place::botChoose(twin, 0) == -1);
    for (int i = 0; i < 2000; ++i) {
        if (place::botTick(twin, .01f, i % 700 != 0)) { const int one = place::botChoose(twin, 5); NEMI_TEST_CHECK(one >= 0 && one < 5); }
        const float before = twin.yaw;
        const auto move = place::botThink(twin, {{0, 0, 0}, {1, 0, 1}, true, false, true, true, true});
        const float turned = std::remainder(move.yaw - before, 6.2831853f);
        NEMI_TEST_CHECK(std::abs(turned) <= .0801f && move.push == (twin.ticks % 20 == 0));
        spawns += move.spawn;
        jumps += move.jump;
    }
    NEMI_TEST_CHECK(spawns >= 1 && spawns <= 4 && jumps > 13);
}
} // namespace

int main() {
    door();
    link();
    bots();
    std::puts("place rules: ok");
}
