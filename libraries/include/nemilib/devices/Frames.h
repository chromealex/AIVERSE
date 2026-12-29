#pragma once
// DeviceLink · frames. Vendor-neutral decoding of Bluetooth LE advertising data into normalized readings.
// Standard formats are decoded in beacons.fdg (iBeacon, Eddystone UID/TLM, BTHome v2 unencrypted, GATT Heart Rate
// Measurement); vendor formats are described by data (see Profiles.h) so a new device needs a profile file, not code.
#include "engine/data/fledge/RuleRows.h"
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::lib::devices {

using Bytes = std::vector<uint8_t>;

// What a reading means. Values use fixed units so drivers agree: battery percent or millivolts, temperature
// and humidity in hundredths, heart rate in beats per minute, button in press count or event code.
enum class Kind : uint8_t { Presence, Button, BatteryPercent, BatteryMillivolts, TemperatureCenti, HumidityCenti,
                            HeartRate, Motion, Fall, Counter };

inline const char *kindName(Kind k) {
    static constexpr const char *names[] = {"presence", "button", "batteryPercent", "batteryMillivolts", "temperatureCenti",
                                            "humidityCenti", "heartRate", "motion", "fall", "counter"};
    return k <= Kind::Counter ? names[size_t(k)] : "unknown";
}

inline std::optional<Kind> kindFromName(std::string_view s) {
    for (uint8_t i = 0; i <= uint8_t(Kind::Counter); ++i)
        if (s == kindName(Kind(i))) return Kind(i);
    return std::nullopt;
}

struct Value {
    Kind kind{};
    int64_t value = 0;
    friend bool operator==(const Value &, const Value &) = default;
};

// One decoded advertisement: a stable identity when the frame carries one (iBeacon, Eddystone UID), the
// format that produced it, and values. An empty identity means "use the transport address".
struct Frame {
    std::string format, identity;
    std::vector<Value> values;
};

// AD structure: length, type, data. Malformed tails are ignored, never read past the buffer.
struct Ad {
    uint8_t type = 0;
    std::string_view data; // view into the caller's bytes as chars
};

namespace detail {
using fledge::RuleFile;
using fledge::RuleRow;
using fledge::RuleRows;
inline std::string_view chars(const Bytes &b) { return {reinterpret_cast<const char *>(b.data()), b.size()}; }
inline RuleRows ask(RuleFile what, const RuleRow &given) { return RuleRows(Json(), what, {}, given); }
inline RuleRows ask(RuleFile what, std::string_view text) { return ask(what, RuleRow()(text)); }
inline std::vector<Value> values(RuleRows &r) {
    std::vector<Value> out;
    r.list(out, [&](Value &v) { r(v.kind), v.value = r.next(); });
    return out;
}
} // namespace detail

inline std::vector<Ad> parseAd(const Bytes &adv) {
    auto r = detail::ask(detail::RuleFile::DeviceParts, detail::chars(adv));
    std::vector<Ad> out;
    size_t at = 0;
    r.list(out, [&](Ad &a) {
        r(a.type);
        const auto size = size_t(r.next());
        a.data = detail::chars(adv).substr(at + 2, size);
        at += size + 2;
    });
    return out;
}
// Hex text (any case, optional separators ':' '-' ' ') to bytes; nullopt on odd length or bad digit.
inline std::optional<Bytes> fromHex(std::string_view s) {
    auto r = detail::ask(detail::RuleFile::DeviceHex, s);
    if (!r.next()) return std::nullopt;
    const auto b = r.text();
    return Bytes(b.begin(), b.end());
}
// GATT Heart Rate Measurement characteristic (0x2A37) as delivered by a phone or hub bridge.
inline std::optional<Value> heartRateMeasurement(const Bytes &v) {
    auto r = detail::ask(detail::RuleFile::DeviceHeart, detail::chars(v));
    const auto all = detail::values(r);
    return all.empty() ? std::nullopt : std::optional(all[0]);
}
// Built-in decoders in a fixed order; the first match wins.
inline std::optional<Frame> decodeStandard(const Bytes &adv) {
    auto r = detail::ask(detail::RuleFile::DeviceAdvert, detail::chars(adv));
    if (!r.next()) return std::nullopt;
    Frame f;
    r(f.format, f.identity);
    f.values = detail::values(r);
    return f;
}

} // namespace nemi::lib::devices
