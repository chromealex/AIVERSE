#include "Session.h"
#include "Wire.h"
#include "engine/net/LockstepMode.h"
#include "engine/world/ActorPersistentSession.h"
#include "engine/game/GameCore.h"
#include "engine/mechanics/VehiclePersistence.h"
#include <algorithm>
#include <utility>
#include <charconv>

namespace aiverse::net::authority {
bool parseWorldId(const std::string& text,std::array<uint8_t,16>& out){
    if(text.size()!=32)return false;
    std::array<uint8_t,16> staged{};
    for(size_t i=0;i<staged.size();++i){
        unsigned value=0;
        const char* first=text.data()+i*2;
        auto [end,err]=std::from_chars(first,first+2,value,16);
        if(err!=std::errc{}||end!=first+2||value>255)return false;
        staged[i]=uint8_t(value);
    }
    if(std::none_of(staged.begin(),staged.end(),[](auto b){return b!=0;}))return false;
    out=staged;return true;
}
namespace {
using namespace wire;
Bytes inputPacket(actor::Input input){std::string s;Archive a(&s);Message type=Message::Input;header(a,type);a(input);return bytes(s);}
bool validCharacter(const actor::CharacterSnapshot& a) {
    if(a.weaponIndex>=4||a.bag.size()>24||a.armor<0||a.armor>100||a.money<0||a.money>16000||a.owned>15)return false;
    for(int i=0;i<4;++i)if(a.storedAmmo[i]<0||a.storedAmmo[i]>1500||a.storedReserve[i]<0||a.storedReserve[i]>100000)return false;
    for(auto item:a.bag)if(item.type<1||item.type>9||item.count<1||item.count>20)return false;
    return a.slot>0&&a.slot<=200&&a.team>0&&a.health>=0&&a.health<=100&&a.ammo>=0&&a.ammo<=1500&&a.reserve>=0&&a.reserve<=100000&&
        fxAbs(a.pos.x)<=100000_fx&&fxAbs(a.pos.y)<=100000_fx&&fxAbs(a.pos.z)<=100000_fx;
}
}
uint64_t contentId(const Json& rules,const Json& map){Hasher h;h.str(rules.dump(-1));h.str(map.dump(-1));if(map["world"].getBool("async"))h.str("world-stream-v1");
    if(rules.has("locomotion") || rules["actor"].has("locomotion"))h.str("traversal-pose-v1");
    if(game::GameCore::gridContent(rules,map))h.str("grid-objects-v1");
    return h.value();}
Bytes encodeSnapshot(const Snapshot& snapshot) {
    std::string s;Archive a(&s);Message type=Message::Snapshot;header(a,type);
    auto copy=snapshot;uint32_t count=uint32_t(copy.characters.size());a(copy.tick,copy.ack,copy.localSlot,copy.winner,count);
    for(auto& character:copy.characters)a(character);
    a(copy.projectiles,copy.loot,copy.vehicles,copy.match,copy.round,copy.lastStanding,copy.gear,copy.race);
    // Sparse extension. An ordinary snapshot keeps its original bytes.
    for(size_t i=1;i<copy.traversal.size();++i) {
        if(copy.traversal[i]==TraversalPose::None)continue;
        auto slot=uint8_t(i);
        a(slot,copy.traversal[i]);
    }
    return bytes(s);
}
bool decodeSnapshot(const Bytes& b,Snapshot& out) {
    if(b.size()>kMaxSnapshotBytes)return false;
    auto s=string(b);Archive a(s);Message type{};header(a,type);Snapshot v;uint32_t count=0;
    a(v.tick,v.ack,v.localSlot,v.winner,count);
    if(!a.ok()||type!=Message::Snapshot||count==0||count>200||v.localSlot==0||v.localSlot>200)return false;
    bool own=false;uint8_t previous=0;
    for(uint32_t i=0;i<count;++i) {
        actor::CharacterSnapshot character;a(character);if(!a.ok()||!validCharacter(character)||character.slot<=previous)return false;
        previous=character.slot;own|=character.slot==v.localSlot;v.characters.push_back(character);
    }
    a(v.projectiles,v.loot,v.vehicles,v.match,v.round,v.lastStanding,v.gear,v.race);
    if(!a.ok()||v.race.order.size()>32||v.projectiles.size()>128||v.loot.size()>128||v.vehicles.size()>32||v.lastStanding.crates.size()>8||v.lastStanding.feed.size()>6||v.lastStanding.divePhase>3||v.gear.slots.size()>lib::systems::kGearMaxSlots)return false;
    auto position=[](Vec3 p){return fxAbs(p.x)<=100000_fx&&fxAbs(p.y)<=100000_fx&&fxAbs(p.z)<=100000_fx;};
    for(const auto& p:v.projectiles)if(p.kind>4||p.weapon>=4||p.owner>200||p.piercedCount>8||!position(p.pos))return false;
    for(const auto& l:v.loot)if(!position(l.pos)||l.count<1||l.count>20)return false;
    for(const auto& vehicle:v.vehicles)if(!position(vehicle.pos)||vehicle.driver>200||vehicle.health<0||vehicle.health>500)return false;
    previous=0;
    auto visible=v.characters.begin();
    while(a.remaining()) {
        uint8_t slot=0;
        TraversalPose pose{};
        a(slot,pose);
        if(!a.ok() || slot<=previous || slot==v.localSlot ||
           (pose!=TraversalPose::WallRun && pose!=TraversalPose::Grapple))return false;
        while(visible!=v.characters.end() && visible->slot<slot)++visible;
        if(visible==v.characters.end() || visible->slot!=slot || visible->health<=0)return false;
        v.traversal[slot]=pose;
        previous=slot;
    }
    if(!own)return false;
    out=std::move(v);
    return true;
}
namespace {
constexpr uint32_t kMaxGridIndex=actor::kGridColliderEnd-actor::kGridColliderBase;   // a building's collider id is base + entity index
// kLocomotion: the receiver's own locomotion bytes, present only with rules `locomotion` (no bytes otherwise).
constexpr uint32_t kGlobals=0,kActor=1u<<28,kProjectile=2u<<28,kLoot=3u<<28,kVehicle=4u<<28,kLocomotion=5u<<28,kTraversal=6u<<28,kGrid=7u<<28,kIdMask=(1u<<28)-1;
bool validGrid(const std::vector<game::GridObject>& objects) {
    using O=game::GridObject;
    const auto inside=[](Vec3 p){return fxAbs(p.x)<=100000_fx&&fxAbs(p.y)<=100000_fx&&fxAbs(p.z)<=100000_fx;};
    if(objects.size()>kMaxGridObjects)return false;
    for(size_t i=0;i<objects.size();++i) {
        const auto& o=objects[i];
        if(!o.entity.valid()||o.entity.index>=kMaxGridIndex||(i&&objects[i-1].entity.index>=o.entity.index)||(o.flags&~O::kAllFlags)||
           (o.is(O::kProjectile)&&o.is(O::kSolid))||!inside(o.pos)||fxAbs(o.facing.x)>2_fx||fxAbs(o.facing.y)>2_fx||fxAbs(o.facing.z)>2_fx)return false;
        const auto& b=o.body;
        if(o.is(O::kSolid)&&(!inside(b.min)||!inside(b.max)||b.radius<Real{}||b.radius>1000_fx||
           b.max.x<=b.min.x||b.max.y<=b.min.y||b.max.z<=b.min.z))return false;
    }
    return true;
}
template<class T> std::string record(T value){std::string out;Archive a(&out);a(value);return out;}
}
lib::delta::RecordSet snapshotRecords(const Snapshot& snapshot) {
    lib::delta::RecordSet r;auto c=snapshot;
    {std::string g;Archive a(&g);a(c.tick,c.ack,c.localSlot,c.winner,c.match,c.round,c.lastStanding,c.gear,c.race);r[kGlobals]=std::move(g);}
    for(const auto& character:c.characters)r[kActor|character.slot]=record(character);
    for(const auto& p:c.projectiles)r[kProjectile|(p.id&kIdMask)]=record(p);
    for(const auto& l:c.loot)r[kLoot|(l.id&kIdMask)]=record(l);
    for(const auto& v:c.vehicles)r[kVehicle|(v.id&kIdMask)]=record(v);
    for(uint32_t slot=1;slot<c.traversal.size();++slot)
        if(c.traversal[slot]!=TraversalPose::None)r[kTraversal|slot]=record(c.traversal[slot]);
    if(!c.locomotion.empty())r[kLocomotion]=c.locomotion;
    for(const auto& o:c.grid)r[kGrid|(o.entity.index&kIdMask)]=record(o);
    return r;
}
bool recordsSnapshot(const lib::delta::RecordSet& records,Snapshot& out) {
    // Rebuild the classic packet and reuse its validation so both paths accept exactly the same snapshots.
    Snapshot v;std::string locomotion;std::vector<game::GridObject> grid;auto g=records.find(kGlobals);if(g==records.end())return false;
    {Archive a(g->second);a(v.tick,v.ack,v.localSlot,v.winner,v.match,v.round,v.lastStanding,v.gear,v.race);if(!a.ok()||a.remaining())return false;}
    for(const auto& [id,bytes]:records){
        if(id==kGlobals)continue;
        if(id==kLocomotion){actor::LocomotionBody l;Archive check(bytes);actor::io(check,l);if(!check.ok()||check.remaining()||!actor::valid(l))return false;locomotion=bytes;continue;}
        Archive a(bytes);auto kind=id&~kIdMask;
        if(kind==kTraversal) {
            const auto slot=id&kIdMask;
            if(!slot || slot>=v.traversal.size())return false;
            a(v.traversal[slot]);
            if(v.traversal[slot]==TraversalPose::None)return false;
        }
        else if(kind==kActor){actor::CharacterSnapshot x;a(x);v.characters.push_back(x);}
        else if(kind==kProjectile){actor::Projectile x;a(x);v.projectiles.push_back(x);}
        else if(kind==kLoot){actor::Loot x;a(x);v.loot.push_back(x);}
        else if(kind==kGrid){
            game::GridObject x;a(x);
            if(!a.ok()||x.entity.index!=(id&kIdMask))return false;
            grid.push_back(std::move(x));
        }
        else if(kind==kVehicle){actor::Vehicle x;a(x);v.vehicles.push_back(x);}
        else return false;
        if(!a.ok()||a.remaining())return false;
    }
    if(!decodeSnapshot(encodeSnapshot(v),out))return false;
    if(!validGrid(grid))return false;
    out.locomotion=std::move(locomotion);out.grid=std::move(grid);return true;
}
Server::Server(const Json& rules,const Json& map,uint64_t seed,world::AssetReader reader):
    simulation_({seed,actor::readConfig(rules).tickRate,0,false,false,WorldRole::Authority},std::make_unique<game::GameCore>()),content_(contentId(rules,map)) {
    persistenceSupported_=rules.has("regionOwnership");
    persistenceIdentity_="aiverse.actor.portable.v1:"+std::to_string(content_);
    if(map["world"].getBool("async")){
        if(!reader)throw JsonError("world: server content reader required");
        if(persistenceSupported_){
            persistenceAssets_=world::WorldAssets::parse(map["world"]);
            persistenceIdentity_=world::WorldAssets::persistenceIdentity(rules,map);
            persistenceReader_=reader;
        }
    }
    simulation_.setup(rules,map);
    // Every command a commander's client must repeat goes through step(). A streamed or persistent world has more state.
    if(module().config().commanders&&lockstepSupported()&&!persistenceSupported_&&!map["world"].getBool("async"))feed_=std::make_unique<CommandFeed>();
    if(map["world"].getBool("async"))module().setContentReader(std::move(reader));
}
Server::~Server()=default;
bool Server::enablePersistence(const std::filesystem::path& directory,const std::array<uint8_t,16>& uuid,bool resume,size_t budget,bool async){
    if(persistence_||persistenceFailed_||!persistenceSupported_||simulation_.tick()!=0||!peers_.empty())return false;
    try{
        if(!verifyPersistenceContent())return false;
        persistence_=std::make_unique<actor::ActorPersistentSession>(simulation_,module(),persistenceIdentity_,budget);
        if(persistence_->start(directory,uuid,resume,async)){worldId_=uuid;contentPending_=bool(persistenceAssets_);return true;}
    }catch(...){}
    persistenceFailed_=true;return false;
}
Server::RecoveryStatus Server::beginPersistenceRecovery(const std::filesystem::path& directory,
    const std::array<uint8_t,16>& uuid,size_t budget,bool async){
    if(persistence_||persistenceFailed_||!persistenceSupported_||simulation_.tick()!=0||!peers_.empty())return RecoveryStatus::Busy;
    try{
        if(!verifyPersistenceContent())return RecoveryStatus::Failed;
        persistence_=std::make_unique<actor::ActorPersistentSession>(simulation_,module(),persistenceIdentity_,budget);
        const auto result=persistence_->beginRecovery(directory,uuid,async);
        if(result==actor::ActorPersistentSession::RecoveryResult::Loading){
            worldId_=uuid;recoveringPersistence_=true;return RecoveryStatus::Loading;
        }
        persistenceFailed_=true;
        return result==actor::ActorPersistentSession::RecoveryResult::Busy?RecoveryStatus::Busy:RecoveryStatus::Failed;
    }catch(...){persistenceFailed_=true;return RecoveryStatus::Failed;}
}
Server::RecoveryStatus Server::pollPersistenceRecovery(){
    if(!recoveringPersistence_)return RecoveryStatus::Idle;
    try{
        const auto result=persistence_->pollRecovery();
        using R=actor::ActorPersistentSession::RecoveryResult;
        if(result==R::Loading)return RecoveryStatus::Loading;
        recoveringPersistence_=false;
        if(result==R::Ready){contentPending_=bool(persistenceAssets_);return RecoveryStatus::Ready;}
        persistenceFailed_=true;
        return result==R::Cancelled?RecoveryStatus::Cancelled:RecoveryStatus::Failed;
    }catch(...){recoveringPersistence_=false;persistenceFailed_=true;return RecoveryStatus::Failed;}
}
Server::RecoveryProgress Server::persistenceRecoveryProgress()const{
    if(!persistence_)return {"idle"};
    const auto p=persistence_->recoveryProgress();
    using Phase=world::UnifiedWalSession::RecoveryPhase;
    const char* phase="idle";
    switch(p.phase){
        case Phase::Checkpoint:phase="checkpoint";break;
        case Phase::Replay:phase="wal";break;
        case Phase::OpenWriter:phase="open-writer";break;
        case Phase::AwaitingOwner:phase="awaiting-owner";break;
        case Phase::Ready:phase="ready";break;
        case Phase::Cancelled:phase="cancelled";break;
        case Phase::Failed:phase="failed";break;
        default:break;
    }
    return {phase,p.checkpointBytes,p.checkpointTotal,p.walBytes,p.frames,p.sequence};
}
void Server::cancelPersistenceRecovery(){
    if(recoveringPersistence_)persistence_->cancelRecovery();
}
void Server::failPersistenceContent(std::string error){
    persistenceContentError_=std::move(error);persistenceFailed_=true;
    for(auto& peer:peers_)peer.conn->close();
}
bool Server::verifyPersistenceContent(){
    if(!persistenceAssets_)return true;
    std::string error;
    if(!persistenceAssets_->verifyAll(persistenceReader_,&error)){
        failPersistenceContent(std::move(error));return false;
    }
    return true;
}
bool Server::pollPersistenceContent(){
    if(persistenceFailed_||recoveringPersistence_)return false;
    if(!contentPending_)return true;
    try{
        const bool ready=module().readyToStep(simulation_);
        if(module().streamedContentIntegrityFailed()){
            failPersistenceContent("persistent world asset read/hash failure");return false;
        }
        if(!module().collisionAdmissionError().empty()){
            failPersistenceContent(module().collisionAdmissionError());return false;
        }
        if(!module().navigationReadinessError().empty()){
            failPersistenceContent(module().navigationReadinessError());return false;
        }
        if(const auto* status=module().streamingStatus();status&&status->selection.failed){
            failPersistenceContent(status->error.empty()?"persistent collision preparation failed":status->error);return false;
        }
        if(ready)contentPending_=false;
        return ready;
    }catch(const std::exception& e){failPersistenceContent(e.what());return false;}
}
bool Server::checkpointWorld(uint64_t retainRevisions){
    if(!persistence_||persistenceFailed_||recoveringPersistence_||contentPending_||inputsStaged_)return false;
    if(persistence_->checkpoint(retainRevisions))return true;
    persistenceFailed_=true;
    for(auto& peer:peers_)peer.conn->close();
    return false;
}
bool Server::persistencePending()const{return persistence_&&persistence_->pending();}
uint32_t Server::finalizedTick()const{return persistence_?persistence_->finalizedTick():simulation_.tick();}
bool Server::pollWorldCheckpoint(){
    if(persistenceFailed_)return false;
    if(!persistence_||!persistence_->checkpointPending())return true;
    if(persistence_->pollCheckpoint())return true;
    if(persistence_->failed()){
        persistenceFailed_=true;
        for(auto& peer:peers_)peer.conn->close();
    }
    return false;
}
bool Server::occupied(uint8_t slot) const {for(const auto& p:peers_)if(p.slot==slot&&p.conn->state()!=ConnState::Closed)return true;return false;}
bool Server::attach(uint8_t slot,std::unique_ptr<Conn> conn) {
    if(persistenceFailed_||recoveringPersistence_||contentPending_||(persistence_&&persistence_->tickPending())||!conn||slot==0||slot>module().characterCount(simulation_)||occupied(slot))return false;
    Peer peer;peer.slot=slot;peer.conn=std::move(conn);peer.lastReceived=module().character(std::as_const(simulation_),slot).lastSequence;peers_.push_back(std::move(peer));return true;
}
void Server::poll(uint64_t now) {
    if(persistenceFailed_||recoveringPersistence_||contentPending_)return;
    if(persistence_&&persistence_->tickPending()){
        for(auto& p:peers_)p.conn->update(now);
        return; // no gameplay reads or input acknowledgements from an uncommitted tick
    }
    for(auto& p:peers_) {
        if(!p.born)p.born=now+1;
        p.conn->update(now);
        if(!p.ready&&now+1-p.born>10000)p.conn->close();
        Bytes packet;int count=0;
        while(count++<64&&p.conn->recv(packet)) {
            if(packet.size()>(p.commander?kMaxOrderBytes:256)){++rejected_;p.conn->close();break;}
            auto data=string(packet);Archive a(data);Message type{};header(a,type);
            if(p.commander){if(!a.ok()||!commanderMessage(p,uint8_t(type),data)){++rejected_;}continue;}
            if(type==Message::CommanderHello&&!p.ready) {
                uint64_t id=0;a(id);
                if(!feed_||!a.ok()||a.remaining()||id!=content_||!startCommander(p)){++rejected_;p.conn->close();break;}
                continue;
            }
            if((type==Message::Hello||type==Message::WorldHello)&&!p.ready) {
                uint64_t id=0;a(id);
                if(type==Message::WorldHello){
                    std::array<uint8_t,16> expected{};
                    for(auto& byte:expected)a(byte);
                    uint32_t tick=0,ack=0;a(tick,ack);
                    if(!persistence_||expected!=worldId_||tick>finalizedTick()||ack>p.lastReceived)a.fail();
                }
                if(!a.ok()||a.remaining()||id!=content_){++rejected_;p.conn->close();break;}
                p.ready=true;continue;
            }
            actor::Input input;a(input);
            if(p.ready&&type==Message::Input&&a.ok()&&!a.remaining()&&input.viewTick<=simulation_.tick())p.delta.acknowledge(input.viewTick);
            actor::Input validated;
            if(!p.ready||type!=Message::Input||!a.ok()||a.remaining()||!actor::decodeInput(actor::command(p.slot,input),validated)||
               input.sequence<=p.lastReceived||uint64_t(input.sequence)>uint64_t(p.lastReceived)+256||
               input.viewTick>simulation_.tick()||p.inputs.size()>=8) {++rejected_;continue;}
            p.lastReceived=input.sequence;p.inputs.push_back(input);
        }
    }
    for(auto it=peers_.begin();it!=peers_.end();)if(it->conn->state()==ConnState::Closed) {
        if(!it->ready||it->commander){it=peers_.erase(it);continue;}
        auto actor=module().character(std::as_const(simulation_),it->slot);
        // Release through the same authoritative input path, never leave a disconnected trigger held.
        actor::Input release;release.sequence=actor.lastSequence+1;release.yaw=actor.yaw;release.pitch=actor.pitch;
        auto c=actor::command(it->slot,release);c.tick=simulation_.tick();
        if(feed_)released_.push_back(std::move(c));   // executed by step(), so the commanders get it too
        else simulation_.inject(c);
        it=peers_.erase(it);
    }else ++it;
}
bool Server::step() {
    if(persistenceFailed_||recoveringPersistence_)return false;
    if(!pollPersistenceContent()||!pollWorldCheckpoint())return false;
    const bool awaiting=persistence_&&persistence_->tickPending();
    if(!awaiting){
        const bool ready=module().readyToStep(simulation_);
        if(persistence_&&persistenceAssets_){
            if(module().streamedContentIntegrityFailed()){
                failPersistenceContent("persistent world asset read/hash failure");return false;
            }
            if(!module().collisionAdmissionError().empty()){
                failPersistenceContent(module().collisionAdmissionError());return false;
            }
            if(!module().navigationReadinessError().empty()){
                failPersistenceContent(module().navigationReadinessError());return false;
            }
            if(const auto* status=module().streamingStatus();status&&status->selection.failed){
                failPersistenceContent(status->error.empty()?"persistent collision preparation failed":status->error);return false;
            }
        }
        if(!ready)return false;
    }
    // If Simulation's second readiness check refuses, keep the already
    // staged input batch; never inject a second batch for that same tick.
    if(!awaiting&&!inputsStaged_){
        const auto give=[&](Command c){c.tick=simulation_.tick();if(feed_)feed_->staged(c);simulation_.inject(std::move(c));};
        for(auto& c:released_)give(std::move(c));
        released_.clear();
        for(auto& p:peers_)if(p.ready&&!p.inputs.empty()){give(actor::command(p.slot,p.inputs.front()));p.inputs.pop_front();}
        for(auto& p:peers_)if(p.commander)for(size_t n=0;n<kMaxOrdersPerTick&&!p.commander->orders.empty();++n) {
            give(std::move(p.commander->orders.front()));p.commander->orders.pop_front();
        }
        inputsStaged_=true;
    }
    const auto before=finalizedTick();
    if(persistence_){
        using Result=world::NativeWorldFinality::Result;
        const auto result=persistence_->step();
        if(result==Result::NeedsRecovery){
            persistenceFailed_=true;
            for(auto& peer:peers_)peer.conn->close();
            return false;
        }
        if(result==Result::WaitingForContent||result==Result::WaitingForDurability)return false;
    }else simulation_.step();
    if(simulation_.tick()==before)return false;
    inputsStaged_=false;
    if(feed_) {
        const auto commands=[](const Peer& p){return p.commander!=nullptr;};
        feed_->executed(simulation_,before,std::any_of(peers_.begin(),peers_.end(),commands));
        for(auto& p:peers_)if(p.commander&&simulation_.tick()-p.commander->confirmed>kCommanderSilenceSeconds*simulation_.tickRate())p.conn->close();
    }
    auto& cfg=module().config();
    if(uint64_t(simulation_.tick())*cfg.snapshotRate/cfg.tickRate!=uint64_t(simulation_.tick()-1)*cfg.snapshotRate/cfg.tickRate){
        struct Publication {bool& flag;Publication(bool& f):flag(f){flag=true;}~Publication(){flag=false;}} guard(publishingFinalized_);
        broadcast();
    }
    return true;
}
bool Server::startCommander(Peer& p) {
    if(!sendMatch(p))return false;
    p.commander=std::make_unique<CommandFeed::Seat>();
    p.commander->confirmed=simulation_.tick();
    p.ready=true;
    return true;
}
bool Server::sendMatch(Peer& p) {
    const auto messages=CommandFeed::match(simulation_,p.slot,module().config().snapshotRate);
    for(const auto& m:messages)p.conn->send(m);
    return !messages.empty();
}
// Orders wait here for step(); a confirmation that differs gets the state again.
bool Server::commanderMessage(Peer& p,uint8_t type,const std::string& data) {
    CommandFeed::Seat& seat=*p.commander;
    if(Message(type)==Message::Order) {
        Command order;
        if(seat.orders.size()>=kMaxQueuedOrders||!decodeOrder(data,order))return false;
        order.player=p.slot;
        order.seq=0x80000000u|++seat.sequence;   // after the character input of the same seat and tick
        seat.orders.push_back(std::move(order));
        return true;
    }
    if(Message(type)!=Message::Confirm)return false;
    const std::string body=data.substr(kHeaderBytes);
    Archive a(body);uint32_t tick=0;uint64_t checksum=0;a(tick,checksum);
    if(!a.ok()||a.remaining()||tick>simulation_.tick()||tick<=seat.confirmed)return false;
    seat.confirmed=tick;
    if(feed_->confirm(tick,checksum)!=CommandFeed::Verdict::Differs)return true;
    if(++seat.restarts>5||!sendMatch(p))p.conn->close();
    else seat.confirmed=simulation_.tick();
    return true;
}
void Server::broadcast() {
    if(persistenceFailed_||recoveringPersistence_||contentPending_||(persistence_&&(!publishingFinalized_||simulation_.tick()!=persistence_->finalizedTick())))return;
    const auto actors=module().snapshots(simulation_);
    world::SpatialWorld index(64);
    const auto projectiles=module().projectiles(simulation_);const auto loot=module().loot(simulation_);const auto vehicles=module().vehicles(simulation_);
    for(const auto& a:actors)index.add({a.slot,actor::actorBounds(a,module().config().motor)});
    auto radius=module().config().interestRadius;Vec3 extent{radius,radius,radius};
    if(feed_)for(const auto& message:feed_->takeFrames())for(auto& p:peers_)if(p.commander)p.conn->send(message);
    for(auto& p:peers_)if(p.ready&&!p.commander) {
        const auto& own=actors[p.slot-1];Snapshot s;s.tick=simulation_.tick();s.ack=own.lastSequence;s.localSlot=p.slot;s.winner=simulation_.result();
        auto ids=index.query({own.pos-extent,own.pos+extent});
        for(auto id:ids) {
            auto actor=actors[id-1];
            if(id!=p.slot&&(actor.pos-own.pos).lengthSq()>radius*radius)continue;
            // Remote control intent is never replicated; spectators need their own authorization policy.
            if(id!=p.slot){actor.input={};actor.reserve=0;actor.ammo=0;for(int i=0;i<4;++i){actor.storedAmmo[i]=0;actor.storedReserve[i]=0;}actor.hits=0;actor.bag.clear();actor.money=0;actor.activeAction=actor::Action::None;actor.actionTarget=0;actor.actionUntil=0;}
            if(module().config().locomotion && id!=p.slot && actor.health>0 && !actor.vehicle) {
                if(const auto* body=module().locomotion(simulation_,actor.slot);body && body->life==actor.life) {
                    using Mode=lib::mechanics::LocomotionMode;
                    if(body->state.mode==Mode::WallRun)s.traversal[actor.slot]=TraversalPose::WallRun;
                    if(body->state.mode==Mode::Grapple)s.traversal[actor.slot]=TraversalPose::Grapple;
                }
            }
            s.characters.push_back(actor);
        }
        const auto& state=module().state(simulation_);
        if(const auto* l=module().locomotion(simulation_,p.slot)){auto copy=*l;Archive w(&s.locomotion);actor::io(w,copy);}
        s.round=state.round;s.match=state.match;s.lastStanding=module().lastStandingView(simulation_,p.slot);s.race=module().raceView(simulation_,p.slot);if(auto* gear=module().gear(std::as_const(simulation_),p.slot))s.gear=*gear;
        auto nearby=[&](const auto& objects,auto& out,size_t limit){for(const auto& object:objects)if(out.size()<limit&&(object.pos-own.pos).lengthSq()<=radius*radius)out.push_back(object);};
        nearby(projectiles,s.projectiles,128);nearby(loot,s.loot,128);nearby(vehicles,s.vehicles,32);
        auto records=snapshotRecords(s);uint64_t full=0;const auto measure=[&]{full=0;for(const auto& [id,bytes]:records)full+=bytes.size()+5;};measure();
        constexpr size_t kGridRecordBytes=160,kEnvelopeBytes=1024;   // at most this much per grid object and around the records
        if(const size_t room=kMaxSnapshotBytes-kEnvelopeBytes;full<room) {
            s.grid=game::gridObjects(simulation_,p.slot,own.pos,radius,std::min<size_t>(kMaxGridObjects,(room-full)/kGridRecordBytes));
            if(!s.grid.empty()){records=snapshotRecords(s);measure();}
        }
        std::string packet;Archive a(&packet);Message type=Message::SnapshotDelta;header(a,type);
        auto delta=p.delta.encode(s.tick,std::move(records));if(delta.empty())continue;packet+=delta;
        stats_.packets++;stats_.bytes+=packet.size();stats_.fullBytes+=full;stats_.fullPackets+=p.delta.lastWasFull();
        p.conn->sendLatest(bytes(packet));
    }
}
Client::Client(const Json& rules,const Json& map,std::unique_ptr<Conn> conn,world::AssetReader reader):config_(actor::readConfig(rules)),conn_(std::move(conn)),content_(contentId(rules,map)) {
    Simulation local({1,config_.tickRate,0,true,false,WorldRole::ReplicaClient},std::make_unique<game::GameCore>());local.setup(rules,map);
    collision_=actor::host(local).collision();
    locomotionMap_=actor::host(local).locomotionMap();
    if(map["world"].getBool("async")){if(!reader)throw JsonError("world: client content reader required");streamedCollision_=std::make_unique<world::CollisionStream>(map["world"],std::move(reader),collision_);predicted_.pos=world::worldVector(map["spawns"][0],100000_fx);}
}
void Client::updateStreaming() {
    if(!streamedCollision_)return;
    auto radius=fxMax(32_fx,config_.motor.sprintSpeed*Real::fromRatio(256,config_.tickRate)+16_fx);
    Vec3 extent{radius,radius,radius};world::Bounds regions[2]={{predicted_.pos-extent,predicted_.pos+extent},{predicted_.pos-extent,predicted_.pos+extent}};
    for(const auto& actor:latest_.characters)if(actor.slot==latest_.localSlot)regions[1]={actor.pos-extent,actor.pos+extent};
    streamedCollision_->prepareRegions(regions);
}
// The buildings of the newest snapshot as colliders, with the server's ids and boxes (ActorHost::syncGridColliders).
void Client::syncGridColliders() {
    std::vector<uint32_t> now;
    for(const auto& o:latest_.grid)if(o.is(game::GridObject::kSolid)&&o.body.structure)now.push_back(actor::kGridColliderBase+o.entity.index);
    for(const uint32_t id:gridColliders_)if(!std::binary_search(now.begin(),now.end(),id))collision_.remove(id);
    for(const auto& o:latest_.grid) {
        if(!o.is(game::GridObject::kSolid)||!o.body.structure)continue;
        const uint32_t id=actor::kGridColliderBase+o.entity.index;
        if(const auto it=collision_.colliders().find(id);it!=collision_.colliders().end()) {
            if(it->second.bounds.min==o.body.min&&it->second.bounds.max==o.body.max)continue;
            collision_.remove(id);
        }
        collision_.add({id,{o.body.min,o.body.max}});
    }
    gridColliders_=std::move(now);
}
void Client::predict(const actor::Input& input) {
    // Never predict into a missing cell; keep authoritative pose until collision is available.
    const auto radius=config_.motor.sprintSpeed/Real::fromInt(config_.tickRate)+8_fx;
    Vec3 extent{radius,radius,radius};
    if(streamedCollision_&&!streamedCollision_->covers({predicted_.pos-extent,predicted_.pos+extent}))return;
    if(latest_.lastStanding.enabled&&latest_.lastStanding.divePhase!=3)return;   // skydive is server-driven: keep the authoritative pose
    if(predicted_.vehicle)return;   // a seated actor rides with its vehicle: the server drives the pose
    if(config_.locomotion)actor::moveActorModes(predicted_,predictedLocomotion_,input,config_.motor,*config_.locomotion,collision_,Real::fromRatio(1,config_.tickRate),config_.worldLimit,locomotionMap_.get());
    else actor::moveActor(predicted_,input,config_.motor,collision_,Real::fromRatio(1,config_.tickRate),config_.worldLimit);
    if(predicted_.health<=0)return;
    const Real height=actor::stanceHeight(predicted_,config_.motor);
    for(const auto& o:latest_.grid)if(o.is(game::GridObject::kSolid))
        actor::separateFromBody(predicted_.pos,o.body,height,config_.motor,collision_,config_.worldLimit);
}
bool Client::enableFailover(const std::string& worldId,uint32_t silenceMs,Dial next){
    if(sentHello_||dial_||!next||silenceMs<500||silenceMs>60000||!parseWorldId(worldId,worldId_))return false;
    silenceMs_=silenceMs;dial_=std::move(next);return true;
}
// GPU-TWIN: exempt — network connection lifecycle and wall-clock timers.
void Client::poll(uint64_t now) {
    if(retrySince_){
        if(now-*retrySince_<250)return;
        retrySince_=now;++retries_;
        auto next=dial_();
        if(!next)return;
        conn_=std::move(next);retrySince_.reset();lastProgress_=now;
    }
    if(dial_&&!lastProgress_)lastProgress_=now;
    conn_->update(now);
    if(!sentHello_&&conn_->state()==ConnState::Connected) {
        std::string s;Archive a(&s);Message type=dial_?Message::WorldHello:Message::Hello;
        header(a,type);a(content_);
        if(dial_){
            for(auto& byte:worldId_)a(byte);
            a(latest_.tick,latest_.ack);
        }
        conn_->send(bytes(s));sentHello_=true;
    }
    Bytes packet;
    for(int count=0;count<64&&conn_->recv(packet);++count) {
        Snapshot s;
        auto data=string(packet);bool ok=false;
        {Archive a(data);Message type{};header(a,type);
         if(a.ok()&&type==Message::SnapshotDelta&&data.size()>=9&&data.size()<=kMaxSnapshotBytes){auto records=delta_.decode(std::string_view(data).substr(9));ok=records&&recordsSnapshot(*records,s);}
         else ok=decodeSnapshot(packet,s);}
        if(!ok|| (latest_.localSlot&&(s.tick<=latest_.tick||s.localSlot!=latest_.localSlot||s.ack<latest_.ack)))continue;
        if(ready_&&s.ack>sequence_)continue;
        latest_=std::move(s);
        syncGridColliders();
        auto own=std::find_if(latest_.characters.begin(),latest_.characters.end(),[&](const auto& p){return p.slot==latest_.localSlot;});
        predicted_=*own;
        if(config_.locomotion){   // reconcile the mode machine too: the server's state, then the unacknowledged inputs
            actor::LocomotionBody l;Archive a(latest_.locomotion);actor::io(a,l);
            predictedLocomotion_=(!latest_.locomotion.empty()&&a.ok()&&!a.remaining()&&actor::valid(l))?l:actor::LocomotionBody{};
            if(latest_.locomotion.empty())predictedLocomotion_.life=predicted_.life;
        }
        if(!ready_)sequence_=latest_.ack;
        while(!pending_.empty()&&pending_.front().sequence<=latest_.ack)pending_.pop_front();
        for(const auto& input:pending_)predict(input);
        ready_=true;
        if(dial_)lastProgress_=now;
    }
    if(dial_&&(conn_->state()==ConnState::Closed||now-*lastProgress_>=silenceMs_)){
        // Keep only the confirmed floor. Never replay speculative fire/use after reconnect.
        conn_->close();ready_=sentHello_=false;retrySince_=now;
        delta_.reset();pending_.clear();sequence_=latest_.ack;
        for(const auto& actor:latest_.characters)if(actor.slot==latest_.localSlot)predicted_=actor;
    }
}
bool Client::submit(actor::Input input) {
    if(!ready_||!connected()||pending_.size()>=256||sequence_==UINT32_MAX)return false;
    input.sequence=sequence_+1;input.viewTick=latest_.tick;
    actor::Input validated;if(!actor::decodeInput(actor::command(latest_.localSlot,input),validated))return false;
    ++sequence_;pending_.push_back(input);conn_->send(inputPacket(input));
    predict(input);return true;
}
}
