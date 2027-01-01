// Reference for tests/fledge/modules/region_cold_test.fdg.
#include "engine/mechanics/world/RegionColdStore.h"
#include <iostream>

using namespace nemi;
using namespace nemi::world;
static std::string fixture(int fault=0) {
    std::string out;
    Archive w(&out);
    uint32_t version=1, count=2;
    w(version,count);
    for(uint64_t id:{42,7}) {
        uint64_t key=fault==1?42:id;
        int32_t x=-int32_t(id), y=1, z=-2;
        uint64_t rev=fault==2?0:UINT64_MAX-id;
        uint32_t parts=id==42?2:1;
        if(fault==3) parts=0;
        w(key,x,y,z,rev,parts);
        for(unsigned i=0;i<parts;++i) {
            std::string name=i==0||fault==4?"z_engine":"a_brain";
            if(fault==5) name.assign(129,'x');
            uint32_t v=fault==6?0:(i==0?UINT32_MAX:1);
            std::string payload=i==0?std::string("\xFF\0x",3):"";
            w(name,v,payload);
        }
    }
    return out;
}
static std::string encode(RegionColdStore& store) {
    std::string bytes;
    Archive out(&bytes);
    io(out,store);
    if(!out.ok()) throw std::runtime_error("encode");
    return bytes;
}
int main() {
    RegionColdStore store;
    const auto source=fixture();
    Archive in(source);
    io(in,store);
    if(!in.ok()||in.remaining()||!store.find(7)||!store.find(42)||store.find(8)) return 1;
    const auto canonical=encode(store);
    auto reject=[&](const std::string& bad) {
        Archive input(bad);
        io(input,store);
        if(input.ok()||encode(store)!=canonical) throw std::runtime_error("partial update");
    };
    for(size_t n=0;n<source.size();++n) reject(source.substr(0,n));
    for(int i=1;i<=6;++i) reject(fixture(i));
    std::cout << store.size() << ' ' << source.size() << ' ' << fnv1a64(source,kFnv64Offset)
              << ' ' << fnv1a64(canonical,kFnv64Offset) << '\n';
}
