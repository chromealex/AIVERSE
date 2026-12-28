// How sound gets from a place to the ear through the geometry of a level: around corners, through openings, and through walls.
//
//   SoundSpace space({-20, 0, -20}, .5f, 80, 8, 80);           // cells of air; walls are painted into it
//   space.box({0, 1.5f, 0}, {10, 3, .3f}, 0, "brick");
//   SoundFieldSolver solver;
//   solver.begin(space, ear);
//   while (!solver.advance(4000)) {}                          // a slice per frame, or all at once
//   auto field = solver.field();                              // immutable: any thread asks it for any source
//   SoundPath p = field->path({4, 1, 9});                     // from where, how far, how much quieter and duller
//
// One search from the ear finds the shortest way to every cell (any angle, lazy Theta*), so a source costs one look-up and may
// move freely. Bending around an edge costs loudness and highs by Maekawa's formula from the detour; a wall lets through
// what its surface says. Both arrive together, the louder one gives the direction. Rays from the ear measure the room.
// Presentation only, never simulation state: creatures hear through ECHO (libraries/include/nemilib/world/EchoEcs.h).
//
// GPU-TWIN: exempt — the audio thread needs the answer on the CPU, and the search is a priority queue with one small front.
#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace nemi::audio {

using SoundPoint = std::array<float, 3>;

struct SoundSurface {
    const char* name;
    float loss;        // dB at 250 Hz through one wall of it; 6 dB more per octave
    float absorb;      // share of the energy it takes at every reflection
};
std::span<const SoundSurface> soundSurfaces();
int findSoundSurface(std::string_view name);      // -1: unknown

class SoundSpace {
    friend class Mixer;                          // hands the lists to the voices
    friend class SoundField;
    friend class SoundFieldSolver;
public:
    SoundSpace(SoundPoint corner, float cell, int nx, int ny, int nz);    // throws std::invalid_argument over 4 million cells
    // Paints every cell the box touches with at least a third of its thickness; a thin wall is never lost. False: unknown surface.
    bool box(SoundPoint centre, SoundPoint size, float yaw, std::string_view surface);
    void open(SoundPoint centre, SoundPoint size, float yaw = 0);         // back to air: a door that opens, a broken wall
    void set(int x, int y, int z, uint8_t surface);                       // 0 air, else index of the surface + 1
    void clear();

    uint8_t at(int x, int y, int z) const { return cells_[index(x, y, z)]; }
    bool inside(int x, int y, int z) const { return x >= 0 && y >= 0 && z >= 0 && x < n_[0] && y < n_[1] && z < n_[2]; }
    size_t index(int x, int y, int z) const { return size_t(x) + size_t(n_[0]) * (size_t(y) + size_t(n_[1]) * size_t(z)); }
    std::array<int, 3> cellOf(SoundPoint p) const;                        // clamped into the space
    SoundPoint centre(int x, int y, int z) const { return {corner_[0] + (float(x) + .5f) * cell_, corner_[1] + (float(y) + .5f) * cell_, corner_[2] + (float(z) + .5f) * cell_}; }
    const std::array<int, 3>& size() const { return n_; }
    float cell() const { return cell_; }
    SoundPoint corner() const { return corner_; }
    size_t cells() const { return cells_.size(); }
    uint64_t version() const { return version_; }                         // grows with every real change
private:
    bool paint(SoundPoint centre, SoundPoint size, float yaw, int surface);
    SoundPoint corner_;
    float cell_;
    std::array<int, 3> n_;
    std::vector<uint8_t> cells_;
    uint64_t version_ = 1;
};

struct SoundPath {
    SoundPoint from{0, 0, 0};    // where it seems to come from: direction of arrival, length of the way
    float gain = 1;              // on top of the fall with distance
    float cutoff = 0;            // low-pass Hz, 0 = open
    float distance = 0;          // length of the way
    float hidden = 0;            // 0 in sight .. 1 only heard through walls or far around them
};
struct SoundRoom {
    float seconds = 0;           // reverberation time of the place where the ear is
    float enclosed = 0;          // 0 open air .. 1 closed room
    float size = 0;              // metres a sound flies between two walls
};

class SoundField {
public:
    SoundPath path(SoundPoint source) const { return path(source, ear_); }
    SoundPath path(SoundPoint source, SoundPoint ear) const;    // the ear a step away from where the field was made
    const SoundRoom& room() const { return room_; }
    SoundPoint ear() const { return ear_; }
    uint64_t version() const { return space_.version(); }
    // The way itself, ear first, for overlays and tests; empty when there is none.
    std::vector<SoundPoint> way(SoundPoint source) const;
private:
    friend class Mixer;
    friend class SoundFieldSolver;
    explicit SoundField(const SoundSpace& s) : space_(s) {}
    SoundSpace space_;
    SoundPoint ear_{};
    int32_t root_ = -1;                          // the cell of the ear, -1: buried
    std::vector<float> length_;                  // of the way from the ear, < 0: not reached
    std::vector<int32_t> bend_, first_;          // the last corner before the cell, the first corner after the ear
    SoundRoom room_;
};

class SoundFieldSolver {
public:
    void begin(const SoundSpace& space, SoundPoint ear, float reach = 60);    // copies the space; ways longer than `reach` metres are left out
    bool advance(int cells);                     // true: finished
    bool running() const { return bool(work_); }
    std::shared_ptr<const SoundField> field() const { return done_; }          // of the last finished run
private:
    std::shared_ptr<SoundField> work_, done_;
    std::vector<uint64_t> open_;                 // length of the way and cell, the search keeps them
    std::vector<uint8_t> closed_;
    float reach_ = 60;
};

} // namespace nemi::audio
