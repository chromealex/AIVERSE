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
    struct Rows;                     // what of it goes to the Fledge code
    std::unique_ptr<Rows> rows_;
    Rows& rows();
    uint8_t me() const { return ai.player_; }
    // ---- relations and routes (AIBase / AI6Shared)
    bool neutral(uint8_t p) const { return p == 0; }
    bool ally(uint8_t a, uint8_t b);                               // InAlliance
    bool enemy(uint8_t a, uint8_t b) { return !ally(a, b) && !neutral(a) && !neutral(b); }
    Real dist(int i, int j);                                      // route AI length, < 0: no route
    bool route(int i, int j);                                     // an open route now (RoutesModule.FindUnlocked)
    bool screen(int i) { return i >= 0 && size_t(i) < world().pts.size() && world().pts[size_t(i)].onScreen; }   // IsPointInsideScreen
    Real px(int pixels) const { return Real::fromInt(pixels) / cfg.pxPerCell; }
    int towerKillsOnRoute(int from, int to, int count, uint8_t owner, std::vector<std::pair<int, int>>* byTower = nullptr);
    int countRole(int player, BwRole r);                           // player < 0: everyone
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
bool bwCompare(BwCmp c, Real a, Real b);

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
    static int needCount(Ctx& c, int source, int target);          // AIBase.GetNeedCount
    // BwAISkills.cpp
    static void initCasters(Ctx& c);
    static void skills(Ctx& c);
    static void prepareToSend(Ctx& c, int from, int to, int count);
    // BwAIScript.cpp
    static void initDebut(Ctx& c);
    static bool debut(Ctx& c);                                     // true: the debut played this tick
    static void triggers(Ctx& c);
    static void resetBot(Ctx& c);                                  // AIBase.Reset
};

} // namespace nemi::game
