// Public engine/mechanics/Traffic.h adapter, linked with nemi_fledge.
#include "engine/mechanics/Traffic.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi;
using namespace nemi::lib::mechanics;

static uint64_t sum = 14695981039346656037ull;
static void word(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
static void number(Real x) { word(x.bits()); }
static void point(Vec2 p) { number(p.x); number(p.y); }
static Vec2 xy(int x,int y) { return {Real::fromInt(x),Real::fromInt(y)}; }
static void coords(const std::vector<Vec2>& path) {
    word(path.size());
    for (auto v:path) point(v);
}
static void cells(const std::vector<int32_t>& path) {
    word(path.size());
    for (auto v:path) word(v);
}

int main() {
    std::vector<uint8_t> road(21*21);
    for (int i=0;i<441;++i) road[i]=(i%21>=9 && i%21<=11) || (i/21>=9 && i/21<=11);
    if (!buildTrafficNet(21,22,road,{}).pieceAt.empty()) std::abort();
    auto n=buildTrafficNet(21,21,road,{});
    cells(n.pieceAt); cells(n.junctionAt);
    for (const auto& j:n.junctions) {
        word(j.arms()); point(j.centre()); word(j.signal);
        for (auto a:j.piece) word(a);
    }
    TrafficPiece bend;
    bend.line={xy(0,0),xy(3,4),xy(3,10)}; bend.at={0_fx,5_fx,11_fx}; bend.len=11_fx;
    bend.laneW=Real::fromRatio(3,2); bend.median=1_fx; bend.dirLanes={2,1}; bend.side={2,0};
    n.pieces.push_back(bend);
    for (bool left:{false,true}) {
        n.cfg.leftHand=left;
        for (const auto& p:n.pieces) {
            number(trafficPieceLength(p));
            for (int dir:{-1,1}) {
                int end=dir>0;
                word(trafficSideOf(p,end)); word(int(trafficApproachAxis(p,end)));
                word(trafficLanes(p,dir));
                number(trafficPieceStart(p,dir)); number(trafficPieceEnd(p,dir));
                number(trafficKerbAcross(n,p,dir)); point(trafficKerbPoint(n,p,4_fx,dir));
                point(trafficDir(p,4_fx,dir)); point(trafficLanePoint(n,p,dir,0,4_fx));
                coords(trafficLaneCurve(n,p,dir,0,trafficPieceStart(p,dir)));
                number(trafficAlongOf(p,xy(3,6))); number(trafficAcrossOf(p,xy(3,6)));
            }
        }
    }
    std::vector<Vec2> route={xy(2,1)};
    trafficCurve(route[0],xy(1,3),xy(4,5),7,route);
    coords(route);
    for(int i=0;i<10;++i) {
        const auto pos=xy(i,0);
        const auto target=trafficPursuit(pos,route,2_fx);
        auto pedals=trafficDriverInput({},Real::fromRatio(i,10),Real::fromInt(i),pos,target,5_fx);
        point(target); number(pedals.steer); number(pedals.throttle); number(pedals.brake); word(pedals.handbrake);
        number(trafficStopSpeed(Real::fromInt(i-2),4_fx));
    }
    for (auto timing:{TrafficSignalTiming{},TrafficSignalTiming{0,0,0,0},
                      TrafficSignalTiming{3,UINT32_MAX,1,3},TrafficSignalTiming{0,1,UINT32_MAX-1,4}}) {
        for(auto axis:{TrafficAxis::X,TrafficAxis::Z}) for(uint32_t tick:{0u,1u,2u,3u,4u,139u,199u,200u,260u,280u,UINT32_MAX}) {
            word(trafficPhaseTime(timing,0,tick,axis)); word(int(trafficLight(timing,0,tick,axis)));
            word(trafficUntilGreen(timing,0,tick,axis)); word(trafficWalk(timing,0,tick,axis,UINT32_MAX));
            word(trafficPhaseTime(timing,UINT32_MAX,tick,axis));
        }
    }
    TrafficWalkSearch s;
    s.stamp=INT32_MAX;
    std::vector<int32_t> dist,parent,path;
    for(int limit:{1,20,200}) {
        trafficWalkField(21,21,road,10,dist,parent,limit);
        cells(trafficWalkPath(parent,dist,430));
        word(trafficWalkRoute(21,21,road,10,430,s,path,limit)); cells(path);
    }
    std::printf("%llu\n",static_cast<unsigned long long>(sum));
}
