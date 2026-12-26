#include "demos/mechanics520/Runtime.h"
#include "tests/AlwaysCheck.h"
#include "engine/net/LockstepMode.h"
#include "engine/net/Protocol.h"
#include "engine/net/Rollback.h"
#include <cmath>
#include <iostream>
#include <set>

namespace {
// A scene change creates a new Simulation. Audit every instance before its first input.
void checkSceneAccess(lab::Runtime& run) {
    auto& sim=run.simulation();
#ifdef __EMSCRIPTEN__
    // Only the web host omits the audit. Native tests must catch a missing runtime opt-in.
    sim.setAccessAudit(true);
#endif
    NEMI_TEST_CHECK(sim.accessAudit() && sim.commandAccess());
}

// The scene lists its solids without a device: enough of them, all finite and near the paved place.
std::vector<nemi::demo::Piece> render(const lab::Runtime& run) {
    auto pieces=run.picture().pieces;
    NEMI_TEST_CHECK(pieces.size() > 20 && pieces.size() < 600);
    for (const auto& piece : pieces) {
        for (float v : piece.world.m) NEMI_TEST_CHECK(std::isfinite(v));
        for (int axis=0;axis<3;++axis) NEMI_TEST_CHECK(std::abs(piece.world.at(axis,3)) < 14);
        NEMI_TEST_CHECK(piece.paint.alpha >= 0 && piece.paint.alpha <= 1);
    }
    return pieces;
}
bool same(const std::vector<nemi::demo::Piece>& a,const std::vector<nemi::demo::Piece>& b) {
    return std::equal(a.begin(),a.end(),b.begin(),b.end(),[](const auto& x,const auto& y) {
        return x.solid==y.solid && x.paint.rgb==y.paint.rgb && std::equal(std::begin(x.world.m),std::end(x.world.m),std::begin(y.world.m));
    });
}

// Compare the visible result of a late authoritative frame with on-time input.
// No packets or network state enter the browser demo.
void lateFrame(int index,int widget,bool cow) {
    using namespace nemi;
    lab::Runtime live, predicted;
    for (auto* run : {&live,&predicted}) {
        NEMI_TEST_CHECK(run->start(index));
        checkSceneAccess(*run);
        if (widget==1) {
            run->pulse(0,0);
            if (&run->current()==&lab::glyph) run->pulse(1,0);
            for (int i=0;i<150;++i) run->step();
        }
    }
    auto& host=live.simulation();
    auto& remote=predicted.simulation();
    const auto start=host.tick();
    // Capture the semantic command emitted by InputFlow, never reconstruct a device binding.
    std::vector<Command> actions;
    host.setCommandSink([&](Command&& c) {
        c.tick=start;
        c.seq=100;
        actions.push_back(std::move(c));
        return start;
    });
    live.pulse(2,widget);
    host.setCommandSink(nullptr);
    NEMI_TEST_CHECK(actions.size()==1);
    host.submit(actions.front());
    live.step();
    live.step();
    net::SessionConfig config;
    config.incrementalWorldSnapshots=cow;
    const auto ignore=[](auto,const auto&) {};
    net::RollbackSession session(remote,config,{2},ignore,ignore);
    auto [server,client]=net::makeLoopbackPair({45,3,2026});
    const auto data=net::encode(net::TickBatchMsg{host.tick(),start,2,actions});
    server->send(data);
    server->send(data);
    net::Bytes packet;
    client->update(34);
    NEMI_TEST_CHECK(!client->recv(packet));
    NEMI_TEST_CHECK(session.update(.034,34)==2);
    NEMI_TEST_CHECK(live.status(false)!=predicted.status(false));
    client->update(55);
    for (int i=0;i<2;++i) {
        NEMI_TEST_CHECK(client->recv(packet));
        ByteReader reader(packet.data(),packet.size());
        net::TickBatchMsg frame;
        NEMI_TEST_CHECK(net::Msg(reader.u8())==net::Msg::TickBatch &&
                           net::decode(reader,frame) && reader.atEnd());
        session.confirm(frame.first,frame.count,frame.commands);
        NEMI_TEST_CHECK(session.update(0.,55)==0);
        NEMI_TEST_CHECK(!session.broken() && session.confirmedNext()==host.tick());
        NEMI_TEST_CHECK(session.stats().rollbacks==1 && session.stats().resimulatedTicks==2);
        NEMI_TEST_CHECK(live.status(false)==predicted.status(false));
        NEMI_TEST_CHECK(live.status(true)==predicted.status(true));
    }
    // Continue through movement, decay and double playback after correction.
    for (int i=0;i<150;++i) {
        session.confirm(remote.tick(),1,{});
        live.step();
        NEMI_TEST_CHECK(session.update(1./60,72+17*i)==1);
        NEMI_TEST_CHECK(remote.tick()==host.tick() && predicted.status(false)==live.status(false));
    }
    NEMI_TEST_CHECK(host.accessViolations().empty() && remote.accessViolations().empty());
}

void exercise(int index,int device) {
    lab::Runtime run;
    NEMI_TEST_CHECK(!run.start(-1));
    NEMI_TEST_CHECK(run.start(index));
    checkSceneAccess(run);
    const auto& sim = run.simulation();
    const auto initial = run.status(false);
    NEMI_TEST_CHECK(!initial.empty() && initial != run.status(true));
    run.pulse(-1,0);
    run.pulse(4,1);
    run.pulse(device,14);
    run.pulse(device,-1);
    NEMI_TEST_CHECK(run.status(false)==initial && index==run.index());
    run.cancel();
    auto shown=render(run);
    NEMI_TEST_CHECK(same(shown,render(run)));
    auto advance = [&](int widget) {
        run.pulse(device,widget);
        for (int i=0;i<180;++i) run.step();
        NEMI_TEST_CHECK(sim.accessViolations().empty());
        auto next=render(run);
        NEMI_TEST_CHECK(!same(shown,next)); // every command changes the picture
        shown=std::move(next);
        return run.status(false);
    };
    auto first = advance(0);
    NEMI_TEST_CHECK(first!=initial);
    if (&run.current()==&lab::glyph) first=advance(0);
    const auto second = advance(1);
    NEMI_TEST_CHECK(second!=first);
    if (&run.current()==&lab::chronos) NEMI_TEST_CHECK(second.find("Vault open")!=std::string::npos);
    if (&run.current()==&lab::glyph) NEMI_TEST_CHECK(second=="Gate open");
    if (&run.current()==&lab::fold) NEMI_TEST_CHECK(advance(0).starts_with("Crossing denied"));
    run.pulse(device,0);
    run.pulse(device,2);
    checkSceneAccess(run);
    NEMI_TEST_CHECK(run.simulation().tick()==0 && run.status(false)==initial);
    run.step();
    NEMI_TEST_CHECK(run.simulation().accessViolations().empty());
    run.pulse(device,0);
    const int next = (index+1)%int(lab::exhibits.size());
    run.pulse(device,next+3);
    checkSceneAccess(run);
    NEMI_TEST_CHECK(run.index()==next && run.simulation().tick()==0);
    run.step();
    lab::Runtime clean;
    NEMI_TEST_CHECK(clean.start(next));
    checkSceneAccess(clean);
    clean.step();
    NEMI_TEST_CHECK(clean.status(false)==run.status(false));
}
}
int main() {
    std::set<std::string> ids;
    for (int i=0;i<int(lab::exhibits.size());++i) {
        std::cout << lab::exhibits[i]->id << std::endl;
        NEMI_TEST_CHECK(ids.emplace(lab::exhibits[i]->id).second);
        for (int device=0;device<4;++device) exercise(i,device);
        if (nemi::net::lockstepSupported()) {
            for (int widget : {0,1})
                for (bool cow : {false,true}) lateFrame(i,widget,cow);
        }
    }
    if (nemi::net::lockstepSupported())
        std::cout << "44 delayed and duplicate TickBatch scenarios passed" << std::endl;
}
