#include "Lab.h"
#include "nemilib/systems/OathInventory.h"
#include <cmath>

namespace lab {
namespace arrow_ward {
using namespace nemi::lib::systems;
namespace m=nemi::lib::mechanics;
namespace gp=nemi::lib::gameplay;
struct ArcherRange {
    Entity hero{},archer{};
    uint64_t request=0;
    uint32_t defended=0,hits=0;
    int flight=0,burst=0;
    bool stopped=false;
};

constexpr OathRule unarmed{1,1,UINT32_MAX/2,{},1,0,2,9};
bool protectedNow(const World& world,Entity hero) {
    return (oathRewardTags(*world.tryGetConst<OathState>(hero))&2)!=0;
}

void setup(Simulation& s) {
    s.setCommandAccess(oathEquipAccess().write<OathState,m::InventoryComponent,m::InventoryEquipment>()
        .readResource<m::InventoryCatalog>().writeResource<ArcherRange>().stage("input"));
    auto& w=s.world();
    auto& r=w.setResource<ArcherRange>();
    r.hero=w.create(); r.archer=w.create();
    w.add<OathUses>(r.hero); w.add<OathEquipCursor>(r.hero);
    (void)acceptOath(w.add<OathState>(r.hero),unarmed,s.tick(),0,0);
    w.add<m::InventoryEquipment>(r.hero);
    w.add<m::InventoryComponent>(r.hero).items={{1,1}};
    w.setResource<m::InventoryCatalog>().byType.emplace(1,gp::ItemType{1,1,0,1});
    w.setResource<m::InventoryCommandQueue>();
    w.setResource<m::InventoryResultQueue>();
    m::addInventoryTransactionSystem(s,"lab.oath.inventory");
    s.addSystem(SystemAccess::named("lab.oath.settle").include(oathSettlementAccess())
        .writeResource<ArcherRange>().stage("settle"),[](Simulation& sim) {
            auto& w=sim.world();
            auto& r=*w.resource<ArcherRange>();
            if(r.flight)--r.flight;
            if(r.burst)--r.burst;
            (void)settleOathUses(w,r.hero,sim.tick(),[&](Entity,const OathTermination& end) {
                if(end.consequence==unarmed.breachEffect)r.burst=40;
            });
        });
}

void act(Simulation& sim,int action) {
    auto& w=sim.world();
    auto& r=*w.resource<ArcherRange>();
    if(action==0) {
        r.stopped=protectedNow(w,r.hero);
        if(r.stopped)++r.defended; else ++r.hits;
        r.flight=54;
    } else if(action==1) {
        auto& gear=w.get<m::InventoryEquipment>(r.hero);
        if(gear.slots.empty()) {
            (void)queueOathEquip(w,r.hero,sim.tick(),++r.request,1,0,
                [&](Entity actor,int64_t item,uint32_t slot)->std::optional<OathEquipTerms>{
                    if(actor!=r.hero || item!=1 || slot!=0)return {};
                    return OathEquipTerms{1,false};
                });
        } else {
            auto& bag=w.get<m::InventoryComponent>(r.hero);
            const auto& catalog=w.resourceConst<m::InventoryCatalog>()->byType;
            auto lookup=[&](int64_t type)->std::optional<gp::ItemType>{
                auto it=catalog.find(type);
                return it==catalog.end()?std::nullopt:std::optional<gp::ItemType>{it->second};
            };
            if(gp::unequipItem(bag.items,gear.slots,bag.config,0,lookup)) {
                (void)acceptOath(w.get<OathState>(r.hero),unarmed,sim.tick(),0,0);
                r.burst=0;
            }
        }
        r.flight=0;
    }
}

std::string status(const World& w,bool ru) {
    const auto& r=*w.resourceConst<ArcherRange>();
    bool ward=protectedNow(w,r.hero);
    return std::string(ward?(ru?"Под защитой":"Protected"):(ru?"Клятва нарушена":"Oath broken"))+
        (ru?"   Отбито ":"   Blocked ")+std::to_string(r.defended)+(ru?"   Попало ":"   Hits ")+std::to_string(r.hits);
}

void draw(const World& w,Set& s) {
    const auto& r=*w.resourceConst<ArcherRange>();
    s.add(nemi_demos_lab_oath(float(s.seconds),protectedNow(w,r.hero),!w.tryGetConst<m::InventoryEquipment>(r.hero)->slots.empty(),
        r.stopped,int(r.flight),int(r.burst)));
}
} // namespace arrow_ward
const Exhibit oath{"oath",{"Клятва безоружного","Unarmed oath"},
    {"Клятва отражает стрелы. Возьмите меч, затем уберите его, чтобы возобновить клятву.",
     "The oath blocks arrows. Draw your sword to break it, then sheathe it to renew the oath."},
    {"Выпустить стрелу","Shoot arrow"},{"Взять / убрать меч","Draw / sheathe sword"},
    arrow_ward::setup,arrow_ward::act,arrow_ward::status,arrow_ward::draw};
} // namespace lab
