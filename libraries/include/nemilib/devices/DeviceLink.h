#pragma once
// DeviceLink: connect any wireless device to a Nemi project through one abstraction.
//
//   transport (HTTP/MQTT/serial, outside this library) -> envelope profile -> sightings
//   sighting advertisement -> frame profiles (vendor JSON) -> standard decoders (iBeacon, Eddystone, BTHome)
//   -> Reading {device identity, receiver, time, rssi, values}  -> project-owned registry and ZoneTracker
//
// Drivers are data: a ProfileSet holds envelope and frame profiles loaded from JSON. The library has no I/O,
// clock or global state; the caller supplies transport time and receiver, and owns persistence and authority.
#include "Frames.h"
#include "Profiles.h"
#include "Zones.h"

namespace nemi::lib::devices {

struct Reading {
    std::string device;   // frame identity, else "mac:<address>"
    std::string address, receiver, format, profile;
    int rssi = 0;
    int64_t timeMs = 0;
    std::vector<Value> values;
};

class ProfileSet {
public:
    // Accepts one profile object or {"profiles": [...]}. Duplicate IDs are rejected.
    void load(const Json &doc) {
        if (doc.has("profiles")) {
            require(doc["profiles"].isArray(), "profiles must be a list");
            for (auto &p : doc["profiles"].items()) load(p);
            return;
        }
        const auto kind = doc.getStr("kind");
        if (kind == "frame") {
            auto p = FrameProfile::parse(doc);
            require(!has(p.id), "duplicate profile " + p.id);
            frames_.push_back(std::move(p));
        } else if (kind == "envelope") {
            auto p = EnvelopeProfile::parse(doc);
            require(!has(p.id), "duplicate profile " + p.id);
            envelopes_.push_back(std::move(p));
        } else {
            throw ProfileError("profile kind must be frame or envelope");
        }
    }
    bool has(const std::string &id) const {
        for (auto &f : frames_) if (f.id == id) return true;
        for (auto &e : envelopes_) if (e.id == id) return true;
        return false;
    }
    const EnvelopeProfile *envelope(const std::string &id) const {
        for (auto &e : envelopes_) if (e.id == id) return &e;
        return nullptr;
    }
    const std::vector<FrameProfile> &frames() const { return frames_; }
    const std::vector<EnvelopeProfile> &envelopes() const { return envelopes_; }

    // Vendor profiles first (more specific), then standard formats; an unrecognized advertisement still yields a
    // presence reading keyed by its address so unknown devices can be discovered and registered.
    // Ready readings from an app or service get no presence, the sender reports what it measured.
    Reading decode(const Sighting &s) const {
        detail::RuleRow w;
        w(s.address)(s.receiver)(detail::chars(s.advertisement))(s.identity)(s.rssi)(s.timeMs)(int64_t(s.values.size()));
        for (auto &v : s.values) w(int64_t(v.kind))(v.value);
        writeFrames(w);
        auto r = detail::ask(detail::RuleFile::DeviceReading, w);
        return reading(r);
    }

    // One upload from a receiver: envelope -> sightings -> readings.
    std::vector<Reading> ingest(const std::string &envelopeId, const Json &body, const std::string &transportReceiver,
                                int64_t transportTimeMs, int *rejected = nullptr) const {
        const auto *e = envelope(envelopeId);
        require(e != nullptr, "unknown envelope profile " + envelopeId);
        auto w = e->upload(transportReceiver, transportTimeMs);
        writeFrames(w);
        detail::RuleRows r(body, detail::RuleFile::DeviceReadings, {}, w);
        const auto bad = int(r.next());
        std::vector<Reading> out;
        r.list(out, [&](Reading &x) { x = reading(r); });
        if (rejected) *rejected = bad;
        return out;
    }

private:
    void writeFrames(detail::RuleRow &w) const {
        w(int64_t(frames_.size()));
        for (auto &f : frames_) f.write(w);
    }
    static Reading reading(detail::RuleRows &r) {
        Reading x;
        r(x.address, x.receiver, x.rssi);
        x.timeMs = r.next();
        r(x.device, x.format, x.profile);
        x.values = detail::values(r);
        return x;
    }
    std::vector<FrameProfile> frames_;
    std::vector<EnvelopeProfile> envelopes_;
};

} // namespace nemi::lib::devices
