#include "aiverselib/systems/Glyph.h"
#include "engine/i18n/Localization.h"
#include "engine/data/Json.h"
#include <iostream>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::lib::systems;

static void check(bool result,const char* why) {
    if(!result)throw std::runtime_error(why);
}
static std::string serialize(GlyphBook book) {
    std::string bytes;
    Archive write(&bytes);
    write(book);
    check(write.ok(),"serialize");
    return bytes;
}

static void scenario(bool cow) {
    constexpr uint32_t unlock=1,knock=2,gate=4,chest=8;
    constexpr GlyphVocabulary words{7,{unlock,knock,gate,chest}};
    constexpr GlyphRule rule{unlock,gate,BuiltinInteraction::ToggleLock};
    World world;
    auto first=world.create(),second=world.create(),door=world.create();
    world.add<GlyphBook>(first,GlyphBook{7,1});
    world.add<GlyphBook>(second,GlyphBook{7,2});
    world.enableCowSnapshots(cow);
    auto notes=[&](Entity e) -> const GlyphBook& {return *world.tryGetConst<GlyphBook>(e);};
    auto speak=[&](Entity e,uint8_t player,GlyphPhrase phrase,bool allowed=true) {
        return glyphCommand(world,e,player,words,phrase,rule,door,kNullEntity,
            [&](Entity source,const Command& c) {
                return allowed && source==e && c.player==player && c.units.size()==1 && c.units[0]==door;
            });
    };
    check(observeGlyph(world,first,words,1,1,unlock|knock) &&
          observeGlyph(world,first,words,2,2,unlock|knock) &&
          observeGlyph(world,first,words,3,3,gate),"view two gestures by a gate");
    auto before=serialize(notes(first));
    check(!speak(first,1,{1,3}) && !speak(first,1,{33,3}) && !speak(first,1,{0,0}) &&
          !shareGlyph(world,first,second,words,1,1,true),"ambiguous word");
    check(!observeGlyph(world,first,words,3,1,unlock) &&
          !observeGlyph(world,first,words,4,1,knock) &&
          !observeGlyph(world,first,words,4,99,gate) &&
          serialize(notes(first))==before,"denial changed book");
    check(observeGlyph(world,second,words,1,3,gate),"independent sighting");
    const auto secondBefore=serialize(notes(second));
    const World checkpoint=world;
    auto replay=[&] {
        check(observeGlyph(world,first,words,4,1,unlock|chest) &&
              observeGlyph(world,first,words,5,2,knock),"distinguish gestures");
        check(notes(first).entries[0].refuted==knock && notes(first).entries[1].possible==knock,
              "hypothesis refutation");
        check(!speak(first,1,{2,3}) && !speak(first,1,{3,1}) && !speak(first,2,{1,3}) &&
              !speak(first,1,{1,3},false) && !speak(second,2,{1,3}),"invalid order, identity or permission");
        check(!shareGlyph(world,first,second,words,2,1,false) &&
              serialize(notes(second))==secondBefore,"unauthorized disclosure");
        const auto cmd=speak(first,1,{1,3});
        check(cmd && cmd->type==game::kCmdLock && !cmd->target.valid(),"gate interaction");
        check(shareGlyph(world,first,second,words,2,1,true) &&
              !shareGlyph(world,first,second,words,2,1,true) &&
              !notes(second).entries[1].possible && speak(second,2,{1,3}),"scoped exchange");
        return serialize(notes(second));
    };
    const auto final=replay();
    world=checkpoint;
    check(replay()==final,"snapshot replay");
    world=checkpoint;
    auto& restored=world.get<GlyphBook>(first);
    restored={};
    Archive read(before);
    read(restored);
    check(read.ok() && !read.remaining() && validGlyphBook(restored,words) && replay()==final,"archive replay");
    auto changed=words;
    ++changed.revision;
    check(!validGlyphBook(notes(second),changed),"revision mismatch");
    for(int i=0;i<3;++i) {
        auto malformed=final;
        if(!i)malformed.pop_back();
        if(i==1)malformed[0]=4;
        if(i==2)malformed[5]=0;
        Archive bad(malformed);
        bad(world.get<GlyphBook>(second));
        check(!bad.ok() && serialize(notes(second))==final,"corruption replaced book");
    }
    i18n::Localization ui;
    ui.addTable("en",Json::parse(R"({"word.gate":"Gate"})"));
    ui.addTable("ru",Json::parse(R"({"word.gate":"Ворота"})"));
    for(const std::string lang:{"en","ru"}) {
        ui.setLanguage(lang);
        check(ui.tr("word.gate")== (lang=="en"?"Gate":"Ворота"),"change language");
        check(speak(second,2,{1,3}) && serialize(notes(second))==final,"label independence");
    }
    world.destroy(door);
    check(world.create().index==door.index && !speak(first,1,{1,3}),"recycled gate");
}
int main() {
    scenario(false);
    scenario(true);
    std::cout<<"PASS GLYPH observations, refutations, scoped sharing, gate command, archive and COW replay\n";
}
