// prestige-layers: layered prestige graph over BigFloat values (capability I2).
#include <aiverselib/mechanics/prestige/Persistence.h>
#include <aiverselib/mechanics/prestige/PrestigeData.h>
#include <iostream>
#include <map>
#include <stdexcept>
using namespace aiverse::lib::mechanics;
using aiverse::lib::strategy::BigFloat;
#define CHECK(x) do{if(!(x))throw std::runtime_error(std::string(__FILE__)+":"+std::to_string(__LINE__)+": " #x);}while(false)

static BigFloat F(const char* s){auto v=BigFloat::parse(s);CHECK(v);return *v;}

static const char* kGraph=R"({"layers":[
  {"id":"run"},
  {"id":"prestige","currency":"stars","source":"run.cash","threshold":"1e6","gain":"root","root":2,"resets":["run"],
   "keep":[{"layer":"run","value":"autobuy","after":2}]},
  {"id":"ascension","currency":"souls","source":"prestige.stars","threshold":100,"gain":"log10","scale":"2",
   "resets":["run","prestige"],"keep":[{"layer":"prestige","value":"@resets"},{"layer":"prestige","value":"*","after":3}]}]})";

// Minimal NativeState stand-in with the members runtime::storeBytes/loadBytes use.
struct FakeNativeState{std::map<std::string,std::vector<int64_t>> arrays;};

static PrestigeGraph graph(){std::string error;auto g=prestigeFromJson(aiverse::Json::parse(kGraph),&error);if(!g)throw std::runtime_error(error);return *g;}

static void validation(){
    std::string error;
    auto bad=[&](const char* text){return !prestigeFromJson(aiverse::Json::parse(text),&error);};
    CHECK(bad(R"({"layers":[]})"));
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"p","currency":"s","source":"p.x","threshold":1}]})"));          // source not lower
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"p","currency":"s","source":"run.c","threshold":1,"resets":["p"]}]})")); // resets itself
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"p","currency":"s","source":"run.c","threshold":0}]})"));        // threshold
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"run","currency":"s","source":"run.c","threshold":1}]})"));      // duplicate
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"p","currency":"s","source":"run.c","threshold":1,"keep":[{"layer":"run"}]}]})")); // keep without reset
    CHECK(bad(R"({"layers":[{"id":"run","resets":["run"]}]})"));
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"p","currency":"s","source":"run.c","threshold":1,"gain":"exp"}]})"));
    CHECK(bad(R"({"layers":[{"id":"run"},{"id":"p","currency":"s","source":"run.c","threshold":1,"colour":1}]})"));
    CHECK(!bad(kGraph));
}

static void resets(){
    auto g=graph();auto s=g.initial();
    CHECK(g.add(s,"run","cash",F("4e6"))&&g.add(s,"run","autobuy",BigFloat{1})&&g.add(s,"run","workers",BigFloat{12}));
    CHECK(!g.add(s,"run","cash",F("-5e6")));                       // values never go negative
    CHECK(!g.pending(s,"run")&&!g.prestige(s,"run").ok);           // layer 0 is the run
    auto before=s;auto low=g.prestige(s,"ascension");CHECK(!low.ok&&s==before); // below threshold: untouched
    CHECK(g.pending(s,"prestige")->text()=="2e0");                 // sqrt(4e6/1e6)
    auto r=g.prestige(s,"prestige");
    CHECK(r.ok&&r.gained.text()=="2e0"&&r.dropped==std::vector<std::string>{"run"});
    CHECK(g.value(s,"run","cash").zero()&&g.value(s,"run","autobuy").zero()&&g.value(s,"run","workers").zero()); // autobuy kept only after 2 resets
    CHECK(g.value(s,"prestige","stars").text()=="2e0"&&s.layers[1].resets==1);
    // Second prestige reaches the milestone: autobuy survives, everything else in the run drops.
    CHECK(g.add(s,"run","cash",F("9e6"))&&g.add(s,"run","autobuy",BigFloat{1})&&g.add(s,"run","workers",BigFloat{3}));
    r=g.prestige(s,"prestige");
    CHECK(r.ok&&r.gained.text()=="3e0"&&g.value(s,"prestige","stars").text()=="5e0"&&s.layers[1].resets==2);
    CHECK(g.value(s,"run","autobuy").text()=="1e0"&&g.value(s,"run","workers").zero()&&g.value(s,"run","cash").zero());
    // Huge values: gain far beyond int64 and BigNumber's 4104 digits.
    CHECK(g.add(s,"run","cash",F("1e9006")));
    CHECK(g.prestige(s,"prestige").gained.text()=="1e4500");
    // Ascension: drops run and prestige values but keeps the prestige counter.
    CHECK(g.pending(s,"ascension")->text()=="8.998e3");            // floor(2*(log10(1e4500/100)+1))
}

