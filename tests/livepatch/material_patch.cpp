#include "engine/livepatch/MaterialPatch.h"
#include "engine/agent_bridge/ProposalAuth.h"
#include <cstdlib>
#include <iostream>

using namespace aiverse::livepatch;
using namespace aiverse::agent_bridge;
static void check(bool b){if(!b)std::abort();}
int main(){
    check(parseMaterialAddress("material:1:0:2").has_value());
    check(!parseMaterialAddress("material:1:0:2:3"));
    check(!parseMaterialAddress("material:01:0:2"));
    check(!parseMaterialAddress("material:1:0:65536"));
    const std::string raw=R"({"publication":"12","version":"4","baseColor":[0.2,0.3,0.4],"roughness":0.5,"metallic":0.6})";
    auto bytes=std::vector<std::uint8_t>(raw.begin(),raw.end());
    const auto candidate=parseMaterialCandidate(bytes,2);
    check(candidate&&candidate->identity.publication==12&&candidate->identity.version==4);
    MaterialState current{{12,4,2},{{.9f,.8f,.7f},.2f,.1f}};
    MaterialAdapter adapter(
        [&](MaterialAddress a)->std::optional<MaterialState>{
            if(a.type!=1||a.choice!=0||a.material!=2)return {};
            return current;
        },
        [&](MaterialAddress, aiverse::view::LiveAppearanceMaterialTarget id,const PbrValues& v){
            if(id.version!=current.identity.version||id.publication!=current.identity.publication)
                return Mutation::Unchanged;
            current.values=v;++current.identity.version;return Mutation::Done;
        });
    const auto hash=aiverse::pack::sha256(bytes.data(),bytes.size());
    const Scope scope{std::string(40,'a'),std::string(64,'b'),std::string(32,'c'),7};
    AuthenticatedProposal p{{scope,std::string(32,'d'),aiverse::pack::toHex(hash.data(),hash.size()),
        0,42,Kind::Material,"material:1:0:2"},std::string(32,'e'),{},0,bytes};
    const std::string token(64,'f');
    const auto now=std::uint64_t(std::time(nullptr));p.expires=now+90;
    const auto mac=aiverse::meta::enc::hmacSha256(token,proposalAuthMessage(p));
    p.mac=aiverse::pack::toHex(mac.data(),mac.size());
    check(verifyProposal(p,token,now));
    auto tampered=p;tampered.envelope.tick++;
    check(!verifyProposal(tampered,token,now));
    tampered=p;tampered.payload[0]^=1;
    check(!verifyProposal(tampered,token,now));
    check(!verifyProposal(p,token,p.expires));
    Session s;
    const Barrier barrier{scope,42,true,true,true};
    ProposalVerifier verifier(p,token);
    check(s.open(barrier)==Result::Ok);
    check(s.stage(barrier,p.envelope,p.payload,verifier,adapter)==Result::Ok);
    check(current.identity.version==4&&current.values.roughness==.2f);
    check(s.preview(barrier,p.envelope.patchId)==Result::Ok);
    check(current.identity.version==5&&current.values.roughness==.5f&&!s.resumeAllowed());
    check(s.rollback(barrier,p.envelope.patchId)==Result::Ok);
    check(current.identity.version==6&&current.values.roughness==.2f&&s.resumeAllowed());
    check(!adapter.prepare(p.envelope,p.payload)); // stale appearance revision
    std::cout<<"LivePatch material adapter checks passed\n";
}
