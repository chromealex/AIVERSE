#pragma once
#include "EngineMechanics.h"
#include <array>
#include <bit>
#include <cstdint>
#include <optional>

namespace aiverse::lib::systems {

// The host authors one immutable vocabulary per revision. Sign IDs are 1..32.
// A meaning is a single bit, independent of any localized labels.
struct GlyphVocabulary {
    uint32_t revision=0;
    std::array<uint32_t,32> meanings{};
};
struct GlyphHypothesis {
    uint32_t possible=0,refuted=0;
};
struct GlyphBook {
    uint32_t revision=0;
    uint8_t player=0;
    uint64_t lastObservation=0;
    std::array<GlyphHypothesis,32> entries{};
};
struct GlyphPhrase {
    uint8_t verb=0,object=0;
};
struct GlyphRule {
    uint32_t verb=0,object=0;
    BuiltinInteraction action=BuiltinInteraction::ToggleLock;
    uint8_t lockMode=0; // authored kCmdLock parameter: 0 toggle, 1 lock, 2 unlock
};

// GPU-TWIN: exempt — bounded per-command validation and archive control.
inline bool validGlyphBook(const GlyphBook& book,const GlyphVocabulary& vocabulary) {
    if(!book.player || !book.revision || book.revision!=vocabulary.revision)return false;
    bool seen=false;
    for(size_t i=0;i<book.entries.size();++i) {
        const auto meaning=vocabulary.meanings[i];
        const auto h=book.entries[i];
        if(meaning && !std::has_single_bit(meaning))return false;
        if(!h.possible && !h.refuted)continue;
        if(!(h.possible&meaning) || (h.possible&h.refuted))return false;
        seen=true;
    }
    return seen==(book.lastObservation!=0);
}

// A trusted world event supplies all plausible meanings of the visible action.
// Never accept observations, event IDs or a claimant's notebook from the client.
inline bool observeGlyph(World& world,Entity learner,const GlyphVocabulary& vocabulary,
                         uint64_t event,uint8_t sign,uint32_t context) {
    const auto* book=world.tryGetConst<GlyphBook>(learner);
    if(!book || !validGlyphBook(*book,vocabulary) || event<=book->lastObservation ||
       !sign || sign>book->entries.size() || !(vocabulary.meanings[sign-1]&context))return false;
    auto& next=world.get<GlyphBook>(learner);
    auto& h=next.entries[sign-1];
    if(!h.possible)h.possible=context;
    h.refuted|=h.possible&~context;
    h.possible&=context;
    next.lastObservation=event;
    return true;
}

// Authorization (including proximity and recipient consent) belongs to the host.
inline bool shareGlyph(World& world,Entity source,Entity recipient,const GlyphVocabulary& vocabulary,
                       uint64_t event,uint8_t sign,bool authorized) {
    const auto* book=world.tryGetConst<GlyphBook>(source);
    if(!authorized || source==recipient || !book || !validGlyphBook(*book,vocabulary) ||
       !sign || sign>book->entries.size())return false;
    const auto possible=book->entries[sign-1].possible;
    return std::has_single_bit(possible) &&
           observeGlyph(world,recipient,vocabulary,event,sign,possible);
}

// Resolve only a host-selected rule. All failures look the same and leave the
// book untouched. The host checks target permissions again at execution.
template<class Authorize>
std::optional<Command> glyphCommand(const World& world,Entity learner,uint8_t player,
                                    const GlyphVocabulary& vocabulary,GlyphPhrase phrase,
                                    GlyphRule rule,Entity actor,Entity target,Authorize authorize) {
    const auto* book=world.tryGetConst<GlyphBook>(learner);
    if(!book || book->player!=player || !validGlyphBook(*book,vocabulary) ||
       !world.alive(actor) || (target.valid() && !world.alive(target)) ||
       !std::has_single_bit(rule.verb) || !std::has_single_bit(rule.object) ||
       rule.verb==rule.object)return {};
    auto known=[&](uint8_t sign,uint32_t meaning) {
        return sign && sign<=book->entries.size() && book->entries[sign-1].possible==meaning;
    };
    if(!known(phrase.verb,rule.verb) || !known(phrase.object,rule.object))return {};
    if(rule.lockMode>2 || (rule.lockMode && rule.action!=BuiltinInteraction::ToggleLock))return {};
    auto command=interactionCommand(rule.action,player,actor,target);
    if(command && rule.action==BuiltinInteraction::ToggleLock)command->param=rule.lockMode;
    if(!command || !authorize(learner,*command))return {};
    return command;
}

// Check validGlyphBook against the bound revision before installing a loaded book.
inline void io(Archive& a,GlyphBook& book) {
    uint8_t version=1;
    auto next=a.writing()?book:GlyphBook{};
    a(version,next.revision,next.player,next.lastObservation);
    if(!a.ok() || version!=1 || !next.revision || !next.player){a.fail();return;}
    bool seen=false;
    for(auto& h:next.entries) {
        a(h.possible,h.refuted);
        if(!a.ok() || (!h.possible && h.refuted) || (h.possible&h.refuted)){a.fail();return;}
        seen|=h.possible!=0;
    }
    if(seen!=(next.lastObservation!=0)){a.fail();return;}
    if(!a.writing())book=next;
}

} // namespace aiverse::lib::systems
