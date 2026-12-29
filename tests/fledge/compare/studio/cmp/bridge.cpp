#include "engine/agent_bridge/DeviceClient.h"
#include <random>
#include <iostream>
using namespace nemi; using namespace std; using namespace agent_bridge;
static mt19937_64 g; static int R(int n){return int(g()%uint64_t(n));}
static pack::HttpCall last; static function<void(pack::HttpReply)> answer; static bool stack_=true;
namespace nemi::pack { bool httpRequest(const HttpCall& c, std::function<void(HttpReply)> done){ if(!stack_)return false; last=c; answer=done; cout<<"> "<<c.url<<" "<<(c.headers.size()>1?c.headers[1].second:"")<<" "<<c.body.substr(0,900)<<" "<<c.timeoutMs<<" "<<c.maxReplyBytes<<"\n"; return true; } }
static string hexs(int n,char base=0){string s;for(int i=0;i<n;i++)s+=base?base:"0123456789abcdef"[R(16)];return s;}
static string noise(){static const char*w[]={"","a","é\n\x01","\"x\"","queued","ABCD-2345","abcd2345 ","../x","code:door","{\"code\":1}","https://x"};return w[R(11)];}
static Json junk(){switch(R(7)){case 0:return Json{};case 1:return Json::number(int64_t(R(9)-3));case 2:return Json::number(R(9)*.5);case 3:return Json::fromBool(R(2));case 4:return Json::array();case 5:return Json::object();default:return Json::string(noise());}}
int main(int c,char**v){ int from=atoi(v[1]),to=atoi(v[2]);
 for(int s=from;s<to;s++){ g.seed(s); chrono::fake_clock::s=100; DeviceClient d; stack_=true; answer={}; string session=hexs(32),token=hexs(64); int64_t t0=time(nullptr);
  if(R(2))d.setCodeSink([](const string&id,const string&sha,const string&b,string*why){cout<<"sink "<<id<<sha.substr(0,4)<<b.size()<<"\n";if(R(3)==0){*why="bad";return false;}return true;});
  markup::FrameKey key{};key.epoch=uint64_t(1+R(5));key.serial=uint64_t(1+R(5));key.width=key.height=9; auto cur=key; uint64_t tick=uint64_t(R(100)); optional<uint64_t> ct=tick;
  string patch;
  for(int i=0;i<60;i++){
   switch(R(14)){
    case 0:cout<<"code "<<DeviceClient::pairingCode(noise()).value_or("-")<<"\n";break;
    case 1:{string o=noise();static const char*x[]={"https://1.2.3.4:55 /","https://a.b/","http://a","https://a:123456","https://a:","https://-a","https://a_b"};cout<<"origin "<<d.setOrigin(R(2)?x[R(7)]:o)<<d.origin()<<"\n";break;}
    case 2:case 3:cout<<"pair "<<d.pair(R(4)?"abcd-2345":R(2)?hexs(32):noise())<<"\n";break;
    case 4:case 5:cout<<"send "<<d.send(key,tick,R(9)?"fix é \"it\"\n":"",{1,2,3,uint8_t(R(255))},{4,5})<<"\n";break;
    case 6:case 12:case 13:chrono::fake_clock::s+=R(4);cout<<"fetch "<<d.fetchProposal(cur,ct)<<"\n";break;
    case 7:if(d.proposalReady()){static const char*st[]={"accepted","rolled_back","failed"};d.finishProposal(d.proposalId(),st[R(3)],R(2)?"preview":"",R(2)?"r":"");}break;
    case 8:{livepatch::Envelope e;e.patchId=hexs(32);e.kind=livepatch::Kind(R(11));e.target="look:a";cout<<"local "<<d.recordLocalPatch(e,vector<uint8_t>(size_t(R(5)),7),R(4)?"accepted":"odd")<<"\n";break;}
    case 9:cout<<"state "<<d.fetchPatchState(R(5)?patch.empty()?hexs(32):patch:noise())<<"\n";break;
    case 10:cout<<"relaunch "<<d.uploadRelaunch(string(size_t(R(9)),'x'))<<"\n";break;
    case 11:if(R(20)==0)d.disconnect();if(R(6)==0)d.forgetFrame();if(R(8)==0)cur.serial++;else if(R(2))cur=key;if(R(8)==0)ct.reset();else ct=tick;stack_=R(20)!=0;if(R(9)==0)cout<<"restore "<<d.restore(session,R(5)?token:"x",R(5)?7:0)<<"\n";break;
    default:break;
   }
   chrono::fake_clock::s+=R(3); if(answer&&R(4)){ auto a=answer;answer={}; pack::HttpReply r; r.status=200; const string url=last.url.substr(last.url.rfind("/v1/")+4); Json q=Json::parse(last.body);
     if(R(9)==0){static const int st[]={0,0,0,400,401,403,413,429,500};r.status=st[R(9)];r.timeout=R(2);static const char*er[]={"","bad certificate","SSL","no route","Handshake"};r.error=er[R(5)];}
     Json o=Json::object();
     if(url=="pair"){o.set("session",Json::string(session));o.set("device_token",Json::string(token));o.set("build",Json::string(NEMI_BRIDGE_BUILD));o.set("project",Json::string(NEMI_BRIDGE_PROJECT));o.set("expires",Json::number(int64_t(99)));}
     else if(url=="feedback")o.set("feedback_id",q["feedback_id"]);
     else if(url=="receipt"){o.set("patch_id",q["patch_id"]);o.set("status",q["status"]);}
     else if(url=="local-patch"||url=="relaunch")o.set("patch_id",q["patch_id"]);
     else if(url=="patch-state"){o.set("patch_id",q["patch_id"]);o.set("carry_over",Json::object());o.set("x",Json::number(int64_t(R(9))));}
     else if(url=="module"){o.set("patch_id",q["patch_id"]);o.set("sha256",q["sha256"]);o.set("module",Json::string(R(6)?"AAEC":R(2)?"":"***"));}
     else if(url=="patches"){o=Json::array();for(int k=R(4);k;k--){Json e=Json::object();patch=hexs(32);e.set("feedback",Json::string(R(6)?d.lastFeedback():noise()));e.set("status",Json::string(R(6)?"queued":"done"));e.set("id",Json::string(R(9)?patch:noise()));o.push(e);} if(R(20)==0)o=Json::object();}
     else if(url=="patch"){ AuthenticatedProposal p; string body=R(3)?"{\"code\":\""+hexs(64)+"\"}":noise()+"x"; p.payload.assign(body.begin(),body.end()); p.feedback=d.lastFeedback(); p.expires=uint64_t(t0+60); p.envelope.scope={NEMI_BRIDGE_BUILD,NEMI_BRIDGE_PROJECT,d.session(),key.epoch}; p.envelope.patchId=q.getStr("patch_id"); auto h=pack::sha256(p.payload.data(),p.payload.size()); p.envelope.payloadSha256=pack::toHex(h.data(),h.size()); p.envelope.tick=tick; p.envelope.kind=R(3)?livepatch::Kind::Logic:livepatch::Kind(R(11)); p.envelope.target=R(6)?"code:door":"look:a"; if(p.envelope.kind==livepatch::Kind::Logic||R(9)==0){if(R(3)==0)p.options.push_back("preview");if(R(3)==0)p.options.push_back("relaunch");if(R(12)==0)p.options.push_back("preview");}
       if(R(20)==0)p.expires+=100; auto m=meta::enc::hmacSha256(d.deviceToken(),proposalAuthMessage(p)); p.mac=pack::toHex(m.data(),m.size()); if(R(15)==0)p.mac[5]=p.mac[5]=='0'?'1':'0'; if(R(20)==0)for(char&x:p.mac)x=char(toupper(x));
       Json e=Json::object(),sc=Json::object(); sc.set("buildSha",Json::string(NEMI_BRIDGE_BUILD));sc.set("projectHash",Json::string(NEMI_BRIDGE_PROJECT));sc.set("sessionId",Json::string(d.session()));sc.set("runtimeEpoch",Json::number(int64_t(key.epoch)));if(R(20)==0)sc.set("runtimeEpoch",junk());
       e.set("scope",sc);e.set("tick",R(20)?Json::number(int64_t(tick)):Json::number(double(tick)+.5));e.set("baseRevision",R(25)?Json::number(int64_t(0)):junk());e.set("patchId",Json::string(p.envelope.patchId));e.set("target",Json::string(R(20)?p.envelope.target:noise()));e.set("payloadSha256",Json::string(p.envelope.payloadSha256));e.set("kind",Json::string(R(25)?string(kindName(p.envelope.kind)):noise()));
       o.set("envelope",e);o.set("feedback_id",Json::string(p.feedback));o.set("status",Json::string("proposal_only"));o.set("requires_local_approval",Json::fromBool(true));o.set("payload",Json::string(meta::enc::base64(p.payload.data(),p.payload.size())));o.set("mac",Json::string(p.mac));o.set("expires",Json::number(int64_t(p.expires)));
       if(R(2))o.set("note",Json::string(R(2)?noise():string(1022,'n')+"éé\t"));if(!p.options.empty()){Json z=Json::array();for(auto&w:p.options)z.push(Json::string(w));o.set("options",z);}else if(R(15)==0)o.set("options",junk());
     }
     if(o.isObject()&&R(12)==0){static const char*k[]={"patch_id","status","session","expires","feedback_id","mac","payload","requires_local_approval","options","note","build","carry_over","sha256","module"};o.set(k[R(14)],junk());}
     r.body=o.dump(R(2)?-1:1); if(R(40)==0)r.body=r.body.substr(0,r.body.size()/2); a(r); }
   d.update(cur,ct);
   cout<<d.status()<<"|"<<d.hint()<<"|"<<d.queued()<<d.busy()<<d.paired()<<d.proposalReady()<<d.receiptPending()<<d.takeAuthRejected()<<"|"<<d.proposalDescription()<<"|"<<d.proposalNote()<<"|"<<d.proposalId()<<"|"<<d.lastFeedback()<<d.expires()<<d.secondsSinceSend()<<d.offers("relaunch")<<d.proposalOptions().size()<<(d.proposalPayload()?d.proposalPayload()->size():0)<<(d.patchStateFor(patch)?d.patchStateFor(patch)->dump(-1):"")<<"\n";
  } } }