static void ascension(){
    auto g=graph();auto s=g.initial();
    CHECK(g.set(s,"prestige","stars",F("1e10"))&&g.add(s,"run","cash",BigFloat{7}));s.layers[1].resets=1;
    CHECK(g.pending(s,"ascension")->text()=="1.8e1");              // floor(2*(log10(1e10/100)+1)) = 18
    auto r=g.prestige(s,"ascension");
    CHECK(r.ok&&r.gained.text()=="1.8e1"&&(r.dropped==std::vector<std::string>{"run","prestige"}));
    CHECK(g.value(s,"prestige","stars").zero()&&g.value(s,"run","cash").zero()&&s.layers[1].resets==1&&s.layers[2].resets==1);
    // After three ascensions the whole prestige layer is kept.
    for(int i=0;i<2;++i){CHECK(g.set(s,"prestige","stars",F("1e4")));CHECK(g.prestige(s,"ascension").ok);}
    CHECK(s.layers[2].resets==3&&g.value(s,"prestige","stars").text()=="1e4"&&g.value(s,"ascension","souls").text()=="3e1");
}

static void persistence(){
    auto g=graph();auto s=g.initial();
    CHECK(g.add(s,"run","cash",F("1.25e-3"))&&g.set(s,"prestige","stars",F("9.87654321e123456789")));s.layers[2].resets=4;
    auto bytes=savePrestige(g,s,3);CHECK(!bytes.empty());
    PrestigeState copy;CHECK(loadPrestige(g,bytes,copy,3)&&copy==s);
    CHECK(!loadPrestige(g,bytes,copy,4)&&!loadPrestige(g,bytes+"x",copy,3)&&!loadPrestige(g,bytes.substr(0,bytes.size()-1),copy,3));
    std::string error;auto other=prestigeFromJson(aiverse::Json::parse(R"({"layers":[{"id":"run"}]})"),&error);CHECK(other);
    CHECK(!loadPrestige(*other,bytes,copy,3));                     // layer count must match
    FakeNativeState native;CHECK(storePrestige(native,"prestige",g,s,3));PrestigeState restored;CHECK(restorePrestige(native,"prestige",g,restored,3)&&restored==s);
    // JSON snapshot round trip (tools, MCP).
    auto json=prestigeStateToJson(g,s);auto back=prestigeStateFromJson(g,json,&error);CHECK(back&&*back==s);
    CHECK(!prestigeStateFromJson(g,aiverse::Json::parse(R"({"nope":{}})"),&error));
}

static void determinism(){
    auto g=graph();
    auto play=[&]{auto s=g.initial();for(int tick=1;tick<=2000;++tick){
        CHECK(g.add(s,"run","cash",*BigFloat{tick}.pow(3)));
        if(tick%97==0)g.prestige(s,"prestige");
        if(tick%601==0)g.prestige(s,"ascension");}
        return savePrestige(g,s);};
    auto a=play(),b=play();CHECK(!a.empty()&&a==b);
}

int main(){
    try{validation();resets();ascension();persistence();determinism();
        std::cout<<"Prestige layers: validation, layered resets with keep rules, huge gains, save/load and determinism OK\n";}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
