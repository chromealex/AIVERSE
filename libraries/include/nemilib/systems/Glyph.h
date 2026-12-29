#pragma once
#include "EngineMechanics.h"
#include "engine/game/GateLock.h"
#include "engine/fledge/InPlace.h"
#include "engine/mechanics/fledge/Doubles.h"
#include <array>
#include <cstdint>
#include <optional>

namespace nemi::lib::systems {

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

// The rules are in engine/fledge/sign_glyphs.fdg, which reads and writes the entries where they lie.
static_assert(sizeof(GlyphHypothesis)==8);
namespace glyph_detail {
inline std::span<const uint32_t,64> pages(const GlyphBook& book){return fledge::inPlace<const uint32_t,64>(book.entries[0].possible);}
inline std::span<uint32_t,64> pages(GlyphBook& book){return fledge::inPlace<uint32_t,64>(book.entries[0].possible);}
inline fledge::GlyphSaying saying(GlyphPhrase phrase,const GlyphRule& rule){return {phrase.verb,phrase.object,rule.verb,rule.object};}
} // namespace glyph_detail

// GPU-TWIN: exempt — bounded per-command validation and archive control.
inline bool validGlyphBook(const GlyphBook& book,const GlyphVocabulary& vocabulary) {
    return book.player && book.revision && book.revision==vocabulary.revision &&
           fledge::soundGlyphs(glyph_detail::pages(book),vocabulary.meanings,book.lastObservation!=0);
}

// A trusted world event supplies all plausible meanings of the visible action.
// Never accept observations, event IDs or a claimant's notebook from the client.
inline bool observeGlyph(World& world,Entity learner,const GlyphVocabulary& vocabulary,
                         uint64_t event,uint8_t sign,uint32_t context) {
    const auto* book=world.tryGetConst<GlyphBook>(learner);
    if(!book || !validGlyphBook(*book,vocabulary) || event<=book->lastObservation)return false;
    auto next=*book;
    if(!fledge::observeSign(glyph_detail::pages(next),vocabulary.meanings,sign,context))return false;
    next.lastObservation=event;
    world.get<GlyphBook>(learner)=next;
    return true;
}

// Authorization (including proximity and recipient consent) belongs to the host.
inline bool shareGlyph(World& world,Entity source,Entity recipient,const GlyphVocabulary& vocabulary,
                       uint64_t event,uint8_t sign,bool authorized) {
    const auto* book=world.tryGetConst<GlyphBook>(source);
    if(!authorized || source==recipient || !book || !validGlyphBook(*book,vocabulary))return false;
    const auto meaning=fledge::signMeaning(glyph_detail::pages(*book),sign);
    return meaning && observeGlyph(world,recipient,vocabulary,event,sign,meaning);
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
       !fledge::readsGlyphs(glyph_detail::pages(*book),glyph_detail::saying(phrase,rule)))return {};
    if(rule.lockMode>2 || (rule.lockMode && rule.action!=BuiltinInteraction::ToggleLock))return {};
    auto command=interactionCommand(rule.action,player,actor,target);
    if(command && rule.action==BuiltinInteraction::ToggleLock)command->param=rule.lockMode;
    if(!command || !authorize(learner,*command))return {};
    return command;
}

// Host-ordered command identity on the speaking entity, independent of
// the observation stream on each notebook. Persist alongside the book.
struct GlyphGateCursor { uint64_t lastEvent=0; };
inline void io(Archive& ar,GlyphGateCursor& cursor){ar(cursor.lastEvent);}

inline SystemAccess glyphGateAccess() {
    return SystemAccess{}.read<Owner,game::Unit,game::Footprint>()
        .write<GlyphGateCursor,GlyphBook,game::BridgeLaid>().hasOrderedEffects();
}

