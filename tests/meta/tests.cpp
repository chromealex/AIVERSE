// The game services against what the C++ that they took the place of answered (story.json: 193 requests to all parts, their answers and
// the state after them), one purse without the services, and stores that say no. More tests of the rules: tests/fledge/modules/meta_test.fdg.
#include "engine/meta/Client.h"
#include "engine/meta/Service.h"
#include <iostream>
#include <stdexcept>
using namespace nemi;
using namespace nemi::meta;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::string("line ")+std::to_string(__LINE__)+": " #x); } while(false)

// The same value for comparing: fields in order, and without empty objects, which the C++ made for parts that a player had not used.
static Json sorted(const Json& v) {
    if (v.isArray()) { Json out=Json::array(); for (const auto& x:v.items()) out.push(sorted(x)); return out; }
    if (!v.isObject()) return v;
    std::map<std::string,Json> order;
    for (const auto& [k,x]:v.members()) if (auto y=sorted(x); !y.isObject()||y.size()) order[k]=std::move(y);
    Json out=Json::object(); for (auto& [k,x]:order) out.set(k,x);
    return out;
}
static bool same(const Json& a,const Json& b) { return sorted(a).dump(-1)==sorted(b).dump(-1); }

static void story(const Json& told) {
    auto parts=modules::all(); modules::world(parts);
    Json stored=Json::object(); int64_t commits=0;
    Service service(parts,ServiceConfig::parse(told["definitions"]),{},[&](int64_t expected,const Json& next) {
        if (next.getInt("revision")!=expected+1||expected!=commits) return false;
        ++commits; stored=next; return true;
    },[](int64_t){return int64_t(1);});
    size_t n=0;
    for (const auto& s:told["steps"].items()) {
        ++n;
        const Principal who{s[0].str(),s[1].boolean()};
        const auto before=service.save().dump(-1);
        const auto reply=service.execute(who,{s[3].str(),s[4].str(),s[5].str(),s[6]},s[2].integer());
        const bool good=bool(reply.result);
        if (int64_t(reply.result.code)!=s[7].integer()||(good&&!same(reply.data,s[8])))
            throw std::runtime_error("step "+std::to_string(n)+" "+s[3].str()+"/"+s[4].str()+": "+std::to_string(int(reply.result.code))+" "+reply.result.detail+" "+reply.data.dump(-1));
        if (!good&&service.save().dump(-1)!=before) throw std::runtime_error("a refused request changed the state");
    }
    CHECK(n==193); CHECK(same(service.save(),told["state"])); CHECK(same(stored,service.save()));
    Service again(parts,ServiceConfig::parse(told["definitions"]),service.save());
    CHECK(again.save()==service.save()); CHECK(again.view("a",90000)==service.view("a",90000));
}

static void purse() {
    const auto rules=Json::parse(R"({"assets":{"gold":{"cap":1000},"sword":{"cap":1}},"offers":{"sword":{"cost":{"gold":100},"reward":{"sword":1},"limit":1}}})");
    const auto sword=Json::parse(R"({"id":"sword"})");
    Economy e(rules,"p"); CHECK(e.profile().player=="p"&&e.profile().revision==0);
    CHECK(e.transact("start",{},{{"gold",200}})); CHECK(e.run("buy",sword,0,"buy")); CHECK(e.profile().balances.at("gold")==100);
    CHECK(e.run("buy",sword,0,"buy").code==Code::Duplicate); CHECK(e.run("buy",sword,0,"buy2").code==Code::Unavailable);
    const auto before=e.save(); CHECK(e.transact("much",{{"gold",101}},{}).code==Code::Insufficient); CHECK(e.transact("no",{},{{"missing",1}}).code==Code::Invalid);
    CHECK(e.run("dance",sword,0,"x").code==Code::Unsupported); CHECK(e.save()==before);
    Economy restored(rules,e.save()); CHECK(restored.run("buy",sword,0,"buy").code==Code::Duplicate);
    Economy closed(rules,e.save(),[](int64_t,const Json&){return false;}); CHECK(closed.transact("more",{},{{"gold",1}}).code==Code::Conflict); CHECK(closed.save()==before);
    for (const char* bad:{R"({"offers":{"x":{"reward":{"unknown":1}}}})",R"({"assets":{"x":{"cap":1.5}}})",R"({"offres":{}})"}) CHECK(!wrongDefinitions("economy",Json::parse(bad)).empty());
    bool threw=false; try { Economy(rules,Json::parse(R"({"player":7})")); } catch(const std::exception&) {threw=true;} CHECK(threw);
}

// What a store or the numbers of a host do wrong must not reach the state, and exceptions of the host stay away from Fledge.
static void hosts(const Json& told) {
    const auto config=ServiceConfig::parse(told["definitions"]);
    Service open(config); CHECK(open.execute({"p",false},{"profile","create","c",Json::object()},1).result);
    const auto chest=Json::parse(R"({"id":"chest"})"); const auto before=open.save();
    CHECK(open.execute({"p",false},{"loot","open","l",chest},1).result.code==Code::Unavailable);
    Service angry(config,before,{},[](int64_t)->int64_t{throw std::runtime_error("no numbers");});
    const auto reply=angry.execute({"p",false},{"loot","open","l",chest},1);
    CHECK(reply.result.code==Code::Invalid&&reply.result.detail=="no numbers"); CHECK(angry.save()==before);
    for (const bool throws:{false,true}) {
        Service closed(config,before,[&](int64_t,const Json&){ if(throws) throw std::runtime_error("disk"); return false; },[](int64_t){return int64_t(1);});
        CHECK(!closed.execute({"p",false},{"loot","open","l",chest},1).result); CHECK(closed.save()==before);
    }
    OfflineBackend backend; bool called=false;
    backend.request({"chat","send","op",Json::object()},[&](ServiceReply r){called=true; CHECK(r.result.code==Code::Unsupported);}); CHECK(!called); backend.pump(); CHECK(called);
}

int main(int argc,char** argv) {
    try {
        CHECK(argc==2); const auto told=Json::parseFile(argv[1]);
        story(told); purse(); hosts(told); std::cout<<"meta tests passed\n";
    } catch(const std::exception& e) {std::cerr<<e.what()<<'\n'; return 1;}
}
