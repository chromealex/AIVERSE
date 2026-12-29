#pragma once
#include "engine/mechanics/Namespace.h"
// Battle deck: the loadout a player picked before the match (units per deck slot, their levels, unlock flags,
// initial perks) as it arrives in the match start payload, plus the deck rules that limit it (slot count,
// copies per unit, cost budget, hero slot, recruit choice count by tech level). Validation is pure; the
// in-match progression policy (Perks.h) consumes a validated deck. Integer data only, no RNG.
#include "engine/fledge/Perks.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kDeckMaxSlots=64,kDeckMaxPerks=64,kDeckMaxRules=32;
inline constexpr int64_t kDeckMaxLevel=1000,kDeckMaxCost=1000000000;

// Immutable unit catalog entry: cost counts against the deck budget; perks are granted once at match start
// to every slot holding the unit (initial occurrences, never re-added on respawn).
struct DeckUnitDef {int64_t id=0,cost=0;bool hero=false;std::vector<int64_t> perks{};};
// Recruit offers show `count` alternatives once the player's tech level reaches minTech (highest match wins).
struct DeckChoiceRule {int64_t minTech=0;uint32_t count=3;};
struct DeckRules {
    uint32_t maxSlots=8,maxSameUnit=0;   // 0 = unlimited copies
    int64_t budget=0;                    // 0 = no cost limit
    bool heroSlot0=true;                 // slot 0 must hold a hero unit, other slots must not
    std::vector<DeckChoiceRule> choices; // sorted by minTech, unique
};
// One deck slot from the payload. A slot is recruitable when opened && inTeam (profile blueprint opened and
// placed in the team); locked slots stay in the deck so slot indices remain stable.
struct DeckSlot {int32_t slot=0;int64_t unit=0;uint32_t level=1;bool opened=true,inTeam=true;std::vector<int64_t> perks{};};
inline bool unlocked(const DeckSlot& s){return s.opened&&s.inTeam;}
// Match start payload for one player. choiceCount 0 derives it from the rules; enforceUnlocks=false
// (sandbox, AI catalogs) treats every slot as recruitable.
struct BattleDeck {int64_t player=0,techLevel=0;uint32_t choiceCount=0;bool enforceUnlocks=true;std::vector<DeckSlot> slots{};};

// Rows of whole numbers as perks.fdg takes them.
namespace deckDetail {
enum Section {Stats,Perks,Effects,Units,Choices,Variants,Levels,Kills,Rules,Sections};
struct Book {
    std::vector<int64_t> &words,&rows; // rows: of the section that is being written
    explicit Book(fledge::PerkRoom& room):words(room.row()),rows(room.row()){words.resize(2*Sections);}
    // Where a list begins and how long it is.
    void list(const std::vector<int64_t>& ids,std::vector<int64_t>& entry){
        entry.push_back(int64_t(words.size()));entry.push_back(int64_t(ids.size()));words.insert(words.end(),ids.begin(),ids.end());
    }
    void section(Section which,std::span<const int64_t> entries,std::size_t size){
        words[2*which]=int64_t(words.size());words[2*which+1]=int64_t(entries.size()/size);words.insert(words.end(),entries.begin(),entries.end());
    }
    void units(const std::map<int64_t,DeckUnitDef>& units){
        rows.clear();
        for(const auto& [id,u]:units){rows.insert(rows.end(),{id,u.id,u.cost,int64_t(u.hero)});list(u.perks,rows);}
        section(Units,rows,6);
    }
};
inline std::vector<int64_t> choices(const DeckRules& r){
    std::vector<int64_t> out;for(const auto& c:r.choices){out.push_back(c.minTech);out.push_back(c.count);}return out;
}
// The deck part of what a player has.
inline fledge::PerkHand hand(fledge::PerkRoom& room,const BattleDeck& d){
    fledge::PerkHand h(room);h.player={d.player,d.techLevel,int64_t(d.choiceCount),int64_t(d.enforceUnlocks),0,0,0,0,0,0,0,1};h.deck=int32_t(d.slots.size());
    std::size_t lists=0;for(const auto& s:d.slots)lists+=s.perks.size();
    h.slots.resize(7*d.slots.size()+lists);auto* w=h.slots.data();std::size_t at=7*d.slots.size();
    for(const auto& s:d.slots){
        w[0]=s.slot;w[1]=s.unit;w[2]=s.level;w[3]=s.opened;w[4]=s.inTeam;w[5]=int64_t(at);w[6]=int64_t(s.perks.size());w+=7;
        std::copy(s.perks.begin(),s.perks.end(),h.slots.begin()+std::ptrdiff_t(at));at+=s.perks.size();
    }
    return h;
}
}

inline std::string deckRulesError(const DeckRules& r){return fledge::deckRulesWrong(r.maxSlots,r.maxSameUnit,r.budget,deckDetail::choices(r));}
inline std::string deckUnitError(const DeckUnitDef& u){return fledge::deckUnitWrong(u.id,u.cost,u.perks);}
// Empty when the deck satisfies the rules; otherwise the first problem. knownPerk filters perk ids.
template<class KnownPerk>
std::string battleDeckError(const std::map<int64_t,DeckUnitDef>& units,const DeckRules& rules,const BattleDeck& d,KnownPerk knownPerk){
    fledge::PerkRoom room;deckDetail::Book book(room);book.units(units);book.section(deckDetail::Rules,std::array<int64_t,4>{int64_t(rules.maxSlots),int64_t(rules.maxSameUnit),rules.budget,int64_t(rules.heroSlot0)},4);
    return fledge::deckWrong(book.words,deckDetail::hand(room,d),&knownPerk,[](void* known,int64_t id){return bool((*static_cast<KnownPerk*>(known))(id));});
}
// Recruit alternatives offered per level up: payload override, else the highest rule reached, else fallback.
inline uint32_t deckChoiceCount(const DeckRules& r,const BattleDeck& d,uint32_t fallback){
    return uint32_t(fledge::deckChoices(d.choiceCount,d.techLevel,deckDetail::choices(r),fallback));
}
inline bool recruitable(const BattleDeck& d,const DeckSlot& s){return !d.enforceUnlocks||unlocked(s);}
inline int64_t deckCost(const std::map<int64_t,DeckUnitDef>& units,const BattleDeck& d){
    int64_t c=0;for(const auto& s:d.slots)if(auto u=units.find(s.unit);u!=units.end())c+=u->second.cost;return c;
}
}
