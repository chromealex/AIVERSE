// Build with the flags and libraries of nemi_headless.
#include "engine/net/replica/ReplicaPrefab.h"
#include <chrono>
#include <cstdio>

int main() {
    using namespace nemi::net::replica;
    auto parts = readPrefabs(nemi::Json::parse(R"({"prefabs":[{"id":"P-2","parts":[{"model":"a/b","rotation":[1,2,-3,4]},{"parent":0,"sprite":"a/c"}]}],"replication":[{"visual":"prefab","prefab":"P-2"}]})"));
    for (float v : parts.at("P-2")[0].rotation) std::printf("%08x ", std::bit_cast<uint32_t>(v));
    std::puts("");
    ReplicaPlayback p{"P-2", {"run",0xffffffffu,1.25f,true}, {std::string("a\0b",3),2,8,false}};
    auto raw=p.encode();
    for (unsigned char c : raw) std::printf("%u,", c);
    std::puts("");
    std::printf("sample %g %g %g\n",p.clip.elapsed(4294967295.5,0.25),p.clip.time(3.5,1.5f),p.previous.time(3.5,1.5f));
    size_t accepted=0;
    uint32_t mask=0;
    for (size_t i=0;i<raw.size();++i) for (int c=0;c<256;++c) {
        auto changed=raw;
        changed[i]=char(c);
        bool valid=ReplicaPlayback::decode(changed).has_value();
        accepted+=valid;
        mask=mask*16777619u+valid;
    }
    std::printf("accepted %zu mask %u\n",accepted,mask);
    auto start=std::chrono::steady_clock::now();
    uint64_t sum=0;
    for (int i=0;i<10000;++i) {
        p.clip.tick=i;
        auto found=ReplicaPlayback::decode(p.encode());
        if (!found) return 1;
        sum+=found->clip.tick;
    }
    std::printf("sum %llu ns %lld\n",(unsigned long long)sum,
        (long long)std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count());
}
