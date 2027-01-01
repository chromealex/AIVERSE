// Automatic matchmaking. Queues come from the server config (team count, team size, bot fill,
// rating window). Players queue with the maps their copy of the game has; a match needs a map
// every chosen player has with the same data hash and the right team layout.
// engine/fledge/match_queue.fdg chooses who plays together, and the seats.
#include "ServerInternal.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <fstream>
#include <sstream>

namespace nemi::net {
using namespace nemi::fledge::detail;

const QueueConfig* Server::Impl::queue(const std::string& id) const {
    for (auto& q : cfg.queues) if (q.id == id) return &q;
    return nullptr;
}

static bool mapFits(const MapInfo& m, const QueueConfig& q) {
    const ThreadMemory memory;
    return nemi_fdg_match_fits({const_cast<uint8_t*>(m.slotTeams.data()), int64_t(m.slotTeams.size())}, int32_t(q.teams), int32_t(q.teamSize));
}

void Server::Impl::onQueueJoin(Client& c, ByteReader& rd) {
    const std::string id = rd.str();
    std::vector<MapInfo> maps;
    uint32_t n = rd.u32();
    for (uint32_t i = 0; i < n && i < 256 && rd.ok(); ++i) { MapInfo m; if (!read(rd, m)) break; maps.push_back(m); }
    if (rd.ok() && id.rfind("ticket:", 0) == 0) { onTicketJoin(c, id.substr(7), maps); return; }
    const QueueConfig* q = queue(id);
    if (!rd.ok() || !q) { sendError(c, ErrorCode::NoSuchQueue, NetText("net.error.no_such_queue")); return; }
    std::vector<MapInfo> usable;
    for (auto& m : maps) if (mapFits(m, *q)) usable.push_back(m);
    if (usable.empty()) { sendError(c, ErrorCode::BadRequest, NetText("net.error.no_maps_for_queue").str("queue", q->title)); return; }
    if (c.roomId) leaveRoom(c);
    c.queueId = id;
    c.queuedAt = now;
    c.queueMaps = std::move(usable);
    log("client #%u '%s' queued for %s (rating %d)", c.id, c.name.c_str(), id.c_str(), rating(id, c.key).value);
    sendQueueStatus(c, 1);
}

void Server::Impl::leaveQueue(Client& c) {
    c.queueId.clear();
    c.queueMaps.clear();
}

void Server::Impl::sendQueueStatus(Client& c, uint8_t state) {
    QueueStatusMsg s;
    s.state = state;
    s.queueId = c.queueId;
    s.waitedSec = c.queueId.empty() ? 0 : uint32_t((now - c.queuedAt) / 1000);
    for (auto& [id, o] : clients) if (!o->queueId.empty() && o->queueId == c.queueId && o->gameId == c.gameId) ++s.inQueue;
    send(c, encode(s));
}

void Server::Impl::matchmake() {
    const bool status = now - lastQueueStatus >= 2000;
    if (status) lastQueueStatus = now;
    for (auto& q : cfg.queues) {
        std::vector<Client*> waiting;
        for (auto& [id, c] : clients) if (c->queueId == q.id && c->conn) waiting.push_back(c.get());
        std::stable_sort(waiting.begin(), waiting.end(), [](Client* a, Client* b) { return a->queuedAt < b->queuedAt; });
        const size_t need = size_t(q.teams) * q.teamSize;
        std::vector<QueueGuest> guests;
        std::vector<int32_t> maps;
        std::map<std::pair<std::string, uint64_t>, int32_t> numbers;   // file and data of a map -> its number
        std::map<std::string, int32_t> games;
        guests.reserve(waiting.size());
        for (const Client* c : waiting) {
            QueueGuest g{};
            g.since = int64_t(c->queuedAt); g.rating = rating(q.id, c->key).value;
            g.game = games.try_emplace(c->gameId, int32_t(games.size())).first->second;
            g.first = int32_t(maps.size()); g.maps = int32_t(c->queueMaps.size());
            for (auto& m : c->queueMaps) maps.push_back(numbers.try_emplace({m.file, m.dataHash}, int32_t(numbers.size())).first->second);
            guests.push_back(g);
        }
        const QueueRules rules{int32_t(need), int32_t(q.ratingRange), int32_t(q.ratingWidenPerSec), int32_t(q.botFillSec)};
        std::vector<int32_t> picked(std::max(need, guests.size())), shared(maps.size()), ranks(need), places(need);
        int32_t counts[2]{};
        for (int32_t at = 0;; ++at) {
            at = nemi_fdg_match_next(items(std::span(guests)), items(std::span(maps)), rules, int64_t(now), at, items(std::span(picked)), items(std::span(shared)), {counts, 2});
            if (size_t(at) >= guests.size()) break;
            Client* anchor = waiting[size_t(at)];
            const auto players = size_t(counts[0]);

            const MapInfo map = anchor->queueMaps[size_t(shared[size_t(rng() % uint64_t(counts[1]))])];
            Room& r = createRoom(q.title, anchor->gameId, map, q.settings);
            r.matchmade = true;
            r.queueId = q.id;
            r.hostId = anchor->id;
            // Balance: strongest first, snake order over teams (1,2,2,1,1,2...).
            std::vector<int32_t> ratingsOf;
            for (size_t i = 0; i < players; ++i) ratingsOf.push_back(guests[size_t(picked[i])].rating);
            {
                const ThreadMemory memory;
                nemi_fdg_match_seats(items(std::span(ratingsOf)), {const_cast<uint8_t*>(map.slotTeams.data()), int64_t(map.slotTeams.size())}, int32_t(q.teams), items(std::span(ranks)), items(std::span(places)));
            }
            std::vector<Client*> group;
            for (size_t i = 0; i < players; ++i) {
                Client* c = waiting[size_t(picked[size_t(ranks[i])])];
                group.push_back(c);
                SlotEntry& s = r.slots[size_t(places[i])];
                s.kind = SlotKind::Human; s.clientId = c->id; s.name = c->name; s.ready = true;
            }
            for (size_t i = 0; i < r.slots.size(); ++i)
                if (r.slots[i].kind == SlotKind::Open) { r.slots[i].kind = SlotKind::Bot; r.slots[i].name = "@net.bot"; r.slots[i].ready = true; }
            for (Client* g : group) {
                sendQueueStatus(*g, 2);
                leaveQueue(*g);
                g->roomId = r.id;
            }
            log("matchmade %s: %zu players + %zu bots on %s", q.id.c_str(), group.size(), need - group.size(), map.file.c_str());
            startMatch(r);
        }
    }
    if (status) for (auto& [id, c] : clients) if (!c->queueId.empty() && c->conn) sendQueueStatus(*c, 1);
}

std::string Server::Impl::ratingKey(const std::string& queueId, uint64_t key) const {
    char hex[17];
    std::snprintf(hex, sizeof(hex), "%016llx", (unsigned long long)key);
    return queueId + ":" + hex;
}

Rating& Server::Impl::rating(const std::string& queueId, uint64_t key) { return ratings[ratingKey(queueId, key)]; }

void Server::Impl::loadRatings() {
    if (cfg.ratingsFile.empty()) return;
    std::ifstream f(cfg.ratingsFile);
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream s(line);
        std::string k; Rating r;
        if (s >> k >> r.value >> r.games) ratings[k] = r;
    }
}

void Server::Impl::saveRatings() {
    if (cfg.ratingsFile.empty()) return;
    const std::string tmp = cfg.ratingsFile + ".tmp";
    {
        std::ofstream f(tmp);
        for (auto& [k, r] : ratings) f << k << ' ' << r.value << ' ' << r.games << '\n';
    }
    std::rename(tmp.c_str(), cfg.ratingsFile.c_str());
}

} // namespace nemi::net
