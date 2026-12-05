#include "FacilityFlow.h"
#include "PatientFields.h"
#include "engine/core/ECS.h"
#include "engine/core/Random.h"
#include "engine/systems/Reservations.h"
#include "engine/world/WorldProcesses.h"
#include <algorithm>
#include <set>
#include <tuple>

namespace aiverse::medical::facility {
using namespace fields;
namespace sys=lib::systems;

Stream::Stream(const Json& f){
    horizon=integer(f["horizon"],1,3600);
    evacuate=integer(f["evacuate"],-1,horizon);
    origin=label(f["origin"],48);destination=label(f["destination"],48);exit=label(f["exit"],48);
    int total=integer(f["count"],0,1000),interval=integer(f["interval"],1,3600);
    int start=integer(f["peakStart"],0,3600),end=integer(f["peakEnd"],start,3600);
    int duration=integer(f["service"],1,3600);
    Random rng(integer(f["seed"],0,2147483647));
    count(f["appointments"],0,1000-total);
    for(const auto& a:f["appointments"].items())
        arrivals.push_back({integer(a["tick"],0,horizon),integer(a["priority"],0,9),
            Layout::mode(a["mode"]),integer(a["duration"],1,3600)});
    for(int i=0,t=0;i<total;++i){
        int transport=rng.range(0,9);
        arrivals.push_back({t,rng.range(0,3),transport<6?0:transport<9?1:2,duration+rng.range(0,duration/2)});
        t+=t>=start&&t<end?std::max(1,interval/3):interval;
    }
    require(!arrivals.empty(),"An experiment needs at least one arrival");
    std::stable_sort(arrivals.begin(),arrivals.end(),[](auto a,auto b){return a.tick<b.tick;});
}
Json Stream::journal()const{
    auto rows=Json::array();
    for(const auto& a:arrivals){
        auto r=Json::object();r.set("tick",num(a.tick));r.set("priority",num(a.priority));
        r.set("mode",Json::string(profiles[a.mode].id));r.set("duration",num(a.duration));rows.push(std::move(r));
    }
    return rows;
}

namespace {
// Transient editor replay. Only the input journal is persisted. These
// components never attach to a game Simulation or its save registry.
enum Phase {Scheduled,Waiting,Moving,Serving,Finished,Evacuated,Blocked,Cancelled,PhaseCount};
constexpr const char* names[]={"scheduled","waiting","moving","serving","finished","evacuated","blocked","cancelled"};
struct Visit {
    int id,room;
    Phase state=Scheduled;
    int wait=0,until=0,started=0,next=-1,transport=-1,lift=-1,served=-1;
    bool escape=false;
};
struct Resource {
    std::string id,kind;
    int room,start,end,returnAt=0,busyTicks=0;
};
struct Ledger {
    sys::ReservationBook book;
    sys::Quantities stock;
    int bookings=0,maxHeld=0;
    bool take(int ticket,int owner,const sys::Quantities& amounts){
        auto r=sys::reserve(book,stock,ticket,owner,amounts);
        if(r==sys::ReserveResult::Insufficient)return false;
        require(r==sys::ReserveResult::Ok,"Conflicting facility reservation");
        ++bookings;return true;
    }
    void give(int ticket,int owner){
        require(sys::release(book,ticket,owner)==sys::ReserveResult::Ok,"Missing facility reservation");
    }
    std::set<int> audit(){
        std::set<int> held;
        for(const auto& entry:book.tickets)for(const auto& [id,amount]:entry.second.amounts)
            require(amount==1&&stock.at(id)==1&&held.insert(int(id)).second,"Duplicate resource booking");
        maxHeld=std::max(maxHeld,int(held.size()));
        return held;
    }
};
struct Bay {int index;};
struct Link {int index;};
using Key=std::tuple<int,int,int>;
}

Run simulate(const Json& layout,const Stream& stream,int sampleTick,bool detail){
    Layout site(layout);
    auto index=[&](const std::string& id){return site.room(Json::string(id));};
    int origin=index(stream.origin),destination=index(stream.destination),exit=index(stream.exit);
    require(origin!=destination,"Origin and destination must differ");
    const int n=int(stream.arrivals.size()),rooms=int(site.rooms.size()),edges=int(site.edges.size());
    require(sampleTick>=0&&sampleTick<=stream.horizon,"Invalid frame tick");
    World world;
    auto& ledger=world.setResource<Ledger>();
    std::vector<Entity> people,resources;
    for(int i=0;i<rooms;++i){
        world.add<Bay>(world.create(),Bay{i});ledger.stock[1+i]=1;
    }
    for(int i=0;i<edges;++i){
        world.add<Link>(world.create(),Link{i});
        if(site.edges[i].kind=="lift")ledger.stock[rooms+1+i]=1;
    }
    int base=rooms+edges+1;
    std::set<std::string> keys;
    count(layout["resources"],0,128);
    for(const auto& r:layout["resources"].items()){
        Resource v{label(r["id"],48),label(r["kind"],32),site.room(r["room"]),
            integer(r["start"],0,3600),integer(r["end"],1,7200)};
        require(keys.insert(v.id).second&&v.start<v.end,"Invalid resource ID or shift");
        require(v.kind=="staff"||v.kind=="equipment"||v.kind=="wheelchair"||v.kind=="stretcher","Unknown resource type");
        ledger.stock[base+int(resources.size())]=1;
        auto e=world.create();resources.push_back(e);world.add<Resource>(e,v);
    }
    for(int i=0;i<n;++i){
        auto e=world.create();people.push_back(e);world.add<Visit>(e,Visit{i+1,origin});
    }
    auto person=[&](int i)->Visit&{return world.get<Visit>(people[i]);};
    auto asset=[&](int i)->Resource&{return world.get<Resource>(resources[i]);};
    std::map<Key,Path> cache;
    auto path=[&](int a,int b,int m)->const Path&{
        Key k{a,b,m};auto [it,added]=cache.try_emplace(k);
        if(added)it->second=site.route(a,b,m);
        return it->second;
    };
    std::vector<int> order(n),heat(rooms),visits(rooms);
    for(int i=0;i<n;++i)order[i]=i;
    std::stable_sort(order.begin(),order.end(),[&](int a,int b){
        return stream.arrivals[a].priority>stream.arrivals[b].priority;
    });
    Run output;auto series=Json::array(),tracks=Json::array();
    int peak=0,peakTick=0,totalWait=0,admitted=0,maxQueue=0;
    std::array<int,PhaseCount> counts{};
    auto held=ledger.audit();
    for(int t=0;t<=stream.horizon;++t){
        const bool alarm=stream.evacuate>=0&&t>=stream.evacuate;
        auto returnTransport=[&](Visit& v){
            if(v.transport<0)return;
            auto& r=asset(v.transport);
            const auto& back=path(v.room,r.room,stream.arrivals[v.id-1].mode);
            // A dispatched device stays booked during its return journey.
            r.returnAt=back.reachable?t+back.ticks:stream.horizon+1;
            if(r.returnAt==t){ledger.give(v.id*3,v.id);r.returnAt=0;}
            v.transport=-1;
        };
        // Finish all previous commitments before allocating this tick.
        for(int i=0;i<n;++i){
            auto& v=person(i);const auto& a=stream.arrivals[i];
            if(v.state==Scheduled&&a.tick==t){
                if(alarm){v.state=Cancelled;continue;}
                ++admitted;++visits[origin];v.state=Waiting;
            }
            if(v.state==Moving&&t==v.until){
                v.room=v.next;v.next=-1;v.state=Waiting;++visits[v.room];
                if(v.lift>=0){ledger.give(v.id*3+1,v.id);v.lift=-1;}
            }
            if(v.state==Serving&&(t==v.until||alarm)){
                ledger.give(v.id*3+2,v.id);
                v.state=alarm?Waiting:Finished;
                if(!alarm)returnTransport(v);
            }
            if(alarm&&(v.state==Waiting||v.state==Moving||v.state==Blocked)){
                if(!v.escape&&v.state==Blocked)v.state=Waiting;
                v.escape=true;
            }
        }
        std::vector<std::pair<int,int>> releases;
        for(const auto& [ticket,booking]:ledger.book.tickets)if(ticket%3==0){
            auto& r=asset(int(booking.amounts.begin()->first)-base);
            if(r.returnAt&&r.returnAt<=t){releases.emplace_back(int(ticket),int(booking.owner));r.returnAt=0;}
        }
        for(auto [ticket,id]:releases)ledger.give(ticket,id);
        held=ledger.audit();
        // CROWD resolves exclusive transport slots in priority/FIFO order.
        std::vector<std::vector<size_t>> preferences;
        std::vector<int> dispatch;
        std::map<std::pair<int,int>,std::vector<size_t>> available;
        for(int j=0;j<int(resources.size());++j){
            const auto& r=asset(j);
            if(!held.contains(base+j)&&r.start<=t&&t<r.end){
                if(r.kind=="wheelchair")available[{r.room,1}].push_back(j);
                if(r.kind=="stretcher")available[{r.room,2}].push_back(j);
            }
        }
        for(int i:order){
            auto& v=person(i);const auto& a=stream.arrivals[i];
            if(v.state!=Waiting)continue;
            int goal=v.escape?exit:destination;
            if(v.room==goal){
                if(v.escape){v.state=Evacuated;returnTransport(v);}
                continue;
            }
            if(!path(v.room,goal,a.mode).reachable){v.state=Blocked;returnTransport(v);continue;}
            if(a.mode&&v.transport<0){
                const auto& slots=available[{v.room,a.mode}];
                if(!slots.empty()){preferences.push_back(slots);dispatch.push_back(i);}
            }
        }
        auto allocated=lib::worldprocess::assignSlots(preferences,resources.size());
        for(size_t j=0;j<allocated.size();++j)if(allocated[j]>=0){
            auto& v=person(dispatch[j]);v.transport=int(allocated[j]);
            require(ledger.take(v.id*3,v.id,{{base+v.transport,1}}),"Transport assignment conflict");
        }
        int staff=-1,equipment=-1;
        for(int i:order){
            auto& v=person(i);const auto& a=stream.arrivals[i];
            if(v.state!=Waiting)continue;
            if(!v.escape&&v.room==destination){
                if(held.contains(1+destination))continue;
                staff=equipment=-1;
                for(int j=0;j<int(resources.size());++j){
                    const auto& r=asset(j);
                    if(r.room!=v.room||t<r.start||t+a.duration>r.end||held.contains(base+j))continue;
                    if(staff<0&&r.kind=="staff")staff=j;
                    if(equipment<0&&r.kind=="equipment")equipment=j;
                }
                if(staff<0||equipment<0)continue;
                if(ledger.take(v.id*3+2,v.id,{{1+v.room,1},{base+staff,1},{base+equipment,1}})){
                    v.state=Serving;v.until=t+a.duration;v.served=t;held.insert(1+destination);
                }
                continue;
            }
            if(a.mode&&v.transport<0)continue;
            const auto& route=path(v.room,v.escape?exit:destination,a.mode);
            require(!route.legs.empty(),"Missing next route segment");
            auto leg=route.legs.front();
            if(site.edges[leg.edge].kind=="lift"){
                if(!ledger.take(v.id*3+1,v.id,{{rooms+1+leg.edge,1}}))continue;
                v.lift=leg.edge;
            }
            v.started=t;v.until=t+leg.ticks;v.next=leg.to;v.state=Moving;
        }
        held=ledger.audit();counts.fill(0);
        for(int j=0;j<int(resources.size());++j)if(held.contains(base+j)&&t<stream.horizon)++asset(j).busyTicks;
        for(int i=0;i<n;++i){
            auto& v=person(i);++counts[v.state];
            if(v.state==Waiting&&t<stream.horizon){++v.wait;++totalWait;}
            if(v.state!=Waiting&&v.state!=Moving&&v.state!=Serving&&v.state!=Blocked)continue;
            if(t<stream.horizon)++heat[v.room];
            if(!detail||t>sampleTick)continue;
            const auto& a=site.rooms[v.room];const auto& b=site.rooms[v.next<0?v.room:v.next];
            auto lerp=[&](int x,int y){return v.next<0?x:x+(y-x)*(t-v.started)/(v.until-v.started);};
            int x=lerp(a.cx(),b.cx()),y=lerp(a.height(),b.height()),z=lerp(a.cz(),b.cz());
            // Local offsets distinguish occupants of the same planning bay.
            // Apply once, before both trajectory sampling and frame publication.
            const int slot=(v.id-1)%9;
            x+=((slot+1)%3-1)*85;
            z+=((slot/3+1)%3-1)*85;
            if(t==sampleTick)output.frame.push_back({v.id,stream.arrivals[i].mode,x,y,z,b.cx()-a.cx(),b.cz()-a.cz()});
            if(t==sampleTick||t==stream.arrivals[i].tick||t%std::max(1,sampleTick/std::max(1,4000/n))==0){
                auto p=Json::array();for(int value:{v.id,t,x,y,z})p.push(num(value));tracks.push(std::move(p));
            }
        }
        int active=counts[Waiting]+counts[Moving]+counts[Serving]+counts[Blocked];
        require(active+counts[Finished]+counts[Evacuated]==admitted&&admitted+counts[Scheduled]+counts[Cancelled]==n,
            "Population conservation failed");
        if(active>peak){peak=active;peakTick=t;}
        maxQueue=std::max(maxQueue,counts[Waiting]);
        if(detail){
            auto row=Json::array();for(int value:{t,active,counts[Waiting],counts[Moving],counts[Serving],counts[Finished],counts[Evacuated],counts[Blocked],int(held.size())})row.push(num(value));
            series.push(std::move(row));
        }
    }
    Json result=Json::object(),occupancy=Json::array(),inventory=Json::array(),patients=Json::array();
    for(int k=0;k<PhaseCount;++k)result.set(names[k],num(counts[k]));
    result.set("admitted",num(admitted));result.set("peak",num(peak));result.set("peakTick",num(peakTick));
    result.set("maxQueue",num(maxQueue));result.set("waitTicks",num(totalWait));
    result.set("bookings",num(ledger.bookings));result.set("maxHeld",num(ledger.maxHeld));
    result.set("capacity",num(int64_t(ledger.stock.size())));result.set("held",num(int64_t(held.size())));
    result.set("free",num(int64_t(ledger.stock.size()-held.size())));
    for(int i=0;i<rooms;++i){
        auto row=Json::object();row.set("room",Json::string(site.rooms[i].id));row.set("personTicks",num(heat[i]));
        row.set("visits",num(visits[i]));occupancy.push(std::move(row));
    }
    for(int j=0;j<int(resources.size());++j){
        auto r=Json::object();r.set("id",Json::string(asset(j).id));r.set("busyTicks",num(asset(j).busyTicks));
        r.set("held",Json::fromBool(held.contains(base+j)));inventory.push(std::move(r));
    }
    if(detail)for(int i=0;i<n;++i){
        const auto& v=person(i);auto p=Json::object();
        p.set("id",num(v.id));p.set("wait",num(v.wait));p.set("serviceStart",num(v.served));
        p.set("state",Json::string(names[v.state]));p.set("room",Json::string(site.rooms[v.room].id));
        patients.push(std::move(p));
    }
    result.set("rooms",std::move(occupancy));result.set("resources",std::move(inventory));
    if(detail){
        result.set("people",std::move(patients));result.set("series",std::move(series));
        result.set("tracks",std::move(tracks));result.set("tick",num(sampleTick));
    }
    output.report=std::move(result);return output;
}
}
