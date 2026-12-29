#pragma once
// Rules from files, read in Fledge (rule_reader.fdg): one row of numbers that a caller takes from the front in the order in which they were read.
#include "engine/core/FixedMath.h"
#include "engine/data/Json.h"
#include <bit>
#include <cstdint>
#include <span>
#include <string>
#include <type_traits>
#include <vector>

namespace nemi::fledge {

enum class RuleFile : int32_t {
    Perks, Summons, BattleDeck, Vehicles, VehicleSurfaces, VehicleZones, Wheeled, Race, RaceTrack, Hitboxes, Statuses, Attacks, Bosses, Schedule, Mob, Weapons,
    Interactions, Objectives, Sports, Senses, Story, LastStanding, Ecology, Animals, Growths, Blocks, VoxelWorld, VoxelSteps, Gear, ResidencyBlock, Residency,
    ResidencyConfig, SimulationLod, Encounter, LivingProfile, AiPlans, AiWeights, AiSamples, AiPace, AiPlaces, NarrativeWorld, Prestige, AiPlan, DeviceFrame, DeviceEnvelope,
    DeviceSightings, DeviceReadings, DeviceReading, DeviceAdvert, DeviceParts, DeviceHex, DeviceMoment, DeviceHeart, DeviceRoom,
    PerkStat, LiquidVolume, Destruction, DestructionSettings
};

// A row written the way RuleRows reads one: for `known`, or for a file.
struct RuleRow {
    std::vector<int64_t> row;
    RuleRow& operator()(int64_t n) { return row.push_back(n), *this; }
    RuleRow& operator()(std::string_view text);
    template <class... T> RuleRow& real(const T&... of) { return (one(of), ...), *this; }
    Json written(RuleFile what) const; // the value of a file that has these numbers
    operator std::span<const int64_t>() const { return row; }

private:
    void one(Real x) { row.push_back(std::bit_cast<int64_t>(x)); }
    void one(const Vec3& v) { one(v.x), one(v.y), one(v.z); }
};

class RuleRows {
public:
    // Throws a JsonError for the first thing that is wrong. `path` is how it names the file, `known` what else the reader has to know.
    RuleRows(const Json& file, RuleFile what, std::string_view path = {}, std::span<const int64_t> known = {});

    static constexpr int64_t kAbsent = INT64_MIN; // left out in the file: what the caller has stays

    int64_t next() { return row[at++]; }
    bool given() const { return row[at] != kAbsent; }
    bool skip() { return given() ? false : (++at, true); }

    // Whole numbers, truths, words and texts; a value that was left out stays as it is.
    template <class T> void whole(T& to) {
        if (const int64_t n = next(); n != kAbsent) to = T(n);
    }
    template <class T> void operator()(T& to) {
        if constexpr (std::is_same_v<T, std::string>) text(to);
        else if constexpr (std::is_same_v<T, std::vector<int64_t>>) list(to, [&](int64_t& x) { x = next(); });
        else {
            static_assert(std::is_integral_v<T> || std::is_enum_v<T>);
            whole(to);
        }
    }
    template <class A, class B, class... More> void operator()(A& a, B& b, More&... more) {
        (*this)(a);
        (*this)(b);
        ((*this)(more), ...);
    }
    void text(std::string& to);
    std::string text() {
        std::string out;
        text(out);
        return out;
    }

    // Parts of numbers of the simulation: 1500 thousandths are 1.5.
    void part(int64_t of, Real& to) {
        if (const int64_t n = next(); n != kAbsent) to = Real::fromRatio(n, of);
    }
    template <class... T> void milli(T&... to) { (one(to), ...); }
    // Numbers as they stand in the file.
    template <class... T> void real(T&... to) { (exact(to), ...); }

    // A list: `read` takes each item.
    size_t many() { return size_t(next()); }
    template <class T, class Read> void list(std::vector<T>& to, Read&& read) {
        to.assign(many(), T{});
        for (T& x : to) read(x);
    }
    template <class T, class Read> void list_if(std::vector<T>& to, Read&& read) {
        if (!skip()) list(to, read);
    }
    template <class Read> void each(Read&& read) {
        for (size_t n = many(); n > 0; --n) read();
    }

private:
    void one(Real& to) { part(1000, to); }
    void one(Vec2& to) { one(to.x), one(to.y); }
    void one(Vec3& to) { one(to.x), one(to.y), one(to.z); }
    template <class T> void exact(T& to) {
        if constexpr (std::is_same_v<T, Vec2>) exact(to.x), exact(to.y);
        else if constexpr (std::is_same_v<T, Vec3>) exact(to.x), exact(to.y), exact(to.z);
        else if (const int64_t n = next(); n != kAbsent) {
            // Both kinds of Real are one number of 8 bytes. The bits of -0.0 would mean that nothing is there, so it has others.
            constexpr bool whole = std::is_same_v<T, Fixed>;
            to = std::bit_cast<T>(!whole && n == 0x7ff8000000000001 ? kAbsent : n);
        }
    }

    std::vector<int64_t> row;
    size_t at = 0;
};

} // namespace nemi::fledge
