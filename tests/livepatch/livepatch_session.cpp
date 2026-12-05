#include "engine/livepatch/LivePatchSession.h"
#include "engine/livepatch/PausedFrame.h"
#include "engine/livepatch/LivePatchSettingsAdapter.h"
#include <cstdlib>
#include <iostream>

using namespace aiverse::livepatch;
static void check(bool b) {if(!b){std::cerr<<"LivePatch invariant failed\n";std::abort();}}
struct TestVerifier final : Verifier {
    bool allow=false;
    unsigned calls=0;
    bool verify(const Envelope&,std::span<const std::uint8_t>)noexcept override {
        ++calls;return allow;
    }
};
struct BrokenAdapter final : Adapter {
    Mutation publishResult=Mutation::Indeterminate;
    Mutation rollbackResult=Mutation::Indeterminate;
    struct Change final : PreparedPatch {
        Mutation p,r;
        Change(Mutation publish,Mutation rollback):p(publish),r(rollback){}
        Mutation publish()noexcept override{return p;}
        Mutation rollback()noexcept override{return r;}
    };
    bool supports(Kind,std::string_view)const noexcept override{return true;}
    std::unique_ptr<PreparedPatch> prepare(const Envelope&,std::span<const std::uint8_t>)override{
        return std::make_unique<Change>(publishResult,rollbackResult);
    }
};
int main(){
    using R=Result;
    const Scope scope{std::string(40,'a'),std::string(64,'b'),std::string(32,'c'),7};
    Barrier b{scope,18452,true,true,true};
    auto running=b;running.paused=false;
    auto remote=b;remote.localAuthority=false;
    auto wrong=b;++wrong.scope.runtimeEpoch;
    auto nextTick=b;++nextTick.tick;
    auto busy=b;busy.ownerSafePoint=false;
    Session s;
    check(s.open(running)==R::UnsafeBarrier);
    check(s.open(remote)==R::UnsafeBarrier);
    check(s.open(b)==R::Ok);
    check(s.open(b)==R::WrongPhase);
    aiverse::lib::runtime::HotReload<int> live(10);
    SettingsAdapter<int> adapter(live,"visual.test",
        [](std::span<const std::uint8_t> v)->std::optional<int>{
            if(v.size()!=1)return {};
            return int(v[0]);
        },[](int v){return v<=100;});
    TestVerifier auth;
    Envelope patch{scope,std::string(32,'d'),std::string(64,'e'),0,b.tick,Kind::PresentationSettings,"visual.test"};
    const std::uint8_t value[]{42};
    check(s.stage(b,patch,value,auth,adapter)==R::Unauthorized);
    check(live.current()==10&&s.resumeAllowed());
    auth.allow=true;
    check(s.stage(wrong,patch,value,auth,adapter)==R::WrongScope);
    check(s.stage(nextTick,patch,value,auth,adapter)==R::StaleTick);
    check(s.stage(busy,patch,value,auth,adapter)==R::UnsafeBarrier);
    auto invalid=patch;invalid.target="../escape";
    check(s.stage(b,invalid,value,auth,adapter)==R::InvalidPatch);
    invalid=patch;invalid.kind=Kind::Material;
    check(s.stage(b,invalid,value,auth,adapter)==R::Unsupported);
    const std::uint8_t excessive[]{255};
    check(s.stage(b,patch,excessive,auth,adapter)==R::PrepareFailed);
    check(s.stage(b,patch,value,auth,adapter)==R::Ok);
    check(s.phase()==Phase::Staged&&!s.resumeAllowed()&&live.current()==10);
    check(s.preview(running,patch.patchId)==R::UnsafeBarrier);
    check(s.preview(b,"wrong")==R::WrongPatch);
    check(s.preview(b,patch.patchId)==R::Ok);
    check(s.phase()==Phase::Preview&&live.current()==42&&s.revision()==1);
    check(s.close(b)==R::WrongPhase);
    check(s.rollback(wrong,patch.patchId)==R::WrongScope);
    check(s.rollback(b,patch.patchId)==R::Ok);
    check(live.current()==10&&s.revision()==2&&s.resumeAllowed());
    check(s.stage(b,patch,value,auth,adapter)==R::StaleRevision);
    patch.baseRevision=2;
    check(s.stage(b,patch,value,auth,adapter)==R::DuplicatePatch);
    patch.patchId=std::string(32,'f');
    check(s.stage(b,patch,value,auth,adapter)==R::Ok);
    check(s.preview(b,patch.patchId)==R::Ok);
    check(s.accept(b,patch.patchId)==R::Ok);
    check(live.current()==42&&s.revision()==3&&s.resumeAllowed());
    patch.baseRevision=3;patch.patchId=std::string(32,'1');
    check(s.stage(b,patch,value,auth,adapter)==R::Ok);
    check(s.discard(b,patch.patchId)==R::Ok&&live.current()==42);
    check(s.stage(b,patch,value,auth,adapter)==R::DuplicatePatch);
    // Adapter failure: retain pause after indeterminate publication.
    BrokenAdapter broken;
    patch.patchId=std::string(32,'2');
    check(s.stage(b,patch,value,auth,broken)==R::Ok);
    check(s.preview(b,patch.patchId)==R::RecoveryRequired);
    check(!s.resumeAllowed()&&s.close(b)==R::RecoveryRequired);
    s.ownerResetConfirmed(); // test host certifies destroyed owner
    auto fresh=b;fresh.scope.sessionId=std::string(32,'3');
    check(s.open(fresh)==R::Ok);
    patch.scope=fresh.scope;patch.baseRevision=0;
    broken.publishResult=Mutation::Done;broken.rollbackResult=Mutation::Unchanged;
    check(s.stage(fresh,patch,value,auth,broken)==R::Ok);
    check(s.preview(fresh,patch.patchId)==R::Ok);
    check(s.rollback(fresh,patch.patchId)==R::RollbackFailed&&!s.resumeAllowed());
    check(s.accept(fresh,patch.patchId)==R::Ok);
    check(s.close(fresh)==R::Ok);
    const aiverse::markup::FrameKey before{7,18,1280,720},after{7,19,1280,720};
    check(matchesPausedRefresh(before,after,b.tick,b.tick));
    check(matchesPausedRefresh(before,after,0,0));
    check(!matchesPausedRefresh(before,before,b.tick,b.tick));
    check(!matchesPausedRefresh(before,after,b.tick,b.tick+1));
    check(!matchesPausedRefresh(before,after,{},b.tick));
    auto other=after;++other.epoch;
    check(!matchesPausedRefresh(before,other,b.tick,b.tick));
    other=after;++other.width;
    check(!matchesPausedRefresh(before,other,b.tick,b.tick));
    std::cout<<"LivePatch transaction checks passed\n";
}
