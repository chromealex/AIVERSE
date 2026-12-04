#include "apps/studio-native/StudioAssetCatalog.h"
#include "apps/studio-native/StudioContentDirectory.h"
#include "tests/TestCheck.h"
#if defined(AIVERSE_WINSQLITE)
#include <winsqlite/winsqlite3.h>
#else
#include <sqlite3.h>
#endif
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
namespace fs=std::filesystem;
using aiverse::studio::StudioAssetCatalog;
int main(){
    const auto dir=fs::temp_directory_path()/("aiverse-asset-index-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directories(dir/"content"/"Models");
    std::ofstream(dir/"content"/"Models"/"Ship.glb")<<"model";
    std::ofstream(dir/"content"/"Steel.png")<<"image";
    try{
        StudioAssetCatalog db(dir);db.rebuild();
        const auto rows=db.all();
        AIVERSE_TEST_CHECK(rows.size()==3); // Models folder + Ship.glb + Steel.png
        for(const auto& e:rows){
            AIVERSE_TEST_CHECK(e.guid.size()==32);
            AIVERSE_TEST_CHECK(e.path.find(".meta")==std::string::npos);
            const auto lookup=db.byGuid(e.guid);
            AIVERSE_TEST_CHECK(lookup && lookup->path==e.path);
        }
        const auto ship=db.byPath("Models/Ship.glb");
        AIVERSE_TEST_CHECK(ship && ship->importer=="model");
        const auto texture=db.byPath("Steel.png");
        AIVERSE_TEST_CHECK(texture && texture->importer=="texture");
        AIVERSE_TEST_CHECK(texture->settings.getStr("compression")=="auto");
        AIVERSE_TEST_CHECK(fs::exists(dir/"content"/"Steel.png.meta"));
        // Reject rewrites of a stable neighbor during no-op and partial rebuilds.
        sqlite3* observer=nullptr;
        const auto cache=dir/".aiverse-cache"/"asset-index.sqlite3";
        AIVERSE_TEST_CHECK(sqlite3_open_v2(cache.string().c_str(),&observer,SQLITE_OPEN_READWRITE,nullptr)==SQLITE_OK);
        const int guard=sqlite3_exec(observer,
            "CREATE TRIGGER stable BEFORE DELETE ON assets WHEN OLD.path='Steel.png' "
            "BEGIN SELECT RAISE(ABORT,'unchanged row deleted'); END; "
            "CREATE TRIGGER stable_update BEFORE UPDATE ON assets WHEN OLD.path='Steel.png' "
            "BEGIN SELECT RAISE(ABORT,'unchanged row updated'); END;",nullptr,nullptr,nullptr);
        sqlite3_close(observer);
        AIVERSE_TEST_CHECK(guard==SQLITE_OK);
        db.rebuild(false);
        const auto content=dir/"content";
        std::ofstream(content/"A.glb")<<"one";
        std::ofstream(content/"B.glb")<<"second";
        db.rebuild();
        const auto a=db.byPath("A.glb"),b=db.byPath("B.glb");
        AIVERSE_TEST_CHECK(a && b);
        fs::rename(content/"A.glb.meta",content/"swap.meta");
        fs::rename(content/"B.glb.meta",content/"A.glb.meta");
        fs::rename(content/"swap.meta",content/"B.glb.meta");
        db.rebuild(false);
        AIVERSE_TEST_CHECK(db.byPath("A.glb")->guid==b->guid && db.byGuid(b->guid)->bytes==3);
        AIVERSE_TEST_CHECK(db.byPath("B.glb")->guid==a->guid && db.byGuid(a->guid)->bytes==6);
        for(auto name:{"A.glb","B.glb","A.glb.meta","B.glb.meta"})fs::remove(content/name);
        db.rebuild(false);
        AIVERSE_TEST_CHECK(db.all().size()==3 && !db.byGuid(a->guid) && !db.byGuid(b->guid));
        AIVERSE_TEST_CHECK(sqlite3_open_v2(cache.string().c_str(),&observer,SQLITE_OPEN_READWRITE,nullptr)==SQLITE_OK);
        const int dropped=sqlite3_exec(observer,"DROP TRIGGER stable; DROP TRIGGER stable_update;",nullptr,nullptr,nullptr);
        sqlite3_close(observer);
        AIVERSE_TEST_CHECK(dropped==SQLITE_OK);
        const auto retainedGuid=texture->guid;
        aiverse::editor::ProjectHistory history;
        const auto metadata=dir/"content"/"Steel.png.meta";
        const auto initial=aiverse::editor::readProjectFileBytes(metadata);
        const auto updated=db.patchSettings(retainedGuid,"compression",aiverse::Json::string("high"),&history);
        AIVERSE_TEST_CHECK(updated.guid==retainedGuid);
        AIVERSE_TEST_CHECK(updated.settings.getStr("compression")=="high");
        AIVERSE_TEST_CHECK(db.byGuid(retainedGuid)->settings.getStr("compression")=="high");
        AIVERSE_TEST_CHECK(history.position()==1);
        const auto changed=aiverse::editor::readProjectFileBytes(metadata);
        const auto version=history.version();
        (void)db.patchSettings(retainedGuid,"compression",aiverse::Json::string("high"),&history);
        AIVERSE_TEST_CHECK(history.version()==version);
        const auto undo=aiverse::editor::reverseProjectFileEdits(history.next(false).files);
        std::ofstream(metadata)<<changed<<"\n";
        bool conflict=false;try{db.applyMetadataEdit(undo.front());}catch(const std::runtime_error&){conflict=true;}
        AIVERSE_TEST_CHECK(conflict&&history.position()==1&&aiverse::editor::readProjectFileBytes(metadata)==changed+"\n");
        std::ofstream(metadata)<<changed;
        // Existing-only rebuild must not create unrelated metadata.
        std::ofstream(dir/"content"/"unindexed.png")<<"new";
        db.applyMetadataEdit(undo.front());history.advance(false);
        AIVERSE_TEST_CHECK(aiverse::editor::readProjectFileBytes(metadata)==initial);
        AIVERSE_TEST_CHECK(db.byGuid(retainedGuid)->settings.getStr("compression")=="auto");
        AIVERSE_TEST_CHECK(!fs::exists(dir/"content"/"unindexed.png.meta"));
        db.applyMetadataEdit(history.next(true).files.front());history.advance(true);
        AIVERSE_TEST_CHECK(aiverse::editor::readProjectFileBytes(metadata)==changed);
        AIVERSE_TEST_CHECK(db.byGuid(retainedGuid)->settings.getStr("compression")=="high");
        fs::remove(dir/"content"/"unindexed.png");
        fs::rename(dir/"content"/"Steel.png",dir/"content"/"MovedSteel.png");
        fs::rename(metadata,dir/"content"/"MovedSteel.png.meta");
        conflict=false;try{db.applyMetadataEdit(undo.front());}catch(const std::runtime_error&){conflict=true;}
        AIVERSE_TEST_CHECK(conflict&&!fs::exists(metadata));
        fs::rename(dir/"content"/"MovedSteel.png",dir/"content"/"Steel.png");
        fs::rename(dir/"content"/"MovedSteel.png.meta",metadata);
        db.rebuild();
        bool settingRejected=false;
        try{(void)db.patchSettings(retainedGuid,"maxSize",aiverse::Json::number(int64_t(123)));}
        catch(const std::runtime_error&){settingRejected=true;}
        AIVERSE_TEST_CHECK(settingRejected);
        AIVERSE_TEST_CHECK(db.byGuid(retainedGuid)->settings.getStr("compression")=="high");
        const auto platform=db.patchSettings(retainedGuid,"glesFormat",aiverse::Json::string("etc2"));
        AIVERSE_TEST_CHECK(platform.settings["platformFormats"].getStr("gles")=="etc2");
        AIVERSE_TEST_CHECK(fs::exists(dir/"content"/"Models.meta"));
        // Moving a file and its sidecar preserves GUID; only SQLite path changes.
        fs::rename(dir/"content"/"Models"/"Ship.glb",dir/"content"/"Moved.glb");
        fs::rename(dir/"content"/"Models"/"Ship.glb.meta",dir/"content"/"Moved.glb.meta");
        db.rebuild();
        AIVERSE_TEST_CHECK(!db.byPath("Models/Ship.glb"));
        AIVERSE_TEST_CHECK(db.byGuid(ship->guid)->path=="Moved.glb");
        // Cloned .meta with same GUID triggers a fatal collision, not a silent identity rewrite.
        fs::copy_file(dir/"content"/"Moved.glb",dir/"content"/"Other.glb");
        fs::copy_file(dir/"content"/"Moved.glb.meta",dir/"content"/"Other.glb.meta");
        bool collision=false;
        try{db.rebuild();}catch(const std::runtime_error&){collision=true;}
        AIVERSE_TEST_CHECK(collision);
        AIVERSE_TEST_CHECK(db.byGuid(ship->guid)->path=="Moved.glb"); // index rolled back/stays valid
        fs::remove(dir/"content"/"Other.glb");fs::remove(dir/"content"/"Other.glb.meta");
        // Bad GUID never silently replaces user's broken metadata.
        std::ofstream(dir/"content"/"bad.png")<<"data";
        std::ofstream(dir/"content"/"bad.png.meta")<<R"({"guid":"bogus","importer":"texture","settings":{}})";
        bool invalid=false;
        try{db.rebuild();}catch(const std::runtime_error&){invalid=true;}
        AIVERSE_TEST_CHECK(invalid);
        std::cout<<"PASS studio asset .meta GUID + SQLite catalog\n";
    }catch(...){fs::remove_all(dir);throw;}
    fs::remove_all(dir);
}
