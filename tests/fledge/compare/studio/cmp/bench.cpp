#include "engine/services/Telemetry.h"
#include "engine/services/Analytics.h"
#include "engine/services/Store.h"
#include "engine/platform/Plugins.h"
#include <chrono>
#include <cstdio>
#include <filesystem>
using namespace nemi; using C=std::chrono::steady_clock;
struct Q:plugins::NativePlugin{ void call(const std::string&,const std::string&,plugins::Reply r)override{r.ok("[{\"productId\":\"gems\",\"price\":\"$1\",\"priceMicros\":990000,\"currency\":\"USD\",\"title\":\"Gems\"}]");} };
template<class F> void run(const char*n,int k,F f){ double best=1e9; for(int r=0;r<5;r++){auto a=C::now();for(int i=0;i<k;i++)f(i);best=std::min(best,std::chrono::duration<double>(C::now()-a).count()/k*1e9);} std::printf("%s %.0f ns\n",n,best); }
int main(int,char**v){ std::filesystem::remove_all(v[1]); telemetry::setStorageDir(v[1]); telemetry::setOptIn(true); telemetry::Config c; c.endpoint="https://e/r"; telemetry::Session s(c,{}, {}, {});
 run("frame",1000000,[&](int i){s.frame(16+i%5);}); double t=0; run("update",20000,[&](int){t+=1e-5;s.update(t,{});}); run("status",300,[&](int){s.statusJson();});
 plugins::configureGame("{\"analytics\":{\"providers\":\"q\"},\"store\":{\"providers\":\"q\",\"products\":[{\"id\":\"gems\"},{\"id\":\"noads\"}]}}"); plugins::registerPlugin("q",std::make_shared<Q>());
 run("event",20000,[&](int){analytics::event("level_done","{\"level\":3,\"time\":12.5,\"hero\":\"mage\"}");plugins::pump();}); run("products",10000,[&](int){store::products([](bool,const auto&,const auto&){});plugins::pump();plugins::pump();}); }
