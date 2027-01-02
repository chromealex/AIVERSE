// Build with -I pointing at the pre-port engine headers from eace10442d.
#include "engine/strategy/ZoneGraph.h"
#include <cassert>
#include <cstdio>

using namespace nemi::lib::strategy;
static uint32_t state=23;
static uint32_t draw(uint32_t n) {
    state=state*1664525u+1013904223u;
    return (state>>8)%n;
}
static uint64_t sum=14695981039346656037ull;
static void mix(uint64_t v) { sum=(sum^v)*1099511628211ull; }

int main() {
    unsigned statuses[5]{};
    for(unsigned k=0;k<2048;k++) {
        ZoneGraph g;
        const auto n=2+draw(6);
        for(unsigned i=0;i<n;i++) {
            const uint32_t bit=draw(4);
            g.zones.push_back({bit==3 ? 0u : (1u<<(bit==2?31:bit)), i==0||draw(4)==0, draw(5)==0});
        }
        for(unsigned i=0;i<n;i++) for(unsigned j=0;j<n;j++) {
            if(i==j||draw(3)) continue;
            const auto need=draw(5);
            g.doors.push_back({i,j,need>=3 ? 0u : (1u<<(need==2?31:need))});
        }
        auto s=beginZones(g,0,draw(4));
        assert(s);
        for(unsigned i=0;i<8;i++) {
            const auto to=draw(n+1);
            const uint64_t seq=i==7?UINT64_MAX:draw(6);
            bool ok=draw(3)?moveZone(g,*s,to,seq):respawnZone(g,*s,seq);
            mix(ok);mix(s->lastCommand);mix(s->zone);mix(s->checkpoint);mix(s->abilities);
            mix(s->visited.size());
            for(auto z:s->visited)mix(z);
        }
        for(bool respawn:{false,true}) {
            auto result=proveZones(g,*s,respawn,k%7==0?1:100000);
            ++statuses[unsigned(result.status)];
            mix(unsigned(result.status));mix(result.explored);mix(result.path.size());
            for(auto w:result.path) {mix(w.zone);mix(w.abilities);mix(w.checkpoint);}
        }
    }
    std::printf("%016llx",static_cast<unsigned long long>(sum));
    for(auto count:statuses)std::printf(" %u",count);
    std::puts("");
}
