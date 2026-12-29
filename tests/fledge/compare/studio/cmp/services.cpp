// The same random calls for the old and the new services; prints all that plugins and callbacks get.
#include "engine/platform/Plugins.h"
#include "engine/platform/PluginJson.h"
#include "engine/services/Store.h"
#include "engine/services/Ads.h"
#include "engine/services/Analytics.h"
#include "engine/services/Social.h"
#include "engine/services/Push.h"
#include "engine/services/Links.h"
#include "engine/services/Consent.h"
#include "engine/services/Privacy.h"
#include "engine/services/MockPlugins.h"
#include <cstdio>
#include <cstdlib>
#include <random>
using namespace nemi; using namespace std;
static mt19937_64 g; static int R(int n){return int(g()%uint64_t(n));}
static bool mocks=false;
static string word(){ static const char* w[]={"gems","noads","com.x.noads","a","id","","x y","\"q\"","\\n","п\xd1\x80","\t","\x01z","mock-1","mock-2","connect","true","1","0","12abc","-5","banner","rewarded","app.x","%41+b"}; return w[R(24)]; }
static string num(){ static const char* n[]={"0","1","-1","990000","1.50","2e3","9007199254740993","0.1","-0.0","1e-7","123456789012"}; return n[R(11)]; }
static string val(int d);
static string obj(int d){ static const char* k[]={"id","productId","state","token","orderId","error","receipt","restored","title","description","price","priceMicros","currency","type","shown","rewarded","format","url","deferred","data","status","canRequestAds","personalized","optionsRequired","granted","value","name","language","country","unlocked","unlockTime","progress","playingThisGame","","a"};
 string s="{"; int n=R(9); for(int i=0;i<n;i++){ if(i)s+=","; s+=plugins::json::quote(k[R(35)])+":"+val(d+1);} return s+"}"; }
static string val(int d){ static const char* st[]={"purchased","restored","pending","cancelled","canceled","failed","notRequired","required","obtained","denied","authorized","notDetermined","restricted","subscription","non_consumable","nonConsumable"};
 switch(R(d>2?6:9)){case 0:return num();case 1:return R(2)?"true":"false";case 2:return "null";case 3:case 4:return plugins::json::quote(word());case 5:return string("\"")+st[R(16)]+"\"";case 6:return obj(d);default:{string s="[";int n=R(4);for(int i=0;i<n;i++){if(i)s+=",";s+=val(d+1);}return s+"]";}} }
