#include "Lab.h"
#include "nemilib/world/SocietyForensics.h"
#include <cmath>

namespace lab {
namespace testimony {
using namespace society;
namespace m=nemi::lib::mechanics;
struct Case {
    Entity clue{},suspect{},viewer{};
    Entity channels[2][3]{};
    int interview[2]{},active=-1;
    int flash=0;
};

void setup(Simulation& sim) {
    sim.setCommandAccess(SystemAccess::named("lab.interview").write<Contact>()
        .writeResource<Case>().hasOrderedEffects().stage("input"));
    auto& w=sim.world();
    auto& file=w.setResource<Case>();
    file.clue=w.create();file.suspect=w.create();file.viewer=w.create();
    w.add<ForensicFile>(file.clue);
    w.add<Person>(file.viewer);
    const auto thief=w.create(),tile=w.create();
    w.add<imprint::Cell>(tile).footprint=90;
    w.add<m::InventoryComponent>(thief).items={{1,1}};
    w.add<m::InventoryComponent>(file.suspect);
    w.setResource<m::InventoryCatalog>().byType.emplace(1,lib::gameplay::ItemType{1,1,1,0});
    // A planted item starts this investigation. Only the server knows
    // who put it there. The canvas receives the investigator's counts.
    if(!imprint::advance(w,sim.tick()) ||
       !transferEvidence(sim,file.clue,{1,sim.tick(),thief,file.suspect,thief,tile,TransferKind::Plant},
            [&](Entity e,const CustodyEvent& incident) {
                return e==file.clue && incident.actor==thief && incident.to==file.suspect?1:0;
            }))return;
    for(int group=0;group<2;++group)for(int i=0;i<3;++i) {
        const auto witness=w.create();
        const Mask topic=Mask{1}<<(3*group+i);
        w.add<Person>(witness,Person{topic});
        const auto kind=group?ClaimKind::Alibi:ClaimKind::Accusation;
        if(!recordClaim(w,file.clue,{topic,1,witness,file.suspect,kind,30,uint32_t(50+i*15)}))return;
        const auto link=w.create();
        w.add<Contact>(link,Contact{witness,file.viewer,1000,false});
        file.channels[group][i]=link;
    }
    society::install(sim,"lab.forensics.knowledge");
    sim.addSystem(SystemAccess::named("lab.forensics.interview").writeResource<Case>()
        .write<Contact>().stage("close"),[](Simulation& current) {
            auto& w=current.world();
            auto& f=*w.resource<Case>();
            if(f.flash)--f.flash;
            if(f.flash==51) {
                // Close every link opened this tick, including two rapid
                // interviews submitted before the same simulation barrier.
                for(const auto& group:f.channels)for(Entity link:group)
                    if(auto* contact=w.tryGet<Contact>(link))contact->enabled=false;
            }
        });
}

void act(Simulation& sim,int action) {
    if(action<0 || action>1)return;
    auto& w=sim.world();
    auto& f=*w.resource<Case>();
    int index=f.interview[action]%3;
    auto* contact=w.tryGet<Contact>(f.channels[action][index]);
    if(!contact)return;
    contact->enabled=true;
    f.interview[action]=index+1;
    f.active=action;f.flash=52;
}

Investigation counts(const World& world,const Case& f) {
    return investigate(world,f.clue,f.viewer,f.suspect,1).value_or(Investigation{});
}

std::string status(const World& world,bool ru) {
    const auto& f=*world.resourceConst<Case>();
    if(f.active<0)return ru?"Улика найдена. Версия не проверена.":"Clue found. No testimony yet.";
    auto assessment=counts(world,f);
    return std::string(f.active?(ru?"Алиби ":"Alibi "):(ru?"Свидетель ":"Witness "))+
        std::to_string(f.interview[f.active])+(ru?"   /   Вес обвинения ":"   /   Case strength ")+
        std::to_string(assessment.supportPermille()/10)+"%";
}

void draw(const World& world,Set& s) {
    const auto& f=*world.resourceConst<Case>();
    const auto file=counts(world,f);
    s.add(nemi_demos_lab_forensics(float(s.seconds),float(file.supportPermille())*.001f,int(file.accusations),int(file.contradictions),
        f.interview[0],f.interview[1],f.flash?f.active:-1));
}
} // namespace testimony
const Exhibit forensics{"forensics",{"Проверка улик","Weighing evidence"},
    {"Сопоставьте показания с алиби. Повторный опрос того же свидетеля не усилит обвинение.",
     "Compare testimony with alibis. Interviewing the same witness twice adds no weight."},
    {"Опросить свидетеля","Ask witness"},{"Проверить алиби","Check alibi"},
    testimony::setup,testimony::act,testimony::status,testimony::draw};
} // namespace lab
