#include "engine/meta/Service.h"
#ifdef NEMI_META_SELECTED_HEADER
#include NEMI_META_SELECTED_HEADER
#endif
#include <iostream>
#include <random>
// Trusted subprocess protocol. The HTTP host constructs identity/authority/time from its session.
int main(int argc,char** argv) {
    if(argc!=2) {std::cerr<<"Usage: nemi_meta_service service.json\n";return 2;}
    try {
        auto config=nemi::meta::ServiceConfig::parse(nemi::Json::parseFile(argv[1]));
        std::string line;
        while(std::getline(std::cin,line)) {
            try {
                auto input=nemi::Json::parse(line); std::random_device entropy;
                nemi::meta::Service service(
#ifdef NEMI_META_SELECTED_FACTORY
                    NEMI_META_SELECTED_FACTORY(),
#endif
                    config,input["state"],{},[&](int64_t total) {
                    return std::uniform_int_distribution<int64_t>(1,total)(entropy);
                });
                auto req=input["request"];
                nemi::meta::ServiceRequest request{req.getStr("service"),req.getStr("action"),req.getStr("operation"),req["arguments"]};
                auto reply=service.execute({input.getStr("player"),input.getBool("authority")},request,input.getInt("now",-1));
                auto out=nemi::Json::object(); out.set("code",nemi::Json::number(int64_t(reply.result.code))); out.set("detail",nemi::Json::string(reply.result.detail)); out.set("data",reply.data); out.set("state",service.save());
                std::cout<<out.dump(-1)<<std::endl;
            } catch(const std::exception& e) { auto out=nemi::Json::object(); out.set("code",nemi::Json::number(int64_t(nemi::meta::Code::Invalid))); out.set("detail",nemi::Json::string(e.what())); std::cout<<out.dump(-1)<<std::endl; }
        }
    } catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
