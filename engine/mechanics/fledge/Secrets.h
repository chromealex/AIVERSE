#pragma once
// Hidden zones and decisions made at once (nemilib/mechanics/SecretState.h). In Fledge: secret_rules.fdg.
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

using SecretSum = std::array<uint8_t, 32>;
struct SecretZoneRow {
    uint8_t kind;
    int64_t owner;
    std::span<const int32_t> seats;
};
struct SecretZoneList {
    int64_t zone;
    uint64_t epoch;
    SecretZoneRow row;
    bool ordered;
    std::span<const int64_t> things;
};
struct SecretSeen {
    std::vector<int64_t> things;  // handle and number of each, zone after zone; number 0: hidden
    std::vector<SecretSum> seals; // of each zone, zeros for one that is seen
};

bool secretSees(const SecretZoneRow& zone, int32_t seat);
std::vector<int32_t> secretShown(const std::optional<SecretZoneRow>& was, const SecretZoneRow& zone, std::span<const int32_t> seats);
uint64_t secretHandle(uint64_t key, int64_t zone, uint64_t epoch, int64_t thing, int32_t seat);
void shuffleSecrets(std::span<int64_t> things, uint64_t seed);
int32_t findSecret(std::span<const int64_t> things, uint64_t key, int64_t zone, uint64_t epoch, int32_t seat, uint64_t handle);
SecretSum secretSalt(uint64_t key, int64_t zone, uint64_t epoch, uint64_t version);
SecretSum secretSeal(int64_t zone, uint64_t epoch, uint64_t version, std::span<const int64_t> things, const SecretSum& salt);
SecretSeen secretView(std::span<const SecretZoneList> zones, uint64_t key, uint64_t version, int32_t seat);
bool soundSecrets(std::span<const int64_t> known, std::span<const int64_t> lists, std::span<const int64_t> things, std::span<const int64_t> places);

bool maySendDecision(std::span<const int32_t> seats, std::span<const int32_t> sent, bool over, int32_t seat);
bool mayShowDecision(std::span<const int32_t> seats, std::span<const int32_t> sent, std::span<const int32_t> open, bool over, int32_t seat);
std::optional<std::vector<int64_t>> decideRound(std::span<const int32_t> seats, std::span<const int32_t> open, std::span<const int64_t> values, bool over, uint32_t end, uint32_t tick, int64_t missing);
bool soundRound(std::span<const int32_t> seats, std::span<const int32_t> sent, std::span<const int32_t> open);
uint64_t shortDecision(int64_t value, uint64_t salt);
SecretSum sealDecision(uint64_t round, int32_t seat, int64_t value, const SecretSum& salt);

} // namespace nemi::fledge
