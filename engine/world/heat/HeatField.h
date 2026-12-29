// Heat in matter: blocks of ice, metal, wax or lava conduct, melt, run down, freeze again and boil away.
//
//   HeatField field({.size = {48, 24, 48}, .cell = .1f, .ambient = 293});
//   field.box({10, 0, 10}, {20, 12, 20}, "ice", 263);        // cells and kelvins
//   field.air({{15, 6, 9}, 4, 900, 8});                      // a torch: hot air around a point
//   const HeatReport r = field.step();                       // one tick: r.melted, r.frozen, r.boiled
//   if (field.solid(x, y, z)) ...                            // walkable, blocks a shot; version() grows with every change
//
// Every filled cell keeps its energy; temperature follows from it, so melting takes the latent heat of the material and stops
// the thermometer until it is paid (enthalpy method). What one cell loses its neighbour gains to the last unit. Integers
// only: the result is the same on every machine and on the GPU (GpuHeat.h). Written in Fledge: engine/fledge/heat.fdg.
#pragma once
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace nemi { struct MatchCrossing; }
namespace nemi::heat {

struct HeatMaterial {
    const char* name;
    float capacity, liquidCapacity;   // MJ/(m3 K)
    float melts, latent;              // K, MJ/m3
    float boils, vapour;              // K, MJ/m3; boils 0: never here
    float conducts, liquidConducts;   // W/(m K)
    int stiff;                        // ticks per step of the liquid: 1 water, 12 lava
    uint32_t colour, liquidColour;
};
std::span<const HeatMaterial> materials();                    // cell value = index + 1, 0 is air
int findMaterial(std::string_view name);                      // -1: unknown

// The numbers one step needs per material, all integers. Unit of energy: 100 J/m3, of temperature: 1/16 K.
struct HeatLaw {
    int32_t solidRate = 0, liquidRate = 0;                    // temperature = ((energy >> 6) * rate) >> 11
    int32_t melts = 0, meltFrom = 0, meltTo = 0;              // temperature; energy at the start and the end of melting
    int32_t boils = 0, boilFrom = 0, boilTo = 0;              // boils 0: never
    int32_t solidFlow = 0, liquidFlow = 0;                    // conductance, 0..kMaxFlow
};
inline constexpr int32_t kMaxFlow = 1 << 14, kKelvin = 16, kMaxEnergy = 1 << 28;

struct HeatConfig {
    std::array<int, 3> size{32, 16, 32};                      // cells, y up; at most kMaxCells
    float cell = .1f;                                         // metres
    float seconds = .05f;                                     // of one step
    float speed = 60;                                         // how much faster than nature: a block of ice melts in minutes
    float ambient = 293;                                      // K, air inside and around
    float airExchange = 12;                                   // W/(m2 K), still air
    bool warmGround = false;                                  // false: the ground below takes no heat
    bool drains = false;                                      // true: liquid runs out over the sides, false: they hold it like a bowl
};
inline constexpr size_t kMaxCells = 1u << 20;

struct HeatAir { std::array<float, 3> at; float radius; float kelvin; float wind = 6; };     // cells; wind: times the exchange of still air
struct HeatReport { int melted = 0, frozen = 0, boiled = 0, moved = 0, fell = 0, drained = 0; bool operator==(const HeatReport&) const = default; };

class HeatField {
public:
    HeatField() : HeatField(HeatConfig{}) {}
    explicit HeatField(const HeatConfig& config);             // throws std::invalid_argument
    // Matter. Coordinates in cells; false for an unknown material.
    bool box(std::array<int, 3> from, std::array<int, 3> size, std::string_view material, float kelvin);
    void set(int x, int y, int z, uint8_t material, float kelvin);
    // Air of this step: cleared by calm(), hot or cold around a point.
    void calm();
    void air(const HeatAir& a);
    void setAmbient(float kelvin);

    HeatReport step();
    // The parts of step(), for the GPU twin and tests: energy of all cells after conduction, then melting water runs.
    void conduct();
    HeatReport settle();

    const HeatConfig& config() const { return config_; }
    size_t cells() const { return matter_.size(); }
    size_t index(int x, int y, int z) const { return size_t(x) + size_t(config_.size[0]) * (size_t(y) + size_t(config_.size[1]) * size_t(z)); }
    bool inside(int x, int y, int z) const { return x >= 0 && y >= 0 && z >= 0 && x < config_.size[0] && y < config_.size[1] && z < config_.size[2]; }
    uint8_t at(int x, int y, int z) const { return inside(x, y, z) ? matter_[index(x, y, z)] : uint8_t(0); }
    float kelvin(int x, int y, int z) const;                  // of the air where nothing is
    bool liquid(size_t i) const { return matter_[i] && energy_[i] >= laws_[matter_[i]].meltFrom + (laws_[matter_[i]].meltTo - laws_[matter_[i]].meltFrom) / 2; }
    bool solid(int x, int y, int z) const { return at(x, y, z) && !liquid(index(x, y, z)); }
    std::vector<int32_t> temperatures() const;                // of all cells, 1/kKelvin K: faster than kelvin() for each
    float melted(size_t i) const;                             // 0 solid .. 1 liquid
    int64_t energy() const;                                   // of everything
    uint32_t version() const { return version_; }             // grows when a cell melts, freezes, moves or goes
    uint64_t checksum() const;

    std::span<const uint8_t> matter() const { return matter_; }
    std::span<const int32_t> energies() const { return energy_; }
    std::span<const HeatLaw> laws() const { return laws_; }
    std::span<const int32_t> airTemperature() const { return airT_; }
    std::span<const int32_t> airFlow() const { return airG_; }
    int passes() const { return passes_; }
    int32_t outsideTemperature() const { return int32_t(std::llround(double(config_.ambient) * kKelvin)); }
    int32_t outsideFlow() const { return stillFlow_; }
    void takeEnergies(std::span<const int32_t> energies);     // from the GPU twin

    template <class Archive> friend void io(Archive& a, HeatField& f) {
        const auto real = [&](float& v) { uint32_t bits = std::bit_cast<uint32_t>(v); a(bits); v = std::bit_cast<float>(bits); };
        a(f.config_.size[0], f.config_.size[1], f.config_.size[2]);
        for (float* v : {&f.config_.cell, &f.config_.seconds, &f.config_.speed, &f.config_.ambient, &f.config_.airExchange}) real(*v);
        a(f.config_.warmGround, f.config_.drains, f.matter_, f.energy_, f.was_, f.used_, f.tick_, f.version_);
        if (!a.writing() && !f.restore()) a.fail();
    }

private:
    friend struct ::nemi::MatchCrossing;   // engine/game/fledge
    bool restore();
    void rates();
    void fill(std::array<int, 3> from, std::array<int, 3> to, uint8_t material, float kelvin);
    HeatConfig config_;
    std::vector<HeatLaw> laws_;                               // [0] is air
    std::vector<uint8_t> matter_, was_;                       // was_: liquid after the last step
    std::vector<int32_t> energy_, airT_, airG_;
    int passes_ = 1;
    uint32_t used_ = 0;                                       // materials that were ever here: the best conductor sets the number of passes
    int32_t stillFlow_ = 0;
    uint32_t tick_ = 0, version_ = 1;
};

} // namespace nemi::heat
