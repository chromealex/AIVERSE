#include "engine/meta/Service.h"
#include <iostream>
int main(int argc,char** argv) {
    if(argc!=3) { std::cerr<<"Usage: nemi_meta_validate economy|boards|chats|service file.json\n"; return 2; }
    try {
        const std::string why=nemi::meta::wrongDefinitions(argv[1],nemi::Json::parseFile(argv[2]));
        if(why.empty()) { std::cout<<"valid\n"; return 0; }
        std::cerr<<why<<'\n';
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; }
    return 1;
}
