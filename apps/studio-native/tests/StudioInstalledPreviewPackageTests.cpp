#include "apps/editor/core/StudioInstalledPreviewPackage.h"
#include "tests/TestCheck.h"
#include <chrono>
#include <iostream>
using namespace aiverse;
using namespace aiverse::editor;
int main(){
    const auto root=fs::temp_directory_path()/("aiverse-preview-loader-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    const auto dir=root/"fixture-sdk";
    fs::create_directories(dir);
    struct Cleanup{fs::path path;~Cleanup(){std::error_code e;fs::remove_all(path,e);}} cleanup{root};
    const auto write=[](const fs::path& p,const std::string& s){std::ofstream f(p,std::ios::binary);f<<s;if(!f)throw std::runtime_error("Fixture write failed");};
    const auto reject=[](auto fn){try{fn();}catch(const std::exception&){return true;}return false;};
    const std::string body="<h1>Test</h1>";
    Json info=Json::object(),preview=Json::object(),files=Json::object();
    info.set("id",Json::string("fixture-sdk"));info.set("version",Json::string("1.0.0"));
    preview.set("abi",Json::string("aiverse-studio-preview-1"));
    preview.set("entry",Json::string("preview.html"));preview.set("picking",Json::fromBool(false));
    info.set("preview",preview);files.set("preview.html",Json::string(studioPreviewPackageDigest(body)));info.set("files",files);
    write(dir/"preview.html",body);write(dir/"plugin.json",info.dump());
    const auto installed=readInstalledStudioPreviewPackage(root,"fixture-sdk");
    AIVERSE_TEST_CHECK(installed.body==body&&!installed.picking&&installed.version=="1.0.0");
    AIVERSE_TEST_CHECK(installed.bodyDigest==studioPreviewPackageDigest(body));
    for(const auto* id:{"..","../fixture-sdk","/fixture-sdk","fixture-sdk/../fixture-sdk","con","aux.txt","COM1"})
        AIVERSE_TEST_CHECK(reject([&]{readInstalledStudioPreviewPackage(root,id);}));
    write(dir/"preview.html","<h1>Altered</h1>");
    AIVERSE_TEST_CHECK(reject([&]{readInstalledStudioPreviewPackage(root,"fixture-sdk");}));
    write(dir/"preview.html",body);
    info.member("preview").set("entry",Json::string("../other.html"));write(dir/"plugin.json",info.dump());
    AIVERSE_TEST_CHECK(reject([&]{readInstalledStudioPreviewPackage(root,"fixture-sdk");}));
    info.set("preview",preview);info.member("preview").set("picking",Json::fromBool(true));
    write(dir/"plugin.json",info.dump());
    auto updated=readInstalledStudioPreviewPackage(root,"fixture-sdk");
    AIVERSE_TEST_CHECK(updated.picking&&updated.manifestDigest!=installed.manifestDigest);
    std::cout<<"Installed Studio preview package PASS\n";
}