static string doc(){ int k=R(10); if(k==0) return "{broken"; if(k==1) return ""; if(k<4){string s="[";int n=R(4);for(int i=0;i<n;i++){if(i)s+=",";s+=obj(1);}return s+"]";} return obj(0); }
static void P(const string& s){ fputs(s.c_str(),stdout); fputc('\n',stdout);} 
struct Fake:plugins::NativePlugin{ string n; Fake(string x):n(x){} void call(const string&m,const string&a,plugins::Reply r)override{ P(n+" < "+m+" "+a); if(m=="init"){r.ok();return;} if(R(5)==0) r.fail(R(3)?"no":"cancelled"); else r.ok(doc()); if(R(6)==0) plugins::emit(n,R(2)?"purchase":"link",doc()); if(R(9)==0){static const char*e[]={"loaded","failed","token","status","opened","app.pause","join"};plugins::emit(n,e[R(7)],doc());} } };
static string pur(const store::Purchase&p){return p.productId+"|"+to_string(int(p.state))+"|"+p.token+"|"+p.orderId+"|"+p.error+"|"+p.receipt+"|"+to_string(p.restored);}
int main(int c,char**v){ int from=atoi(v[1]),to=atoi(v[2]); mocks=c>3;
 int seed=from; g.seed(seed);
 { // one configuration for each process: the store and the ads keep theirs
  static const char* sect[]={"store","ads","analytics","social","push","links","consent","privacy"};
  static const char* fk[]={"appstore","admob","gameanalytics","steam","push","appsflyer","ump","att","facebook","deeplinks"};
  static const char* mk[]={"mock-store","mock-ads","mock-analytics","mock-social","mock-push","mock-links","mock-consent","mock-att"};
  string gm="{\"plugins\":{"; if(mocks){for(int i=0;i<8;i++)gm+=string(i?",":"")+"\""+mk[i]+"\":{\"prompt\":\""+(seed%2?"ready":"x")+"\",\"achievements\":{\"a\":{},\"id\":{}}}";} gm+="}";
  for(auto s:sect){ gm+=string(",\"")+s+"\":{\"x\":1"; if(string(s)=="store") gm+=",\"products\":[{\"id\":\"gems\"},{\"id\":\"noads\",\"type\":\"non_consumable\",\"ids\":\"com.x.noads\"},{\"id\":\"\"},{\"type\":3},{\"id\":\"a\",\"type\":\"subscription\",\"ids\":{\"linux\":\"L\",\"android\":\"A\"}}]"; if(string(s)=="analytics"&&seed%5==0) gm+=",\"consentRequired\":true"; if(!mocks&&R(3)==0) gm+=string(",\"providers\":")+(R(2)?"[\"nope\",\""+string(fk[R(10)])+"\"]":"\""+string(fk[R(10)])+"\""); gm+="}"; }
  gm+="}"; plugins::configureGame(gm);
  if(!mocks) for(auto n:fk) if(R(6)) plugins::registerPlugin(n,make_shared<Fake>(n));
 }
 for(int s=from;s<to;s++){ 
  store::onPurchase([](const store::Purchase&p){P("event "+pur(p));}); if(s==from){ links::onLink([](const links::Link&l){P("link "+l.url+"|"+l.source+"|"+to_string(l.deferred)+"|"+l.dataJson);}); social::onEvent([](const string&a,const string&b){P("social "+a+b);}); push::onEvent([](const string&a,const string&b){P("push "+a+b);}); plugins::addAnyListener([](const string&p,const string&a,const string&b){P("any "+p+a+b);}); }
  static const char* sets[][5]={{"NEMI_MOCK_STORE","","pending","cancelled","failed"},{"NEMI_MOCK_ADS","","fail","noreward","ok"},{"NEMI_MOCK_ATT","","denied","restricted","authorized"},{"NEMI_MOCK_CONSENT","","denied","outside","granted"},{"NEMI_MOCK_LINK","","x://a/b?c=1","","y:z"},{"NEMI_MOCK_DEFERRED_LINK","","x://d","","z"},{"NEMI_MOCK_PUSH_OPENED","","{\"a\":1.50}","bad","[1]"}};
  auto& e=sets[R(7)]; setenv(e[0],e[1+R(4)],1);
  auto ok=[](const char*n){return [n](bool o,const string&er){P(string(n)+to_string(o)+er);};};
  P("# "+to_string(s));
  switch(R(34)){
  case 0:{vector<string> ids;for(int i=R(4);i;i--)ids.push_back(word());store::products([](bool o,const vector<store::Product>&l,const string&er){P("products"+to_string(o)+er);for(auto&p:l)P(p.id+"|"+p.title+"|"+p.description+"|"+p.price+"|"+to_string(p.priceMicros)+"|"+p.currency+"|"+to_string(int(p.type)));},ids);break;}
  case 1:case 2:store::purchase(word(),[](const store::Purchase&p){P("bought "+pur(p));});break;
  case 3:store::restore([](bool o,const vector<store::Purchase>&l,const string&er){P("restore"+to_string(o)+er);for(auto&p:l)P(pur(p));});break;
  case 4:{store::Purchase p;p.productId=word();p.token=word();store::finish(p,ok("finish"));break;}
  case 5:P(to_string(int(store::typeOf(word())))+store::provider()+ads::provider()+social::provider()+push::provider()+consent::provider()+privacy::provider());break;
  case 6:ads::preload(ads::Format(R(3)));break;
  case 7:case 8:ads::show(ads::Format(R(3)),[](const ads::ShowResult&r){P("show "+to_string(r.shown)+to_string(r.rewarded)+r.error);},word());break;
  case 9:ads::showBanner(R(2));break; case 10:ads::setEnabled(R(3));P(to_string(ads::ready(ads::Format(R(3)))));break;
  case 11:analytics::event(word(),doc());break;
  case 12:{optional<double>x;static const double xs[]={0,1.5,-2,1e6,0.25,-0.0};if(R(2))x=xs[R(6)];analytics::design(word(),doc(),x);break;}
  case 13:{optional<int64_t>x;if(R(2))x=int64_t(g());analytics::progression(analytics::Progression(R(3)),R(4)?word()+":"+word()+"::"+word()+":d":"::",doc(),x);break;}
  case 14:{static const double xs[]={0,1.5,-2,1e6,0.25};analytics::resource(analytics::Flow(R(2)),word(),xs[R(5)],word(),word(),doc());break;}
  case 15:analytics::purchase(word(),int64_t(g()>>8),word(),word(),word(),doc(),doc());break;
  case 16:analytics::setUserId(word());analytics::setUserProperty(word(),word());analytics::flush();break;
  case 17:analytics::deferredLink([](const string&u){P("deferred "+u);});P(analytics::cleanFields(doc()));break;
  case 18:social::user([](const social::User&u){P("user "+u.id+"|"+u.name+"|"+u.language+"|"+u.country+"|"+to_string(u.ok)+u.error);});break;
  case 19:social::unlock(word(),ok("unlock"));social::progress(word(),R(5),R(5));break;
  case 20:social::achievements([](bool o,const vector<social::Achievement>&l,const string&er){P("ach"+to_string(o)+er);for(auto&a:l)P(a.id+"|"+a.name+"|"+a.description+"|"+to_string(a.unlocked)+"|"+to_string(mocks?0:a.unlockTime)+"|"+to_string(a.progress));});break;
  case 21:{static const double xs[]={0,1.5,-2,1e6,0.25};string w=word();if(R(2))social::setStat(w,xs[R(5)]);else social::addStat(w,xs[R(5)]);social::stat(w,[](bool o,double x){P("stat"+to_string(o)+to_string(x));});break;}
  case 22:social::friends([](bool o,const vector<social::Friend>&l,const string&er){P("friends"+to_string(o)+er);for(auto&f:l)P(f.id+"|"+f.name+"|"+f.state+"|"+to_string(f.playingThisGame)+"|"+f.status);});break;
  case 23:R(5)?social::setPresence(word(),word()):social::clearPresence();break;
  case 24:R(2)?social::overlay(word()):social::invite(word(),word());break;
  case 25:push::requestPermission([](bool x){P("perm"+to_string(x));});push::token([](const string&t){P("token "+t);});break;
  case 26:case 27:{push::Local n;n.id=word();n.title=word();n.body=word();n.delay=(R(9000)-1000)/7.0;n.category=word();n.tag=word();n.data=doc();n.repeat=R(3);push::schedule(n,ok("sched"));break;}
  case 28:switch(R(5)){case 0:push::cancel(word());break;case 1:push::cancelCategory(word());break;case 2:push::cancelTag(word());break;case 3:push::cancelAll();break;default:push::setBadge(R(9));}break;
  case 29:links::initial([](const links::Link&l){P("initial "+l.url+"|"+l.source+"|"+l.dataJson);});break;
  case 30:for(int i=0;i<20;i++){string u;for(int k=R(12);k;k--){static const char*t[]={":","/","//","?","&","=","#","%41","%4","%zz","+","a","game","x y","%2F","п"};u+=t[R(16)];}auto p=links::parse(u);string q=u+" -> "+p.scheme+"|"+p.host+"|"+p.path;for(auto&[a,b]:p.query)q+="|"+a+"="+b;P(q);}break;
  case 31:R(2)?consent::request([](const consent::Result&r){P("consent "+string(consent::name(r.status))+to_string(r.canRequestAds)+to_string(r.personalized)+to_string(r.privacyOptionsRequired)+r.error);},R(2)):consent::showOptions([](const consent::Result&r){P("options "+string(consent::name(r.status))+to_string(r.personalized)+r.error);});break;
  case 32:privacy::requestTracking([](privacy::Tracking t){P(string("track ")+privacy::name(t));});break;
  default:if(mocks){static const char*nm[]={"mock-push","mock-social","mock-links","mock-store","mock-att","mock-ads"};static const char*me[]={"pending","fire","open","join","restore","lifecycle","status","what","init"};string p=nm[R(6)],m=me[R(9)];plugins::call(p,m,m=="lifecycle"?"{\"event\":\"ready\"}":m=="init"?"{\"prompt\":\"ready\"}":"{\"id\":"+plugins::json::quote(word())+",\"url\":\"u"+to_string(R(4))+"\"}",[](const plugins::Result&r){P("raw "+to_string(r.ok)+r.data+r.error);});}else privacy::refreshTracking({});
  }
  plugins::pump(); plugins::pump(); }
 if(mocks) for(auto&l:services::mockAnalyticsLog()) P(l);
}
