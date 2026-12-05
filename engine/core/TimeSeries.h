// Deterministic host-owned recordings. All times are integer microseconds.
#pragma once
#include "FixedInterpolation.h"
#include "PhysicalUnits.h"
#include <algorithm>
#include <charconv>
#include <string>
#include <vector>

namespace aiverse::series {

enum class Quality { Missing, Recorded, Interpolated };
struct Reading {
    Fixed value{};
    Quality quality = Quality::Missing;
};
struct Sample {
    int64_t timeUs;
    std::optional<Fixed> value;
};
struct Channel {
    std::string id, source;
    units::Unit unit;
    int64_t offsetUs, maxGapUs;
    std::vector<Sample> samples;

    Reading at(int64_t timeUs) const {
        auto next = std::lower_bound(samples.begin(), samples.end(), timeUs,
            [](const Sample& row, int64_t t) { return row.timeUs < t; });
        if (next == samples.end() || !next->value) return {};
        if (next->timeUs == timeUs) return {*next->value, Quality::Recorded};
        if (next == samples.begin()) return {};
        const auto& prev = *std::prev(next);
        const auto span = next->timeUs - prev.timeUs;
        if (!prev.value || span > maxGapUs) return {};
        const auto t = Fixed::fromRatio(timeUs - prev.timeUs, span);
        const auto v = fxLerpBounded(*prev.value, *next->value, t);
        return v ? Reading{*v, Quality::Interpolated} : Reading{};
    }
};

class Recording {
public:
    static constexpr size_t kChannels = 32, kSamples = 65536, kBytes = 4 * 1024 * 1024;
    static constexpr int64_t kTimeLimit = int64_t{1} << 44;
    const std::vector<Channel>& channels() const { return channels_; }

    bool add(std::string id, std::string source, units::Unit unit, int64_t offsetUs, int64_t maxGapUs) {
        if (channels_.size() >= kChannels || !label(id) || !label(source) || units::symbol(unit).empty() ||
            offsetUs < -kTimeLimit || offsetUs > kTimeLimit || maxGapUs < 1 || maxGapUs > kTimeLimit)
            return false;
        for (const auto& c : channels_) if (c.id == id) return false;
        channels_.push_back({std::move(id), std::move(source), unit, offsetUs, maxGapUs, {}});
        return true;
    }

    // Use nullopt for a dropped sample. A channel is strictly monotone in session time.
    bool record(size_t index, int64_t localUs, std::optional<Fixed> value) {
        constexpr auto bound = int64_t{1} << 60;
        if (index >= channels_.size() || total_ >= kSamples || localUs < -kTimeLimit ||
            localUs > kTimeLimit || (value && (value->raw < -bound || value->raw > bound))) return false;
        auto& c = channels_[index];
        const auto t = localUs + c.offsetUs;
        if (t < -kTimeLimit || t > kTimeLimit || (!c.samples.empty() && t <= c.samples.back().timeUs))
            return false;
        c.samples.push_back({t, value});
        ++total_;
        return true;
    }

    std::vector<Reading> replay(int64_t timeUs) const {
        std::vector<Reading> out;
        out.reserve(channels_.size());
        for (const auto& c : channels_) out.push_back(c.at(timeUs));
        return out;
    }

    // Emit source-local timestamps and exact integer raw values, never decimal floats.
    std::string encode() const {
        std::string out = "AITS1\n";
        for (const auto& c : channels_) {
            out += "@ " + c.id + " " + c.source + " " + std::string(units::symbol(c.unit)) + " " +
                std::to_string(c.offsetUs) + " " + std::to_string(c.maxGapUs) + "\n";
            for (const auto& row : c.samples) {
                out += std::to_string(row.timeUs - c.offsetUs) + " " +
                    (row.value ? std::to_string(row.value->raw) : "?") + "\n";
            }
        }
        return out;
    }

    bool restore(std::string_view input) {
        if (input.size() > kBytes || line(input) != "AITS1") return false;
        Recording staged;
        while (!input.empty()) {
            auto row = line(input);
            auto first = token(row);
            int64_t a{}, b{};
            if (first == "@") {
                auto id = token(row);
                auto source = token(row);
                auto unit = units::parseUnit(token(row));
                if (!unit || !label(id) || !label(source) || !integer(token(row), a) ||
                    !integer(row, b) || !staged.add(std::string(id), std::string(source), *unit, a, b))
                    return false;
            } else {
                if (staged.channels_.empty() || !integer(first, a) || (row != "?" && !integer(row, b)) ||
                    !staged.record(staged.channels_.size() - 1, a, row == "?" ? std::nullopt :
                                   std::optional{Fixed::fromRaw(b)})) return false;
            }
        }
        *this = std::move(staged);
        return true;
    }

private:
    static bool label(std::string_view text) {
        return !text.empty() && text.size() <= 64 && text.find_first_not_of(
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-") == text.npos;
    }
    static bool integer(std::string_view text, int64_t& value) {
        if (text.empty()) return false;
        const auto end = text.data() + text.size();
        auto parsed = std::from_chars(text.data(), end, value);
        return parsed.ec == std::errc{} && parsed.ptr == end;
    }
    static std::string_view token(std::string_view& input, char sep = ' ') {
        auto n = input.find(sep);
        auto field = input.substr(0, n);
        input.remove_prefix(n == input.npos ? input.size() : n + 1);
        return field;
    }
    static std::string_view line(std::string_view& input) {
        auto row = token(input, '\n');
        if (row.ends_with('\r')) row.remove_suffix(1);
        return row;
    }

    std::vector<Channel> channels_;
    size_t total_ = 0;
};
} // namespace aiverse::series
