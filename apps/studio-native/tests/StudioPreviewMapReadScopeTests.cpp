#include "apps/editor/core/PreviewMapReadScope.h"
#include "tests/TestCheck.h"
#include <chrono>
#include <iostream>

using namespace aiverse::editor;
namespace fs=std::filesystem;
int main(){
    const auto root=fs::temp_directory_path()/("aiverse-preview-scope-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(root/"maps"/"nested");
    struct Cleanup{fs::path p;~Cleanup(){std::error_code e;fs::remove_all(p,e);}} cleanup{root};
    std::ofstream(root/"maps"/"a.json")<<"map";
    std::ofstream(root/"maps"/"a.r16")<<"abcd";
    std::ofstream(root/"secret.json")<<"secret";
    std::ofstream(root/"maps"/"nested"/"b.json")<<"b";
    auto rejected=[](auto fn){try{fn();}catch(const std::exception&){return true;}return false;};
    PreviewMapReadScope reader(root,7);
    auto map=reader.mapPath("maps/a.json");
    AIVERSE_TEST_CHECK(reader.read(map)=="map");
    AIVERSE_TEST_CHECK(reader.read(reader.sidecarPath(map,"maps/a.r16"))=="abcd");
    AIVERSE_TEST_CHECK(rejected([&]{reader.read(map);}));
    for(const auto* p:{"../secret.json","maps/../secret.json","/etc/passwd","C:/secret.json","maps\\a.json","secret.json","maps/a.r16","maps/missing.json"})
        AIVERSE_TEST_CHECK(rejected([&]{reader.mapPath(p);}));
    AIVERSE_TEST_CHECK(rejected([&]{reader.sidecarPath(map,"../secret.json");}));
    AIVERSE_TEST_CHECK(rejected([&]{reader.sidecarPath(map,(root/"secret.json").string());}));
    AIVERSE_TEST_CHECK(reader.mapPath("maps/nested/b.json").filename()=="b.json");
    std::error_code error;
    fs::create_symlink(root/"secret.json",root/"maps"/"link.json",error);
    if(!error)AIVERSE_TEST_CHECK(rejected([&]{reader.mapPath("maps/link.json");}));
    error.clear();
    fs::create_directory_symlink(root,root/"maps"/"outside",error);
    if(!error)AIVERSE_TEST_CHECK(rejected([&]{reader.mapPath("maps/outside/secret.json");}));
    std::cout<<"Studio preview map read scope PASS\n";
}
