#include "example_meta.h"
int main() {
    using namespace nemi::meta;
    auto config=ServiceConfig::parse(nemi::Json::parse(R"({"economy":{"version":1,"assets":{"gold":{"cap":1000}}},"extensions":{"initial":{"gold":10}}})"));
    nemi::Json database;int64_t revision=0;
    Service server(kits::example_meta(),config,{},[&](int64_t expected,const nemi::Json& next){
        if(revision!=expected)return false;
        database=next;revision=next.getInt("revision");return true;
    });
    auto reply=server.execute({"demo",false},{"profile","create","register",nemi::Json::object()},100);
    return !reply.result||database["profiles"]["demo"]["balances"].getInt("gold")!=10;
}
