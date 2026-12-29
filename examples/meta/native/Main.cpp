// This target deliberately lives outside engine/. It needs no Lua, GPU or RTS match.
#include "engine/meta/Service.h"
#include "engine/meta/Client.h"
#include <iostream>
int main() {
    using namespace nemi::meta;
    // In the game host: read JSON using platform::readContentFile.
    const auto economy=nemi::Json::parse(R"({"assets":{"gold":{"cap":1000}},"offers":{"gift":{"reward":{"gold":10}}}})");
    // Commit is optional only for a disposable offline demo; use atomic CAS storage in production.
    Economy meta(economy,"demo");
    if(!meta.run("buy",nemi::Json::parse(R"({"id":"gift"})"),0,"first-gift")) return 1;
    std::cout<<meta.profile().balances.at("gold")<<'\n';
    auto all=nemi::Json::parse(R"({"extensions":{"liveops":{"offline":{"mine":{"maxAway":3600,"interval":10,"tiers":[{"gold":2}]}}}}})");
    all.set("economy",economy);
    Service service(ServiceConfig::parse(all));
    auto reply=service.execute({"demo",false},{"profile","create","register",nemi::Json::object()},0);
    if(!reply.result || service.view("demo",0).getStr("player")!="demo") return 2;
    auto mine=nemi::Json::parse(R"({"id":"mine"})");
    if(!service.execute({"demo",true},{"offline","checkpoint","init-mine",mine},0).result) return 3;
    if(!service.execute({"demo",false},{"offline","claim","claim-mine",mine},10).result) return 4;
    if(service.view("demo",10)["profile"]["balances"].getInt("gold")!=2) return 5;
    RemoteBackend backend([&](const ServiceRequest& request,Backend::Callback callback) {
        callback(service.execute({"demo",false},request,10));
    });
    Client client(backend);
    if(!client.begin(requests::buy("gift","native-client-gift"))) return 6;
    client.pump();
    if(client.pending()||!client.reply().result) return 7;
    if(service.view("demo",10)["profile"]["balances"].getInt("gold")!=12) return 8;
    return 0;
}