namespace glyph_detail {
template<class Grid>
bool commitGate(World& w,Grid& grid,std::span<const game::UnitType> types,
                Entity speaker,uint64_t event,const Command& cmd) {
    const auto* cursor=w.tryGetConst<GlyphGateCursor>(speaker);
    const auto* owner=w.tryGetConst<Owner>(speaker);
    if(!cursor || event<=cursor->lastEvent || !owner || !cmd.player || cmd.player!=owner->player ||
       cmd.type!=game::kCmdLock || cmd.units.size()!=1 || (cmd.param!=1 && cmd.param!=2))return false;
    const auto gate=cmd.units.front();
    const auto* bridge=w.tryGetConst<game::BridgeLaid>(gate);
    if(!bridge || bridge->laid==(cmd.param==2))return false;
    game::applyGateLockCommand(w,grid,types,cmd);
    if(w.get<game::BridgeLaid>(gate).laid!=(cmd.param==2))return false;
    w.get<GlyphGateCursor>(speaker).lastEvent=event;
    return true;
}
} // namespace glyph_detail

// Trusted resident script. Event numbers are globally increasing across
// speakers. A hidden or failed action never teaches a sign. The observer
// list is host-selected. Each notebook learns the phrase atomically.
template<class Grid,class Allow,class Visible>
[[nodiscard]] bool demonstrateGlyphGate(World& w,Grid& grid,std::span<const game::UnitType> types,
        Entity resident,Entity gate,uint64_t event,const GlyphVocabulary& words,GlyphPhrase phrase,
        GlyphRule rule,std::span<const Entity> observers,Allow allow,Visible visible) {
    const auto* owner=w.tryGetConst<Owner>(resident);
    if(!owner || !w.alive(gate) || !words.revision || rule.action!=BuiltinInteraction::ToggleLock ||
       !fledge::glyphsSay(words.meanings,glyph_detail::saying(phrase,rule)) || (rule.lockMode!=1 && rule.lockMode!=2))return false;
    auto cmd=interactionCommand(rule.action,owner->player,gate,kNullEntity);
    if(!cmd)return false;
    cmd->param=rule.lockMode;
    if(!allow(resident,*cmd))return false;
    // Freeze visibility while the old gate footprint is still in effect.
    // Opening the gate must not reveal a gesture through a closed wall.
    std::vector<Entity> present;
    for(Entity learner:observers)
        if(w.alive(learner) && visible(learner,resident,gate))present.push_back(learner);
    if(!glyph_detail::commitGate(w,grid,types,resident,event,*cmd))return false;
    for(Entity learner:present) {
        const auto* book=w.tryGetConst<GlyphBook>(learner);
        const auto* viewer=w.tryGetConst<Owner>(learner);
        if(!book || !viewer || viewer->player!=book->player || event<=book->lastObservation ||
           !validGlyphBook(*book,words))continue;
        auto next=*book;
        fledge::learnSign(glyph_detail::pages(next),phrase.verb,rule.verb);
        fledge::learnSign(glyph_detail::pages(next),phrase.object,rule.object);
        next.lastObservation=event;
        w.get<GlyphBook>(learner)=next;
    }
    return true;
}

// Re-resolve the learned phrase, authenticated seat and authorization at
// execution. Only explicit lock/unlock modes are accepted here.
template<class Grid,class Allow>
[[nodiscard]] bool executeGlyphGate(World& w,Grid& grid,std::span<const game::UnitType> types,
        Entity learner,uint8_t player,Entity gate,uint64_t event,const GlyphVocabulary& words,
        GlyphPhrase phrase,GlyphRule rule,Allow allow) {
    if(rule.action!=BuiltinInteraction::ToggleLock || !rule.lockMode)return false;
    auto cmd=glyphCommand(w,learner,player,words,phrase,rule,gate,kNullEntity,allow);
    return cmd && glyph_detail::commitGate(w,grid,types,learner,event,*cmd);
}

// Check validGlyphBook against the bound revision before installing a loaded book.
inline void io(Archive& a,GlyphBook& book) {
    uint8_t version=1;
    auto next=a.writing()?book:GlyphBook{};
    a(version,next.revision,next.player,next.lastObservation);
    if(!a.ok() || version!=1 || !next.revision || !next.player){a.fail();return;}
    for(auto& h:next.entries)a(h.possible,h.refuted);
    if(!a.ok() || !fledge::soundSavedGlyphs(glyph_detail::pages(next),next.lastObservation!=0)){a.fail();return;}
    if(!a.writing())book=next;
}

} // namespace nemi::lib::systems
