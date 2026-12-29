// The lobby, the order in which a map loads and the page of the evolve-forest example are the ones that C++ made.
#include "engine/fledge/EcologyPage.h"
#include "engine/fledge/LoadPlan.h"
#include "engine/fledge/Lobby.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>
#include <sstream>

using namespace nemi::fledge;

namespace {
std::mt19937 dice(31);
int whole(int most) { return int(dice() % unsigned(most)); }
float some(float most) { return float(dice()) / 4294967296.0f * most; }

void files() {
    const std::string names[] = {"", "Ann", "\xd0\x90\xd0\xbd\xd1\x8f", "a b"};
    for (int round = 0; round < 3000; ++round) {
        lobby::Install a{whole(5) ? uint64_t(dice()) << whole(33) : 0, names[whole(4)], names[whole(4)]};
        char key[32];
        std::snprintf(key, sizeof key, "%llx", (unsigned long long)a.key);
        const std::string file = lobby::installed(a);
        NEMI_TEST_CHECK(file == std::string(key) + "\n" + a.name + "\n" + a.address + "\n");
        const std::string cut = file.substr(0, size_t(whole(int(file.size()) + 1)));
        std::istringstream in(cut);
        std::string first, name, address;
        lobby::Install want;
        if (std::getline(in, first) && std::getline(in, name) && std::getline(in, address)) want = {std::strtoull(first.c_str(), nullptr, 16), name, address};
        const auto got = lobby::install(cut);
        NEMI_TEST_CHECK(got.key == want.key && got.name == want.name && got.address == want.address);
        const int64_t seconds = whole(100000);
        char time[32];
        std::snprintf(time, sizeof time, "%lld:%02lld", (long long)(seconds / 60), (long long)(seconds % 60));
        NEMI_TEST_CHECK(lobby::clock(seconds) == time);
    }
}

enum Kind { Open, Human, Bot, Closed };

void rooms() {
    for (int round = 0; round < 20000; ++round) {
        const uint32_t me = uint32_t(whole(5)), host = uint32_t(whole(5));
        const bool iHost = whole(2);
        std::vector<lobby::Seat> seats;
        for (int i = whole(6); i > 0; --i) seats.push_back({uint32_t(whole(5)), whole(4), whole(2) != 0, whole(2) != 0});
        const auto got = lobby::room(me, host, iHost, seats);
        NEMI_TEST_CHECK(got.rows.size() == seats.size());
        bool allReady = true, anyHuman = false, myReady = false;
        for (size_t i = 0; i < seats.size(); ++i) {
            const auto& s = seats[i];
            const auto& r = got.rows[i];
            const bool mine = s.client != 0 && s.client == me;
            NEMI_TEST_CHECK(r.mine == mine && r.free == (s.kind == Open));
            NEMI_TEST_CHECK(r.title == (s.kind == Human ? "" : s.kind == Bot ? (s.named ? "" : "lobby.slot_bot") : s.kind == Closed ? "lobby.slot_closed" : "lobby.slot_open"));
            NEMI_TEST_CHECK(r.host == (s.kind == Human && s.client == host) && r.ready == (s.kind == Human && s.ready));
            if (s.kind == Human) {
                anyHuman = true;
                if (!s.ready && s.client != host) allReady = false;
            }
            if (iHost && s.kind != Human) {
                const int next = s.kind == Open ? Bot : s.kind == Bot ? Closed : Open;
                NEMI_TEST_CHECK(r.next == next && r.button == (next == Bot ? "lobby.make_bot" : next == Closed ? "lobby.make_closed" : "lobby.make_open"));
            } else NEMI_TEST_CHECK(r.next == -1 && r.button.empty());
            if (mine) myReady = s.ready;
        }
        NEMI_TEST_CHECK(got.ready == myReady && got.canStart == (iHost && anyHuman && allReady));

        const int phase = whole(3), taken = whole(4), places = whole(4), told = whole(3);
        const bool same = whole(2), inMatch = whole(2), own = whole(2);
        const auto doors = lobby::doors(phase, taken, places, same);
        NEMI_TEST_CHECK(doors.enter == (same && phase == 0 && taken < places) && doors.watch == same);
        const int state = told == 2 && !inMatch ? 0 : told;
        NEMI_TEST_CHECK(lobby::queueState(told, inMatch) == state);
        NEMI_TEST_CHECK(lobby::queueNote(state, own) == (!own || state == 0 ? "" : state == 2 ? "lobby.found" : "lobby.searching"));
    }
}

void maps() {
    for (int round = 0; round < 4000; ++round) {
        std::vector<loading::Kind> kinds(size_t(1 + whole(12)));
        for (auto& k : kinds) {
            const float s = some(30), w = float(whole(40)), h = float(whole(40));
            k = {loading::reach(s, w, h), whole(3) == 0};
            NEMI_TEST_CHECK(k.reach == std::max({8.0f, s, .5f * std::hypot(w, h)}));
        }
        const loading::Look look{some(100), some(100), whole(3) ? some(60) : 0, 8 + some(50), whole(5) == 0};
        std::vector<loading::Thing> things;
        for (int i = whole(40); i > 0; --i) things.push_back({some(200), some(200), whole(9) ? whole(int(kinds.size())) : 65535});
        const auto away = [&](const loading::Thing& t) { return std::max(0.0f, std::hypot(t.x - look.x, t.z - look.z) - kinds[size_t(t.kind)].reach); };

        std::vector<int> marks(kinds.size());
        loading::marks(things, kinds, look, marks);
        std::vector<bool> near(kinds.size()), present(kinds.size()), first(kinds.size());
        std::vector<float> least(kinds.size(), std::numeric_limits<float>::max());
        for (const auto& t : things) {
            const size_t k = size_t(t.kind);
            if (k >= kinds.size()) continue;
            present[k] = true;
            if (look.planet || look.ring <= 0) near[k] = true;
            if (look.planet) first[k] = true;
            const float d = away(t);
            least[k] = std::min(least[k], d);
            if (d <= std::max(look.ring, look.seen + 12.0f)) near[k] = true;
            if (d <= look.seen) first[k] = true;
        }
        const bool warm = whole(2);
        const auto tasks = loading::tasks(marks, kinds, look, warm);
        std::vector<int> waiting;
        for (size_t k = 0; k < kinds.size(); ++k) {
            NEMI_TEST_CHECK(marks[k] == (near[k] ? loading::kNear : 0) + (present[k] ? loading::kPresent : 0) + (first[k] ? loading::kFirst : 0));
            const bool needed = look.ring <= 0 || look.planet || near[k];
            using Task = loading::Task;
            const auto want = !present[k] ? Task::None : !kinds[k].loaded ? (needed ? Task::Load : Task::Later) : needed && warm ? Task::Warm : Task::None;
            NEMI_TEST_CHECK(tasks[k] == want);
            if (whole(2)) waiting.push_back(int(k));
        }
        std::shuffle(waiting.begin(), waiting.end(), dice);
        const auto best = std::min_element(waiting.begin(), waiting.end(), [&](int a, int b) { return least[size_t(a)] < least[size_t(b)]; });
        NEMI_TEST_CHECK(loading::nearest(things, kinds, look, waiting) == (waiting.empty() ? -1 : int(best - waiting.begin())));

        const size_t all = size_t(whole(5)), done = size_t(whole(int(all) + 1));
        const float part = some(1);
        const bool ready = whole(2);
        const float models = all == 0 ? 1.0f : (float(done) + part) / float(all);
        NEMI_TEST_CHECK(loading::progress(done, part, all, ready) == .9f * std::min(1.0f, models) + (ready ? .1f : 0.0f));
    }
    NEMI_TEST_CHECK(loading::warmup("all", 1) == 0 && loading::warmup("visible", 0) == 1 && loading::warmup("after-first-frame", 0) == 2);
    NEMI_TEST_CHECK(loading::warmup("", 2) == 2 && loading::warmup("other", 1) == 1 && loading::warmup("", 7) == 0);
}

void page() {
    for (int round = 0; round < 500; ++round) {
        std::vector<GroundPatch> grounds;
        std::vector<TreeSpot> trees;
        std::ostringstream out;
        out << "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 960 520'><rect width='960' height='520' fill='#101820'/>"
               "<text x='30' y='32' fill='white' font-size='20'>EVOLVE forest ecology</text>";
        const auto x = [](int64_t cm) { return 480. + double(cm) * .09; };
        const auto z = [](int64_t cm) { return 230. + double(cm) * .09; };
        for (int i = whole(4); i > 0; --i) {
            const GroundPatch g{whole(12000) - 6000, whole(6000) - 3000, 6000 + whole(9000), 3000 + whole(9000), whole(1001), whole(1001)};
            grounds.push_back(g);
            const double left = x(g.left), top = z(g.top);
            out << "<rect x='" << left << "' y='" << top << "' width='" << x(g.right) - left << "' height='" << z(g.bottom) - top << "' fill='rgb(" << g.dirty * 220 / 1000 << ","
                << g.fertile * 200 / 1000 << ",55)' stroke='#b0c0c0'/><text x='" << left + 8 << "' y='" << top + 18 << "' fill='white' font-size='12'>F " << g.fertile / 10
                << "% / P " << g.dirty / 10 << "%</text>";
        }
        for (int i = whole(30); i > 0; --i) {
            const TreeSpot t{whole(20000) - 10000, whole(9000) - 4500, whole(2) != 0};
            trees.push_back(t);
            out << "<circle cx='" << x(t.x) << "' cy='" << z(t.z) << "' r='5' fill='" << (t.dead ? "#e0a060" : "#a4e8a0") << "' stroke='#101820'/>";
        }
        out << "<text x='30' y='480' fill='white' font-size='14'>Green: fertility / live tree; red: pollution; amber: dead or fallen</text></svg>";
        NEMI_TEST_CHECK(ecologyPage(grounds, trees) == out.str());
    }
}
} // namespace

int main() {
    files();
    rooms();
    maps();
    page();
    std::puts("ok");
}
