#pragma once
// DeviceLink · zones. Deterministic room-level presence from signal strength: each receiver (gateway, fixed
// beacon scanner) belongs to a zone; a device's zone is the receiver zone with the strongest smoothed signal,
// switched only after it leads by a hysteresis margin for a dwell time. Integer math only, so the same ordered
// input always produces the same transitions (replay-safe); beacon_rooms.fdg holds the rules. Not a trilateration engine: accuracy is "which room".
#include "engine/data/fledge/RuleRows.h"
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace nemi::lib::devices {

struct ZoneConfig {
    int minRssi = -95;        // weaker sightings are ignored
    int alphaPermille = 300;  // smoothing weight of a new sample
    int hysteresisDb = 6;     // a new zone must lead the current one by this much
    int64_t dwellMs = 3000;   // and keep leading for this long
    int64_t staleMs = 15000;  // a receiver that has not heard the device for this long no longer counts
};

struct ZoneChange {
    std::string device, from, to; // empty "to": lost
    int64_t timeMs = 0;
    friend bool operator==(const ZoneChange &, const ZoneChange &) = default;
};

// Persistable tracker state, so a stateless host (a plugin called once per upload) can restore the tracker,
// feed one batch and store it again with the same result as a long-running process.
struct ZoneReceiverState {
    std::string receiver;
    int64_t smoothed = 0, lastMs = 0;
    friend bool operator==(const ZoneReceiverState &, const ZoneReceiverState &) = default;
};
struct ZoneDeviceState {
    std::string device, zone, candidate;
    int64_t candidateSince = 0;
    std::vector<ZoneReceiverState> receivers;
    friend bool operator==(const ZoneDeviceState &, const ZoneDeviceState &) = default;
};

class ZoneTracker {
public:
    explicit ZoneTracker(ZoneConfig c = {}) : config_(c) {}
    void setReceiverZone(const std::string &receiver, const std::string &zone) { zones_[receiver] = zone; }
    const std::string &zoneOf(const std::string &device) const {
        static const std::string none;
        auto it = devices_.find(device);
        return it == devices_.end() ? none : it->second.zone;
    }

    // Feed sightings in time order per device. Returns a change when the device's zone switches.
    std::optional<ZoneChange> observe(const std::string &device, const std::string &receiver, int rssi, int64_t timeMs) {
        return step(device, &receiver, rssi, timeMs);
    }
    // Advance time without a sighting (e.g. a periodic tick) so a silent device is reported lost.
    std::optional<ZoneChange> expire(const std::string &device, int64_t nowMs) { return step(device, nullptr, 0, nowMs); }

    std::vector<ZoneDeviceState> snapshot() const {
        std::vector<ZoneDeviceState> out;
        for (auto &[id, d] : devices_) {
            ZoneDeviceState s{id, d.zone, d.candidate, d.candidateSince, {}};
            for (auto &[rx, r] : d.receivers) s.receivers.push_back({rx, r.smoothed, r.lastMs});
            out.push_back(std::move(s));
        }
        return out;
    }
    void restore(const std::vector<ZoneDeviceState> &states) {
        devices_.clear();
        for (auto &s : states) {
            auto &d = devices_[s.device];
            d.zone = s.zone;
            d.candidate = s.candidate;
            d.candidateSince = s.candidateSince;
            for (auto &r : s.receivers) d.receivers[r.receiver] = {r.smoothed, r.lastMs};
        }
    }

private:
    struct Receiver { int64_t smoothed = 0, lastMs = 0; };
    struct Device {
        std::map<std::string, Receiver> receivers;
        std::string zone, candidate;
        int64_t candidateSince = 0;
    };
    std::optional<ZoneChange> step(const std::string &device, const std::string *receiver, int rssi, int64_t timeMs) {
        const auto it = devices_.find(device);
        if (it == devices_.end() && !receiver) return std::nullopt;
        fledge::RuleRow w;
        w(config_.minRssi)(config_.alphaPermille)(config_.hysteresisDb)(config_.dwellMs)(config_.staleMs);
        // The rooms of the receivers that matter: those that have heard the device and this one.
        std::map<std::string, std::string> rooms;
        if (receiver)
            if (auto z = zones_.find(*receiver); z != zones_.end()) rooms.insert(*z);
        if (it != devices_.end())
            for (auto &[id, r] : it->second.receivers) rooms[id] = zones_[id];
        w(int64_t(rooms.size()));
        for (auto &[id, zone] : rooms) w(id)(zone);
        w(it != devices_.end());
        if (it != devices_.end()) {
            const auto &d = it->second;
            w(d.zone)(d.candidate)(d.candidateSince)(int64_t(d.receivers.size()));
            for (auto &[id, r] : d.receivers) w(id)(r.smoothed)(r.lastMs);
        }
        w(receiver != nullptr)(receiver ? *receiver : std::string())(rssi)(timeMs);
        fledge::RuleRows r(Json(), fledge::RuleFile::DeviceRoom, {}, w);
        const bool moved = r.next() != 0;
        if (!r.next()) return std::nullopt;
        auto &d = devices_[device];
        const std::string from = d.zone;
        r(d.zone, d.candidate, d.candidateSince);
        for (size_t n = r.many(); n > 0; --n) {
            auto &x = d.receivers[r.text()];
            r(x.smoothed, x.lastMs);
        }
        if (!moved) return std::nullopt;
        return ZoneChange{device, from, d.zone, timeMs};
    }
    ZoneConfig config_;
    std::map<std::string, std::string> zones_;
    std::map<std::string, Device> devices_;
};

} // namespace nemi::lib::devices
