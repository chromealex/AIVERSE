// Production RegionOwners::reconcile and the surrounding mutation observer.
#include "engine/mechanics/world/RegionOwners.h"
#include <iostream>
using namespace nemi;
using namespace nemi::world;
using Ledger=RegionEntityLedger;
static void check(bool b){if(!b)throw std::runtime_error("invalid reference");}
static void show(Ledger& b){
    std::string bytes;
    Archive a(&bytes);
    io(a,b);check(a.ok());
    std::cout << b.lastRevision() << ' ' << bytes.size() << ' ' << fnv1a64(bytes,kFnv64Offset) << '\n';
}
static void trace(const std::vector<Ledger::Mutation>& log){
    for(auto& [id,r]:log)std::cout << id << '/' << r.revision << '/' << r.owner.x << '/' << int(r.live) << ' ';
    std::cout << '\n';
}
static RegionOwners scene(bool audit){
    RegionOwners r;
    r.things={{44,0,1,3,{4,0,0},0},{22,2,2,0,{},0},{11,1,1,0,{8,0,0},0}};
    r.cars={{11,15,0,{8,0,0},0,2,1}};
    r.members={22,11};
    r.audit=audit;
    return r;
}
int main(){
    Ledger b;
    for(uint64_t i=1;i<=3;++i)check(b.spawn(i,{}));
    Ledger::MutationCapture watch(b);
    show(b);
    try {
        Ledger::Transaction tx(b,true);
        scene(true).reconcile(tx);
        return 2;
    } catch(const std::logic_error& e){std::cout << e.what() << '\n';}
    check(watch.records().empty());
    show(b);
    {
        Ledger::Transaction tx(b,true);
        auto r=scene(false);
        r.reconcile(tx);
        check(tx.transfer(4,{4,0,0},{8,0,0}));
        trace(tx.mutations());
        std::cout << r.ties.size() << ' ' << r.seats.size() << ' ' << r.pendingGroups << '\n';
        tx.commit();
    }
    trace(watch.records());
    show(b);
    {
        Ledger::Transaction tx(b,true);
        RegionOwners changed;
        changed.onlyChanges=true;
        const std::vector<RegionOwners::Pair> ties={{11,1},{22,2},{44,4}};
        changed.hadTies=&ties;
        changed.lost={22};
        changed.things={{44,4,4,0,{-3,0,0},0}};
        changed.reconcile(tx);
        trace(tx.mutations());
    }
    trace(watch.records());
    show(b);
}
