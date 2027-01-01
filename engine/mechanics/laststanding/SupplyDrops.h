#pragma once
#include "engine/mechanics/Namespace.h"
// Supply drops: a schedule of crates announced at seeded points inside a circle (usually the announced
// zone target, so drops pull players inward), falling for `fallTicks`, then Landed. The owner spawns the
// loot of `lootTable` at the landing point (sampling and granting stay with the loot / inventory owner).
#include "engine/mechanics/laststanding/Common.h"
namespace nemi::lib::mechanics {
struct SupplyDropDef{uint32_t firstTick=0,intervalTicks=3600,maxDrops=4,fallTicks=600;Real altitude=300_fx;int64_t lootTable=1;Real edgeMargin=10_fx;};
struct SupplyDrop{uint32_t id=0,announced=0,lands=0;Vec2 point;bool landed=false;bool operator==(const SupplyDrop&)const=default;};
struct SupplyDropState{uint32_t dropped=0,lastTick=0;std::vector<SupplyDrop> falling;LastStandingRng rng;bool initialized=false;bool operator==(const SupplyDropState&)const=default;};
enum class SupplyDropEventKind:uint8_t{Announced,Landed};
struct SupplyDropEvent{SupplyDropEventKind kind{};uint32_t id=0;Vec2 point;uint32_t lands=0;int64_t lootTable=0;bool operator==(const SupplyDropEvent&)const=default;};
using SupplyDropEvents=std::vector<SupplyDropEvent>;
bool valid(const SupplyDropDef& d);
bool valid(const SupplyDropState& s);
inline SupplyDropState beginSupplyDrops(uint64_t seed){SupplyDropState s;s.rng=lastStandingDetail::seeded(seed,0xd209);return s;}
std::optional<SupplyDropEvents> stepSupplyDrops(const SupplyDropDef& d,SupplyDropState& state,const LastStandingCircle& area,uint32_t tick);
// Presentation / hit tests: crate position at `tick` (descends linearly from altitude to the ground height).
Vec3 supplyDropPosition(const SupplyDropDef& d,const SupplyDrop& f,uint32_t tick,Real ground);
}
