// The server of matches: groups from a queue, seats, ratings and the clock for random players, as the C++ code gave them.
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstdio>
#include <random>

using namespace nemi::fledge::detail;

namespace {
uint64_t sum = 1469598103934665603ull;
void add(int64_t x) { for (int i = 0; i < 8; ++i) sum = (sum ^ (uint64_t(x) >> (i * 8) & 255)) * 1099511628211ull; }
int wrong = 0;
void check(const char* what, uint64_t want) {
    std::printf("%s 0x%016llx\n", what, static_cast<unsigned long long>(sum));
    if (want && sum != want) { std::printf("  differs from the C++ code: 0x%016llx\n", static_cast<unsigned long long>(want)); ++wrong; }
    sum = 1469598103934665603ull;
}
}
int main() {
    std::mt19937 g(9);
    auto R = [&](uint32_t n) { return int32_t(g() % n); };
    for (int k = 0; k < 4000; ++k) {
        std::vector<QueueGuest> guests(size_t(R(k % 50 ? 12 : 120)));
        std::vector<int32_t> maps;
        int64_t since = 1000;
        for (auto& x : guests) {
            x.since = since += R(9000); x.rating = 800 + R(500); x.game = R(6) == 0; x.first = int32_t(maps.size()); x.maps = 1 + R(5);
            for (int i = 0; i < x.maps; ++i) maps.push_back(R(7));
        }
        QueueRules rules{};
        rules.need = 1 + R(8); rules.range = R(300); rules.widen = R(20); rules.bots_after = R(3) ? 0 : R(100);
        std::vector<int32_t> picked(std::max(size_t(rules.need), guests.size())), shared(maps.size() + 1);
        int32_t counts[2]{};
        for (int32_t at = 0;; ++at) {
            at = nemi_fdg_match_next(items(std::span(guests)), items(std::span(maps)), rules, since + 5000, at, items(std::span(picked)), items(std::span(shared)), {counts, 2});
            if (size_t(at) >= guests.size()) break;
            add(at); add(counts[0]); add(counts[1]);
            for (int i = 0; i < counts[0]; ++i) add(picked[size_t(i)]);
            for (int i = 0; i < counts[1]; ++i) add(shared[size_t(i)]);
        }
    }
    check("groups", 0x01eeee44b8066e96ull);
    for (int k = 0; k < 20000; ++k) {
        const int teams = 1 + R(4), size = 1 + R(4), ids = 1 + R(9);
        std::vector<uint8_t> seats;
        for (int t = 0; t < teams; ++t) for (int i = 0; i < size; ++i) seats.push_back(uint8_t(t * ids + 1));
        std::shuffle(seats.begin(), seats.end(), g);
        if (R(4) == 0) seats[size_t(R(uint32_t(seats.size())))] = uint8_t(R(256));
        const bool fits = nemi_fdg_match_fits({seats.data(), int64_t(seats.size())}, teams, size);
        add(fits);
        if (!fits) continue;
        std::vector<int32_t> ratings(size_t(1 + R(uint32_t(seats.size())))), order(ratings.size()), out(ratings.size());
        for (auto& r : ratings) r = 900 + R(20) * 10;
        nemi_fdg_match_seats(items(std::span(ratings)), {seats.data(), int64_t(seats.size())}, teams, items(std::span(order)), items(std::span(out)));
        for (size_t i = 0; i < out.size(); ++i) { add(order[i]); add(out[i]); }
        nemi_fdg_thread_end();
    }
    check("seats", 0x8324a789ba7b0fe3ull);
    for (int k = 0; k < 20000; ++k) {
        std::vector<EloRow> rows(size_t(1 + R(8)));
        for (auto& r : rows) { r.value = 600 + R(1200); r.games = R(40); }
        std::vector<EloSeat> seats(size_t(1 + R(8)));
        for (auto& s : seats) { s.who = R(int32_t(rows.size()) + 1) - 1; s.team = 1 + R(3); s.change = 0; }
        nemi_fdg_match_rate(items(std::span(rows)), items(std::span(seats)), 1 + R(3));
        for (const auto& r : rows) { add(r.value); add(r.games); }
        for (const auto& s : seats) add(s.change);
        nemi_fdg_thread_end();
    }
    check("ratings", 0x388f435ac5af7337ull);
    for (int k = 0; k < 200000; ++k) {
        HostClock c{};
        c.ms = R(1000000); c.tick = R(100000); c.rate = R(3) ? 65536 : 16384 + R(200000); c.ticks = 1 + R(60); c.frozen = R(5) == 0;
        const int64_t now = c.ms + R(4000) - 100, tick = nemi_fdg_match_tick(c, now), next = std::max<int64_t>(0, tick + R(20) - 15), ready = next + R(12) - 4, last = next + R(12);
        add(tick); add(nemi_fdg_match_done(c, now, R(500), next, ready, last));
    }
    check("clock", 0xb8f7e580b70a4c2aull);
    return wrong != 0;
}
