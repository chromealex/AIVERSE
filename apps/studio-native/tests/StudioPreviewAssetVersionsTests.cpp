#include "apps/studio-native/StudioPreviewAssetVersions.h"
#include "apps/studio-native/StudioProjectAssetPath.h"
#include "tests/TestCheck.h"
#include <chrono>
#include <fstream>
#include <iostream>

using namespace aiverse::studio;
namespace fs=std::filesystem;
int main(){
    const auto root=fs::temp_directory_path()/("aiverse-preview-versions-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(root/"content");
    struct Cleanup{fs::path p;~Cleanup(){std::error_code e;fs::remove_all(p,e);}} cleanup{root};
    const auto model=root/"content"/"model.glb",texture=root/"content"/"base.png";
    std::ofstream(model)<<"model";
    std::ofstream(texture)<<"texture";
    StudioPreviewAssetVersions versions;
    AIVERSE_TEST_CHECK(versions.observe(root,"content/model.glb"));
    AIVERSE_TEST_CHECK(versions.observe(root,"content/base.png"));
    AIVERSE_TEST_CHECK(versions.observe(root,"materials.json"));
    AIVERSE_TEST_CHECK(versions.current()&&versions.size()==3);
    AIVERSE_TEST_CHECK(versions.observe(root,"content/model.glb")&&versions.size()==3);
    auto queued=versions;
    std::ofstream(texture,std::ios::app)<<"new";
    AIVERSE_TEST_CHECK(!versions.current()&&!queued.current());
    AIVERSE_TEST_CHECK(!versions.observe(root,"content/base.png"));
    StudioPreviewAssetVersions fresh;
    AIVERSE_TEST_CHECK(fresh.observe(root,"content/base.png")&&fresh.current());
    fs::remove(texture);
    AIVERSE_TEST_CHECK(!fresh.current());
    StudioPreviewAssetVersions absent;
    AIVERSE_TEST_CHECK(absent.observe(root,"materials.json")&&absent.current());
    std::ofstream(root/"materials.json")<<"{}";
    AIVERSE_TEST_CHECK(!absent.current());
    StudioPreviewAssetVersions timestamp;
    AIVERSE_TEST_CHECK(timestamp.observe(root,"content/model.glb"));
    fs::last_write_time(model,fs::last_write_time(model)+std::chrono::seconds(10));
    AIVERSE_TEST_CHECK(!timestamp.current());
    for(const auto* name:{"../secret","/secret","content/../secret","C:/secret","content\\secret","content"})
        AIVERSE_TEST_CHECK(!fresh.observe(root,name));
    std::error_code error;
    fs::create_symlink(model,root/"content"/"link.glb",error);
    if(!error)AIVERSE_TEST_CHECK(!fresh.observe(root,"content/link.glb"));
    StudioPreviewAssetVersions bounded;
    for(size_t i=0;i<bounded.maxDependencies;++i)
        AIVERSE_TEST_CHECK(bounded.observe(root,"content/missing-"+std::to_string(i)));
    AIVERSE_TEST_CHECK(!bounded.observe(root,"content/overflow")&&!bounded.current());
    // Shared project model resolver: the game's roots (models/, content/), no escape.
    fs::create_directories(root/"models");
    std::ofstream(root/"models"/"unit.glb")<<"model";
    std::ofstream(root/"content"/"model2.glb")<<"model";
    AIVERSE_TEST_CHECK(studioProjectAssetPath(root,"models/unit.glb")==root/"models"/"unit.glb");
    AIVERSE_TEST_CHECK(!studioProjectAssetPath(root,"content/model2.glb").empty());
    AIVERSE_TEST_CHECK(studioProjectAssetPath(root,"models/missing.glb").empty());
    AIVERSE_TEST_CHECK(studioProjectAssetPath(root,"models").empty());
    for(const auto* name:{"../models/unit.glb","/models/unit.glb","models/../models/unit.glb","./models/unit.glb",
                          "C:/models/unit.glb","models\\unit.glb",""})
        AIVERSE_TEST_CHECK(!studioProjectAssetNameOk(name)&&studioProjectAssetPath(root,name).empty());
    fs::create_directory_symlink(root/"models",root/"linked",error);
    if(!error)AIVERSE_TEST_CHECK(studioProjectAssetPath(root,"linked/unit.glb").empty());
    std::cout<<"Studio preview asset versions PASS\n";
}
