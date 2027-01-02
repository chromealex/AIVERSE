// Reference for region_mutations_test.fdg. Use the production ledger.
#include "engine/mechanics/world/RegionEntityLedger.h"
#include <iostream>
#include <stdexcept>
#include <string>

using namespace nemi;
using namespace nemi::world;
using Ledger=RegionEntityLedger;
static void check(bool b){if(!b)throw std::runtime_error("invalid reference");}
static std::string bytes(Ledger& b) {
    std::string data;
    Archive a(&data); io(a,b);
    check(a.ok());
    std::cout << b.lastRevision() << ' ' << data.size() << ' ' << fnv1a64(data,kFnv64Offset) << '\n';
    return data;
}
static void trace(const std::vector<Ledger::Mutation>& rows){
    for(auto& [id,r]:rows)std::cout << id << '/' << r.revision << '/' << r.owner.x << '/' << int(r.live) << ' ';
    std::cout << '\n';
}
int main(){
    Ledger b;
    Cell x{1,2,-3},y{4,5,-6},z{7,8,-9};
    Ledger::MutationCapture watch(b);
    check(b.spawn(30,x)&&b.spawn(10,y)&&b.spawn(20,x));
    auto original=bytes(b);
    std::pair<RegionEntityId,Cell> group[]={{30,x},{10,y}};
    {
        Ledger::Transaction tx(b,true);
        check(tx.transferGroup(group,z)&&tx.despawn(20,x)&&tx.spawn(40,z));
        check(tx.transfer(10,z,x)&&tx.transfer(10,x,y));
        trace(tx.mutations());
        check(!b.compactRetired(6));
    }
    check(original==bytes(b)&&watch.records().size()==3);
    {
        Ledger::Transaction tx(b,true);
        check(tx.transferGroup(group,z)&&tx.despawn(20,x)&&tx.transfer(10,z,x));
        tx.commit();
    }
    trace(watch.records());
    check(watch.ok()&&b.compactRetired(6)==0);
    watch.stop();
    auto current=bytes(b);
    auto page=b.pageSince(0,2);
    trace(page.changes);
    std::cout << page.nextRevision << ' ' << page.more << '\n';
    RegionChangeCursor cursor;
    check(!cursor.consume(b,3,[](auto id,auto){return id!=20;}));
    std::cout << cursor.lastRevision() << '\n';
    check(cursor.consume(b,2,[](auto,auto){return true;}));
    check(b.compactRetired(8)==0&&b.compactRetired(6)==1);
    check(b.isRetired(15)&&!b.isRetired(10)&&!b.spawn(15,x));
    check(b.pageSince(5,1).resetRequired&&b.pageSince(8,1).resetRequired);
    check(b.nextIdentity()==31);
    auto final=bytes(b);
    for(size_t n=0;n<current.size();++n) {
        auto cut=current.substr(0,n);
        Archive a(cut);io(a,b);check(!a.ok());
    }
    check(final==bytes(b));
    Ledger loaded=b;
    auto legacy=current;
    legacy[0]=1;
    legacy.erase(12,16); // v1 has neither retired floor nor history floor
    Archive old(legacy);io(old,loaded);
    check(old.ok()&&loaded.historyFloor()==0&&loaded.retiredFloor()==0&&current==bytes(loaded));
    auto duplicate=current;
    duplicate.replace(32+29,8,current,32,8);
    Archive bad(duplicate);io(bad,b);
    check(!bad.ok()&&final==bytes(b));
    Ledger::MutationCapture small(b,1);
    Ledger::MutationCapture nested(b);
    check(!nested.ok()&&b.spawn(50,z)&&b.despawn(50,z));
    check(!small.ok()&&small.records().size()==1);
    trace(small.records());
}
