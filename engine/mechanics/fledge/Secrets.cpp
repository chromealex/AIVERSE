#include "engine/mechanics/fledge/Secrets.h"
#include "engine/fledge/Call.h"
#include <memory>

namespace nemi::fledge {
using namespace detail;
namespace {
SecretSum sum(const fl_arr_u8& from) {
    SecretSum out{};
    if (from.len == 32) std::memcpy(out.data(), from.ptr, 32);
    return out;
}
Items bytes(const SecretSum& s) { return items(std::span(s)); }
} // namespace

bool secretSees(const SecretZoneRow& z, int32_t seat) {
    BriefMemory memory;
    return nemi_fdg_secret_sees(z.kind, z.owner, items(z.seats), seat);
}
std::vector<int32_t> secretShown(const std::optional<SecretZoneRow>& was, const SecretZoneRow& zone, std::span<const int32_t> seats) {
    BriefMemory memory;
    const auto shown = std::make_unique<bool[]>(seats.size());
    const SecretZoneRow before = was.value_or(SecretZoneRow{});
    nemi_fdg_secret_shown(was ? before.kind : -1, before.owner, items(before.seats), zone.kind, zone.owner, items(zone.seats), items(seats), items(std::span(shown.get(), seats.size())));
    std::vector<int32_t> out;
    for (size_t i = 0; i < seats.size(); ++i)
        if (shown[i]) out.push_back(seats[i]);
    return out;
}
uint64_t secretHandle(uint64_t key, int64_t zone, uint64_t epoch, int64_t thing, int32_t seat) {
    BriefMemory memory;
    return uint64_t(nemi_fdg_secret_handle(int64_t(key), zone, int64_t(epoch), thing, seat));
}
void shuffleSecrets(std::span<int64_t> things, uint64_t seed) {
    BriefMemory memory;
    nemi_fdg_secret_shuffle(items(things), int64_t(seed));
}
int32_t findSecret(std::span<const int64_t> things, uint64_t key, int64_t zone, uint64_t epoch, int32_t seat, uint64_t handle) {
    BriefMemory memory;
    return nemi_fdg_secret_find(items(things), int64_t(key), zone, int64_t(epoch), seat, int64_t(handle));
}
SecretSum secretSalt(uint64_t key, int64_t zone, uint64_t epoch, uint64_t version) {
    SmallMemory memory;
    return sum(nemi_fdg_secret_salt(int64_t(key), zone, int64_t(epoch), int64_t(version)));
}
SecretSum secretSeal(int64_t zone, uint64_t epoch, uint64_t version, std::span<const int64_t> things, const SecretSum& salt) {
    SmallMemory memory;
    return sum(nemi_fdg_secret_sealed(zone, int64_t(epoch), int64_t(version), items(things), bytes(salt)));
}
SecretSeen secretView(std::span<const SecretZoneList> zones, uint64_t key, uint64_t version, int32_t seat) {
    ThreadMemory memory;
    std::vector<int64_t> rows, things;
    std::vector<int32_t> seats;
    for (const auto& z : zones) {
        seats.insert(seats.end(), z.row.seats.begin(), z.row.seats.end());
        things.insert(things.end(), z.things.begin(), z.things.end());
        rows.insert(rows.end(), {z.zone, z.row.kind, z.row.owner, z.ordered, int64_t(z.epoch), int64_t(seats.size()), int64_t(things.size())});
    }
    SecretSeen out;
    out.seals.resize(zones.size());
    const std::span<uint8_t> seals(reinterpret_cast<uint8_t*>(out.seals.data()), out.seals.size() * sizeof(SecretSum));
    out.things = copiedAs<int64_t>(nemi_fdg_secret_view(items(std::span(rows)), items(std::span(seats)), items(std::span(things)), int64_t(key), int64_t(version), seat, items(seals)));
    return out;
}
bool soundSecrets(std::span<const int64_t> known, std::span<const int64_t> lists, std::span<const int64_t> things, std::span<const int64_t> places) {
    ThreadMemory memory;
    return nemi_fdg_secret_sound(items(known), items(lists), items(things), items(places));
}

bool maySendDecision(std::span<const int32_t> seats, std::span<const int32_t> sent, bool over, int32_t seat) {
    BriefMemory memory;
    return nemi_fdg_secret_may(false, items(seats), items(sent), {}, over, seat);
}
bool mayShowDecision(std::span<const int32_t> seats, std::span<const int32_t> sent, std::span<const int32_t> open, bool over, int32_t seat) {
    BriefMemory memory;
    return nemi_fdg_secret_may(true, items(seats), items(sent), items(open), over, seat);
}
std::optional<std::vector<int64_t>> decideRound(std::span<const int32_t> seats, std::span<const int32_t> open, std::span<const int64_t> values, bool over, uint32_t end, uint32_t tick, int64_t missing) {
    BriefMemory memory;
    std::vector<int64_t> out(seats.size());
    if (!nemi_fdg_secret_decided(items(seats), items(open), items(values), over, end, tick, missing, items(std::span(out)))) return {};
    return out;
}
bool soundRound(std::span<const int32_t> seats, std::span<const int32_t> sent, std::span<const int32_t> open) {
    BriefMemory memory;
    return nemi_fdg_secret_sound_round(items(seats), items(sent), items(open));
}
uint64_t shortDecision(int64_t value, uint64_t salt) {
    BriefMemory memory;
    return uint64_t(nemi_fdg_secret_short_decision(value, int64_t(salt)));
}
SecretSum sealDecision(uint64_t round, int32_t seat, int64_t value, const SecretSum& salt) {
    SmallMemory memory;
    return sum(nemi_fdg_secret_decision(int64_t(round), seat, value, bytes(salt)));
}

} // namespace nemi::fledge
