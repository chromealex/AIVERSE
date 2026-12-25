// GPU-TWIN: exempt — network control and a few small messages per tick.
#include "Commander.h"
#include "Wire.h"
#include "engine/net/LockstepMode.h"
#include "engine/sim/Simulation.h"
#include <algorithm>

namespace aiverse::net::authority {
using namespace wire;
namespace {
void io(Archive& a,MatchHeader& h){a(h.seed,h.tickRate,h.snapshotRate,h.tick,h.bytes,h.slot);}
Bytes packet(Message type,const std::string& body={}){std::string s;Archive a(&s);wire::header(a,type);return bytes(s+body);}
std::string commandBytes(const Command& c){ByteWriter w;writeCommand(w,c);return std::string(w.buf.begin(),w.buf.end());}
}

bool decodeOrder(const std::string& data,Command& out) {
    if(data.size()<=kHeaderBytes||data.size()>kMaxOrderBytes)return false;
    ByteReader r(reinterpret_cast<const uint8_t*>(data.data())+kHeaderBytes,data.size()-kHeaderBytes);
    out=readCommand(r);
    return r.ok()&&r.atEnd()&&out.units.size()<=kMaxOrderUnits&&out.args.size()<=32&&
        out.type!=kSetSeatController&&out.type!=kLiveEditCommand&&!actor::ActorHost::ownsCommand(out);
}

void CommandFeed::executed(Simulation& sim,uint32_t tick,bool watched) {
    if(!watched) {staged_.clear();frames_.clear();checksums_.clear();return;}
    frames_.push_back({tick,std::move(staged_)});
    staged_.clear();
    if(sim.tick()%sim.tickRate()==0)checksums_[sim.tick()]=sim.checksum();
    while(checksums_.size()>2*kCommanderSilenceSeconds)checksums_.erase(checksums_.begin());
}
std::vector<Bytes> CommandFeed::takeFrames() {
    std::vector<Bytes> out;
    std::string body;
    const auto flush=[&]{if(!body.empty())out.push_back(packet(Message::Frames,body));body.clear();};
    for(const Frame& f:frames_) {
        ByteWriter w;w.u32(f.tick);w.u32(uint32_t(f.commands.size()));
        body.append(w.buf.begin(),w.buf.end());
        for(const Command& c:f.commands)body+=commandBytes(c);
        if(body.size()>kMatchPartBytes)flush();
    }
    flush();
    frames_.clear();
    return out;
}
std::vector<Bytes> CommandFeed::match(Simulation& sim,uint8_t slot,uint32_t snapshotRate) {
    const std::string state=sim.serialize();
    if(state.empty()||state.size()>kMaxMatchBytes)return {};
    MatchHeader h{sim.config().seed,sim.tickRate(),snapshotRate,sim.tick(),uint32_t(state.size()),slot};
    std::string head;Archive a(&head);io(a,h);
    std::vector<Bytes> out{packet(Message::Match,head)};
    for(size_t at=0;at<state.size();at+=kMatchPartBytes)out.push_back(packet(Message::MatchPart,state.substr(at,kMatchPartBytes)));
    return out;
}
CommandFeed::Verdict CommandFeed::confirm(uint32_t tick,uint64_t checksum) const {
    const auto it=checksums_.find(tick);
    return it==checksums_.end()?Verdict::Unknown:it->second==checksum?Verdict::Ok:Verdict::Differs;
}

Commander::Commander(const Json& rules,const Json& map,std::unique_ptr<Conn> connection)
    : conn_(std::move(connection)),content_(contentId(rules,map)) { requireLockstepMode(); }
Commander::~Commander(){detach();}
void Commander::detach(){if(sim_)sim_->setCommandSink({});sim_=nullptr;}

void Commander::poll(uint64_t now) {
    conn_->update(now);
    if(!sentHello_&&conn_->state()==ConnState::Connected) {
        std::string body;Archive a(&body);a(content_);
        conn_->send(packet(Message::CommanderHello,body));sentHello_=true;
    }
    Bytes message;
    while(conn_->recv(message)) {
        const std::string data=string(message);
        Archive a(data);Message type{};wire::header(a,type);
        if(!a.ok())continue;
        if(type==Message::Match) {
            MatchHeader h;io(a,h);
            if(!a.ok()||a.remaining()||!h.slot||!h.bytes||h.bytes>kMaxMatchBytes||h.tickRate<1||h.tickRate>120||h.snapshotRate<1||h.snapshotRate>h.tickRate){conn_->close();return;}
            header_=h;state_.clear();state_.reserve(h.bytes);frames_.clear();receiving_=true;
        } else if(type==Message::MatchPart&&receiving_) {
            if(data.size()-kHeaderBytes>header_.bytes-state_.size()){conn_->close();return;}
            state_.append(data,kHeaderBytes);
            if(state_.size()==header_.bytes){receiving_=false;reload_=ready_;ready_=true;}
        } else if(type==Message::Frames) {
            ByteReader r(reinterpret_cast<const uint8_t*>(data.data())+kHeaderBytes,data.size()-kHeaderBytes);
            while(r.ok()&&!r.atEnd()) {
                Frame f;f.tick=r.u32();
                const uint32_t count=r.u32();
                if(count>100000){conn_->close();return;}
                for(uint32_t i=0;i<count&&r.ok();++i)f.commands.push_back(readCommand(r));
                // Ticks before the state are part of it; after it none may be missing.
                const uint32_t next=frames_.empty()?(sim_&&!reload_&&!receiving_?sim_->tick():header_.tick):frames_.back().tick+1;
                if(!r.ok()||f.tick>next){conn_->close();return;}
                if(f.tick==next)frames_.push_back(std::move(f));
            }
        }
    }
}
bool Commander::load(std::string* error) {
    reload_=false;clock_=0;alpha_=0;
    const bool ok=sim_->deserialize(state_,error);
    state_.clear();state_.shrink_to_fit();
    return ok;
}
bool Commander::attach(Simulation& sim,std::string* error) {
    if(!ready_||sim_)return false;
    sim_=&sim;
    if(!load(error)){sim_=nullptr;return false;}
    sim.bindSession(WorldRole::LockstepPeer,[this](Command&& c)->uint32_t {
        if(!connected())return 0;
        c.tick=0;c.seq=0;c.player=header_.slot;
        const std::string body=commandBytes(c);
        Command checked;
        if(!decodeOrder(std::string(kHeaderBytes,'\0')+body,checked))return 0;
        conn_->send(packet(Message::Order,body));
        return sim_->tick()+uint32_t(frames_.size())+1;
    });
    return true;
}
int Commander::update(double seconds) {
    if(!sim_)return 0;
    if(reload_) {
        ++restarts_;
        if(!load(nullptr)){conn_->close();return 0;}
    }
    // Ticks come in groups of one snapshot interval. Keep one group and a little more in hand; run faster while more waits.
    const double rate=header_.tickRate,hold=rate/header_.snapshotRate+2,ahead=double(frames_.size())-hold;
    const double speed=ahead>rate?8:std::clamp(1+ahead*0.05,0.75,2.0);
    clock_+=std::min(seconds,0.25)*rate*speed;
    int steps=0;
    while(clock_>=1&&!frames_.empty()&&steps<64) {
        Frame f=std::move(frames_.front());frames_.pop_front();
        for(auto& c:f.commands){c.tick=f.tick;sim_->injectSessionFrame(std::move(c));}
        sim_->step();
        clock_-=1;++steps;
        if(sim_->tick()%header_.tickRate==0) {
            std::string body;Archive a(&body);uint32_t tick=sim_->tick();uint64_t checksum=sim_->checksum();a(tick,checksum);
            conn_->send(packet(Message::Confirm,body));
        }
    }
    clock_=std::min(clock_,1.0);
    alpha_=float(clock_);
    return steps;
}
}
