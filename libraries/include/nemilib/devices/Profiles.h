#pragma once
// DeviceLink · profiles. Data-driven drivers so any vendor can be connected with a JSON file:
//  - a frame profile decodes a vendor advertisement (manufacturer or service data) by byte offsets;
//  - an envelope profile reads a gateway upload (HTTP body or MQTT message) into sightings.
// Profiles never execute code. Unknown keys are rejected so a typo does not silently drop a field.
// beacon_files.fdg reads and applies them.
#include "Frames.h"
#include <stdexcept>

namespace nemi::lib::devices {

struct ProfileError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

inline void require(bool ok, const std::string &why) {
    if (!ok) throw ProfileError(why);
}

namespace detail {
inline RuleRows profile(const Json &j, RuleFile what) try { return RuleRows(j, what); } catch (const JsonError &e) { throw ProfileError(e.what()); }
} // namespace detail

struct Field {
    Kind kind{};
    size_t offset = 0, size = 1;
    bool isSigned = false, bigEndian = false;
    uint32_t mask = 0xFFFFFFFFu;
    uint8_t shift = 0;
    int64_t scale = 1, divisor = 1, bias = 0; // value = (raw * scale) / divisor + bias
    bool skipZero = false; // e.g. a button field whose 0 means "no press"
};

struct FrameProfile {
    std::string id, vendor, model;
    bool serviceMatch = false; // 16-bit service data, else manufacturer data
    uint16_t key = 0;          // company ID or service UUID
    std::string prefix;        // bytes that must follow the key
    size_t identityOffset = 0, identitySize = 0; // hex identity after the key; size 0: none
    std::vector<Field> fields;

    static FrameProfile parse(const Json &j) {
        auto r = detail::profile(j, detail::RuleFile::DeviceFrame);
        FrameProfile p;
        r(p.id, p.vendor, p.model, p.serviceMatch, p.key, p.prefix, p.identityOffset, p.identitySize);
        r.list(p.fields, [&](Field &f) { r(f.kind, f.offset, f.size, f.isSigned, f.bigEndian, f.mask, f.shift, f.scale, f.divisor, f.bias, f.skipZero); });
        return p;
    }
    void write(detail::RuleRow &w) const {
        w(id)(serviceMatch)(key)(prefix)(int64_t(identityOffset))(int64_t(identitySize))(int64_t(fields.size()));
        for (auto &f : fields)
            w(int64_t(f.kind))(int64_t(f.offset))(int64_t(f.size))(f.isSigned)(f.bigEndian)(f.mask)(f.shift)(f.scale)(f.divisor)(f.bias)(f.skipZero);
    }
};

struct Sighting {
    std::string address;  // lowercase hex without separators
    std::string receiver; // gateway or scanner that heard it
    int rssi = 0;
    int64_t timeMs = 0;
    Bytes advertisement;
    std::string type; // vendor's own device type label, if the envelope has one
    // Ready readings (watch or phone app, cloud API): a stable identity and values instead of an advertisement.
    std::string identity;
    std::vector<Value> values;
};

// "YYYY-MM-DDTHH:MM:SS[.fff]Z" to milliseconds; nullopt otherwise. Offsets other than Z are not accepted.
inline std::optional<int64_t> isoMs(const std::string &s) {
    auto r = detail::ask(detail::RuleFile::DeviceMoment, s);
    return r.next() ? std::optional(r.next()) : std::nullopt;
}

struct EnvelopeProfile {
    std::string id, vendor, model;
    std::string items, address, rssi, advertisement, time, timeUnit = "ms", receiver, batchReceiver, type;
    std::string device;                                   // readings mode: path to the device's stable ID
    bool keyedByAddress = false; // items is an object whose keys are device addresses (Ruuvi style)
    std::vector<std::pair<Kind, std::string>> valuePaths; // readings mode: kind -> path
    std::vector<std::string> skipTypes;

    static EnvelopeProfile parse(const Json &j) {
        auto r = detail::profile(j, detail::RuleFile::DeviceEnvelope);
        EnvelopeProfile p;
        r(p.id, p.vendor, p.model, p.items, p.address, p.rssi, p.advertisement, p.time, p.timeUnit, p.receiver, p.batchReceiver, p.type, p.device, p.keyedByAddress);
        r.list(p.valuePaths, [&](auto &v) { r(v.first, v.second); });
        r.list(p.skipTypes, r);
        return p;
    }
    // What the readers of an upload are given: who sent it, when, and how it is laid out.
    detail::RuleRow upload(const std::string &transportReceiver, int64_t transportTimeMs) const {
        detail::RuleRow w;
        w(transportReceiver)(transportTimeMs);
        for (auto *s : {&id, &items, &address, &rssi, &advertisement, &time, &timeUnit, &receiver, &batchReceiver, &type, &device}) w(*s);
        w(keyedByAddress)(int64_t(valuePaths.size()));
        for (auto &[kind, path] : valuePaths) w(int64_t(kind))(path);
        w(int64_t(skipTypes.size()));
        for (auto &s : skipTypes) w(s);
        return w;
    }

    // The receiver and time from the transport are used when the payload has none. Malformed entries are counted
    // and skipped, so one bad advertisement never drops the batch.
    std::vector<Sighting> read(const Json &body, const std::string &transportReceiver, int64_t transportTimeMs, int *rejected = nullptr) const {
        detail::RuleRows r(body, detail::RuleFile::DeviceSightings, {}, upload(transportReceiver, transportTimeMs));
        const auto bad = int(r.next());
        std::vector<Sighting> out;
        r.list(out, [&](Sighting &s) {
            r(s.address, s.receiver);
            const auto adv = r.text();
            s.advertisement.assign(adv.begin(), adv.end());
            r(s.type, s.identity, s.rssi);
            s.timeMs = r.next();
            s.values = detail::values(r);
        });
        if (rejected) *rejected = bad;
        return out;
    }
};

} // namespace nemi::lib::devices
