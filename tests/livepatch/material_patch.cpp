#include "engine/livepatch/MaterialPatch.h"
#include "engine/livepatch/TextureAuto.h"
#include "engine/render/CameraPng.h"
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
    // Synthetic owner proves the async transaction ordering, not GPU execution.
    const std::string graphText=R"({"publication":"12","version":"6","graph":{"version":1,"size":16,"nodes":[{"id":"c","op":"color","inputs":[],"properties":{"value":[0.2,0.3,0.4]}}],"outputs":{"color":"c"}}})";
    auto graphBytes=std::vector<std::uint8_t>(graphText.begin(),graphText.end());
    check(parseTextureCandidate(graphBytes,2).has_value());
    auto invalidGraph=graphText;
    invalidGraph.replace(invalidGraph.find("\"op\":\"color\""),12,"\"op\":\"imageAsset\"");
    check(!parseTextureCandidate(std::vector<std::uint8_t>(invalidGraph.begin(),invalidGraph.end()),2));
    int polls=0,publications=0,rollbacks=0,releases=0;
    TextureGraphAdapter graphAdapter([&](MaterialAddress,const TextureCandidate&){
        return std::make_unique<TexturePreparation>(
            [&]{return ++polls>=2?Preparation::Ready:Preparation::Pending;},
            [&]{++publications;return Mutation::Done;},
            [&]{++rollbacks;return Mutation::Done;},
            [&]{++releases;});
    });
    AuthenticatedProposal graphProposal{{scope,std::string(32,'1'),{},2,42,Kind::Texture,"material:1:0:2"},
        std::string(32,'e'),{},now+90,graphBytes};
    auto sign=[&](AuthenticatedProposal& proposal) {
        const auto digest=aiverse::pack::sha256(proposal.payload.data(),proposal.payload.size());
        proposal.envelope.payloadSha256=aiverse::pack::toHex(digest.data(),digest.size());
        const auto signature=aiverse::meta::enc::hmacSha256(token,proposalAuthMessage(proposal));
        proposal.mac=aiverse::pack::toHex(signature.data(),signature.size());
    };
    sign(graphProposal);
    ProposalVerifier graphVerifier(graphProposal,token);
    check(s.stage(barrier,graphProposal.envelope,graphProposal.payload,graphVerifier,graphAdapter)==Result::Ok);
    check(s.preview(barrier,graphProposal.envelope.patchId)==Result::Preparing);
    check(publications==0&&!s.resumeAllowed()&&s.phase()==Phase::Staged);
    check(s.preview(barrier,graphProposal.envelope.patchId)==Result::Ok);
    check(publications==1&&releases==0&&s.phase()==Phase::Preview);
    check(s.rollback(barrier,graphProposal.envelope.patchId)==Result::Ok);
    check(rollbacks==1&&releases==1&&s.resumeAllowed()&&s.revision()==4);
    graphProposal.envelope.patchId=std::string(32,'2');graphProposal.envelope.baseRevision=4;
    sign(graphProposal);polls=0;
    check(s.stage(barrier,graphProposal.envelope,graphProposal.payload,graphVerifier,graphAdapter)==Result::Ok);
    check(s.preview(barrier,graphProposal.envelope.patchId)==Result::Preparing);
    check(s.discard(barrier,graphProposal.envelope.patchId)==Result::Ok);
    check(publications==1&&rollbacks==1&&releases==2&&s.resumeAllowed());
    check(chooseTextureRoute(true,true,16,1)==TextureRoute::Cpu);
    check(chooseTextureRoute(true,true,256,2)==TextureRoute::Gpu);
    check(chooseTextureRoute(true,false,256,2)==TextureRoute::Cpu);
    check(chooseTextureRoute(false,true,256,2)==TextureRoute::Refused);
    check(chooseTextureRoute(true,true,512,32)==TextureRoute::Refused);
    check(chooseTextureRoute(true,true,0,1)==TextureRoute::Refused);
    const auto graph=aiverse::Json::parse(R"({"version":1,"size":16,"nodes":[{"id":"c","op":"color","inputs":[],"properties":{"value":[0.2,0.3,0.4]}},{"id":"a","op":"constant","inputs":[],"properties":{"value":0.5}}],"outputs":{"color":"c","ao":"a"}})");
    const auto set=evaluateCpuTextureSet(graph);
    check(set.images.size()==2&&set.program.outputs.begin()->first=="ao");
    check(set.images[0].width==16&&set.images[0].height==16&&set.images[0].rgba.size()==1024);
    check(set.images[0].rgba[0]==128&&set.images[1].rgba[0]==51&&set.images[1].rgba[3]==255);
    CpuTextureJob job;
    check(job.start(graph));
    auto wait=[&] {
        const auto until=std::chrono::steady_clock::now()+std::chrono::seconds(5);
        auto state=Preparation::Pending;
        while(state==Preparation::Pending&&std::chrono::steady_clock::now()<until) {
            state=job.poll();
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        return state;
    };
    check(wait()==Preparation::Ready);
    auto baked=job.take();check(baked&&baked->images[1].rgba==set.images[1].rgba);
    check(!job.take());
    check(job.start(graph));job.cancel();check(!job.take());
    // Real PNG bytes from the existing encoder, decoded by the real
    // bounded raster decoder; this does not exercise GPU upload.
    std::vector<std::uint8_t> rgba(16*16*4,255),png;
    rgba[0]=23;rgba[1]=45;rgba[2]=67;
    check(aiverse::render::cameraEncodePngRgba8(16,16,rgba,png));
    auto makePacket=[&](const std::string& header,const std::vector<std::uint8_t>& body) {
        std::vector<std::uint8_t> out(ImportedTextureMagic.begin(),ImportedTextureMagic.end());
        auto n=std::uint32_t(header.size());
        for(unsigned shift=0;shift<32;shift+=8)out.push_back(std::uint8_t(n>>shift));
        out.insert(out.end(),header.begin(),header.end());
        out.insert(out.end(),body.begin(),body.end());return out;
    };
    const auto len=std::to_string(png.size());
    const std::string header="{\"publication\":\"12\",\"version\":\"6\",\"maps\":[{\"output\":\"color\",\"bytes\":"+len+"}]}";
    auto packet=makePacket(header,png);
    auto imported=parseTextureCandidate(packet,2);
    check(imported&&imported->imported&&imported->identity.material==2);
    const auto decoded=decodeImportedTextureSet(*imported->imported);
    check(decoded.program.size==16&&decoded.program.outputs.begin()->first=="color"&&decoded.images[0].rgba==rgba);
    auto truncated=packet;truncated.pop_back();
    check(!parseImportedTexture(truncated,2));
    auto trailing=packet;trailing.push_back(0);
    check(!parseImportedTexture(trailing,2));
    const auto duplicateHeader="{\"publication\":\"12\",\"version\":\"6\",\"maps\":[{\"output\":\"color\",\"bytes\":"+len+"},{\"output\":\"color\",\"bytes\":"+len+"}]}";
    auto doublePng=png;doublePng.insert(doublePng.end(),png.begin(),png.end());
    check(!parseImportedTexture(makePacket(duplicateHeader,doublePng),2));
    const auto badOutput="{\"publication\":\"12\",\"version\":\"6\",\"maps\":[{\"output\":\"../file\",\"bytes\":"+len+"}]}";
    check(!parseImportedTexture(makePacket(badOutput,png),2));
    rgba[3]=0;std::vector<std::uint8_t> alphaPng;
    check(aiverse::render::cameraEncodePngRgba8(16,16,rgba,alphaPng));
    auto alphaSource=*imported->imported;
    alphaSource.maps[0].encoded.assign(reinterpret_cast<const char*>(alphaPng.data()),alphaPng.size());
    bool rejected=false;
    try{(void)decodeImportedTextureSet(alphaSource);}catch(const std::invalid_argument&){rejected=true;}
    check(rejected);
    std::cout<<"LivePatch material adapter checks passed\n";
}
