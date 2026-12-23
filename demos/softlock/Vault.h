// The vault of the softlock demo: one GameCore map that the visitor edits, the engine's proof about it and a hero that
// walks the answer in the running game. No device here, so tests use the same code as the page.
#pragma once
#include "engine/game/GameCore.h"
#include "engine/game/SoftlockMap.h"
#include <array>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::softlockdemo {

inline constexpr int kWidth = 20, kHeight = 9;
enum Fix : int { Lever, KeyInside, PatientGrille, kFixes };
struct Cell { int x = 0, z = 0; bool operator==(const Cell&) const = default; };
struct Spot { float x = 0, z = 0; };

class Vault {
public:
    Vault() { rebuild(); }
    bool fixed(Fix f) const { return fixes_[size_t(f)]; }
    void fix(Fix f, bool on);
    bool edit(Cell c);                                   // a wall becomes floor, floor becomes a wall; false: the cell is in use
    void reset();

    const Json& report() const { return report_; }       // the same report as map_softlock_check
    std::string status() const { return report_.getStr("status"); }
    std::vector<std::string> steps() const;              // what the hero will do: into the dead end, or to the treasure
    std::vector<Cell> trapped() const;                   // where the player is locked in

    void walk();                                         // the hero starts and follows the steps in the game
    void update(double seconds);                         // advances the game while the hero walks
    bool walking() const { return walking_; }
    bool finished() const { return sim_->result() == 1; }
    Spot hero() const;
    float heading() const { return heading_; }           // radians, 0 looks along +z
    const std::vector<Spot>& trail() const { return trail_; }

    bool wall(Cell c) const { return rows_[size_t(c.z)][size_t(c.x)] == '#'; }
    bool door(Cell c) const;                             // a door stands on the cell now
    bool hasKey() const;
    bool leverPulled() const;
    Cell key() const { return fixed(KeyInside) ? Cell{13, 1} : Cell{3, 7}; }

private:
    Json map() const;
    void rebuild();
    void start();
    void order(float x, float z);

    std::array<bool, kFixes> fixes_{};
    std::vector<std::string> rows_;
    game::SoftlockModel model_;
    playtest::SoftlockResult result_;
    Json report_;
    std::unique_ptr<Simulation> sim_;
    Entity hero_;
    std::vector<Cell> way_;
    std::vector<Spot> trail_;
    size_t next_ = 0;
    int idle_ = 0, nudges_ = 0;
    bool walking_ = false;
    double clock_ = 0;
    float heading_ = 1.57f;
};

inline constexpr Cell kGrille{7, 3}, kTrap{9, 3}, kAltar{14, 4}, kVaultDoor{15, 4}, kLever{12, 1};
} // namespace aiverse::softlockdemo
