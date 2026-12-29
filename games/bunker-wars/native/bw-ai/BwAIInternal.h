// Internals of the Bunker Wars computer player (BwAI*.cpp): the per-update context and the functions each file
// implements. Not included outside these files.
#pragma once
#include "BwAI.h"
#include <algorithm>

namespace nemi::game {

constexpr Real kBwInf = Real::fromInt(int64_t(1) << 30);

// What fledge/ranks.fdg is told of the bot and answers (BwMind, BwOrder there)
struct BwMind {
    Real safety, reserve, scan, defendTime, towerFactor, smithyFactor, distanceFactor, upgradeAfter, frostEvery, frostRest, develop, near, far, hillGoal;
    int32_t minGroup, attacks, defenses, oneUpgrade, structured, converts, frostAttacks, frostDefenses, custom, mode, state, target, attacking, ownPoints, players, spare;
};
struct BwOrder {
    enum Kind : int32_t { Send, Upgrade, Wait, State };
    Real wait;
    int32_t kind, from, to, units;
};

struct BwRows;

struct BwAI::Ctx {
    Ctx(Simulation& s, GameCore& mod, BwAI& bot, const BwAIConfig& c, const BwProfile& p, Real d);
    ~Ctx();
    Simulation& sim;
    GameCore& m;
    const Rules& R;
    BwAI& ai;
    const BwAIConfig& cfg;
    const BwProfile& prof;
    Real dt{};
    BwWorld* w = nullptr;            // built lazily by world()
    BwWorld store;
    bool built = false;
    BwWorld& world();
    std::unique_ptr<BwRows> rows_;   // what of it goes to the Fledge code (BwAIFledge.h)
    bool rowsNow_ = false;                   // false: the player's own commands have changed points since
    const BwRows& rows() { return rowsToFill(); }   // as it is now
    BwRows& rowsToFill();
    uint8_t me() const { return ai.player_; }
    // ---- relations and routes (AIBase / AI6Shared)
    bool neutral(uint8_t p) const { return p == 0; }
    bool ally(uint8_t a, uint8_t b);                               // InAlliance
    bool enemy(uint8_t a, uint8_t b) { return !ally(a, b) && !neutral(a) && !neutral(b); }
    Real dist(int i, int j);                                      // route AI length, < 0: no route
    bool route(int i, int j);                                     // an open route now (RoutesModule.FindUnlocked)
    bool screen(int i) { return i >= 0 && size_t(i) < world().pts.size() && world().pts[size_t(i)].onScreen; }   // IsPointInsideScreen
    Real px(int pixels) const { return Real::fromInt(pixels) / cfg.pxPerCell; }
    Real kothScore(uint8_t player);
    Real kothMax();
    bool blizzard();
    // commands
    void send(int from, int to, int units);                        // AI6Shared.InvokeSend (exact count)
    void sendPercent(int from, int to, Real percent);             // PointInfo.Go(target, percent)
    void upgrade(int point, int type);                             // kCmdUpgrade into a type
    bool cast(int ability, Vec3 point, Entity target = kNullEntity);
    uint32_t submit(Command c);
};

BwRole bwRoleOf(const Rules& R, const BwAIConfig& cfg, uint16_t type);

struct BwImpl {
    using Ctx = BwAI::Ctx;
    // BwAIWorld.cpp
    static void buildWorld(Ctx& c, BwWorld& w);
    static void refreshRoutes(Ctx& c);
    static void updateMapState(Ctx& c);                            // AI6MapState
    static std::vector<BwOrder> think(Ctx& c, const BwMind& mind, const std::vector<int32_t>& side);
    // BwAI.cpp (AIBase, AI6 modes / custom)
    static void ai6(Ctx& c);
    static void ai6Worker(Ctx& c);                                 // deferred sends (every tick)
    static void checkDefeat(Ctx& c);
    static void actionDetector(Ctx& c);
    static Real calcTimeout(Ctx& c);
    // BwAIBots.cpp
    static void ashley(Ctx& c);
    static void bishop(Ctx& c);
    // BwAISkills.cpp
    static void initCasters(Ctx& c);
    static void skills(Ctx& c);
    static void prepareToSend(Ctx& c, int from, int to);
    // BwAIScript.cpp
    static BwMode mode(Ctx& c);
    static bool givesUp(Ctx& c, const BwDefeat& d);               // all its checks hold
    static void testAttack(Ctx& c);                                // AI6Map11001 events
    static void initDebut(Ctx& c);
    static bool debut(Ctx& c);                                     // true: the debut played this tick
    static void triggers(Ctx& c);
    static void resetBot(Ctx& c);                                  // AIBase.Reset
};

} // namespace nemi::game
