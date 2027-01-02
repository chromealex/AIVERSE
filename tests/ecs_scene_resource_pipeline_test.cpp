#include "engine/scene/SceneResourceBackend.h"
#include "tests/AlwaysCheck.h"
#include <atomic>
#include <chrono>
#include <future>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <thread>

using namespace nemi;
namespace sc = nemi::scene;

template<class F>
static void until(F condition) {
    const auto deadline = std::chrono::steady_clock::now()+std::chrono::seconds(5);
    while(std::chrono::steady_clock::now()<deadline) {
        if(condition()) return;
        std::this_thread::yield();
    }
    NEMI_TEST_CHECK(false && "timed out waiting for scene resource fixture");
}
static void testBackendWorkerAndOwnerHooks() {
    const auto owner=std::this_thread::get_id();
    std::atomic<int> prepared=0;
    std::map<std::string, int> published, retired;
    sc::SceneResourceBackend resources({
        .stagingBytes=64, .residentBytes=96, .maxConcurrent=2, .maxEntries=64
    });
    auto registerKind = [&](sc::SceneResourceKind kind) {
        sc::SceneResourceHooks hooks;
        hooks.prepare = [&,owner](const std::string& key,std::string&) {
            NEMI_TEST_CHECK(std::this_thread::get_id()!=owner);
            ++prepared;
            return std::static_pointer_cast<void>(
                std::make_shared<std::string>(key));
        };
        hooks.publish = [&](const std::string& key,
                            const sc::ScenePreparedResource& payload,
                            std::string&) {
            NEMI_TEST_CHECK(std::this_thread::get_id()==owner);
            NEMI_TEST_CHECK(*std::static_pointer_cast<std::string>(payload)==key);
            ++published[key];
            return true;
        };
        hooks.retire = [&](const std::string& key) {
            NEMI_TEST_CHECK(std::this_thread::get_id()==owner);
            ++retired[key];
        };
        NEMI_TEST_CHECK(resources.registerKind(kind,std::move(hooks)));
    };
    registerKind(sc::SceneResourceKind::Render);
    registerKind(sc::SceneResourceKind::Collision);
    registerKind(sc::SceneResourceKind::Water);
    NEMI_TEST_CHECK(resources.define("render/shared",
        {sc::SceneResourceKind::Render,32,32,16}));
    NEMI_TEST_CHECK(resources.define("collision/village",
        {sc::SceneResourceKind::Collision,32,32,16}));
    NEMI_TEST_CHECK(resources.define("water/lake",
        {sc::SceneResourceKind::Water,32,32,16}));
    NEMI_TEST_CHECK(!resources.define("../invalid",
        {sc::SceneResourceKind::Render,32,32,16}));
    NEMI_TEST_CHECK(!resources.define("render/shared",
        {sc::SceneResourceKind::Render,32,32,16}));

    const auto adapter=resources.coordinatorAdapter();
    std::string error;
    NEMI_TEST_CHECK(!resources.pin("render/not-catalogued",&error));
    NEMI_TEST_CHECK(error=="missing scene resource catalog entry: render/not-catalogued");
    NEMI_TEST_CHECK(resources.phase("render/not-catalogued")==sc::SceneResourcePhase::Unknown);
    NEMI_TEST_CHECK(resources.pin("render/shared"));
    NEMI_TEST_CHECK(resources.pin("render/shared"));
    NEMI_TEST_CHECK(resources.pin("collision/village"));
    NEMI_TEST_CHECK(resources.pinCount("render/shared")==2);
    until([&]{
        resources.poll(2);
        return resources.status().prepared==2;
    });
    NEMI_TEST_CHECK(prepared==2 && resources.status().stagingReserved==64);
    NEMI_TEST_CHECK(!adapter.acquire("render/shared",error));
    NEMI_TEST_CHECK(error=="scene resource not yet published: render/shared");
    NEMI_TEST_CHECK(resources.leaseCount("render/shared")==0);
    // Each publication consumes one operation and 16 bytes of bandwidth.
    NEMI_TEST_CHECK(resources.publish(2,16)==1);
    NEMI_TEST_CHECK(resources.status().residentReserved==32 && resources.status().stagingReserved==32);
    NEMI_TEST_CHECK(!resources.ready({"render/shared","collision/village"}));
    NEMI_TEST_CHECK(resources.publish(1,16)==1);
    NEMI_TEST_CHECK(resources.ready({"render/shared","collision/village"}));
    NEMI_TEST_CHECK(resources.status().residentReserved==64 && resources.status().stagingReserved==0);
    NEMI_TEST_CHECK(published["render/shared"]==1 && published["collision/village"]==1);
    error.clear();
    NEMI_TEST_CHECK(adapter.acquire("render/shared",error));
    resources.unpin("render/shared");
    resources.unpin("render/shared");
    NEMI_TEST_CHECK(resources.pinCount("render/shared")==0 && resources.leaseCount("render/shared")==1);
    NEMI_TEST_CHECK(adapter.acquire("collision/village",error));
    resources.unpin("collision/village");

    // Keep the shared lease while retiring and reloading the private dependency.
    NEMI_TEST_CHECK(resources.pin("water/lake"));
    until([&]{
        resources.update(2,1,16);
        return resources.ready({"water/lake"});
    });
    NEMI_TEST_CHECK(adapter.acquire("water/lake",error));
    resources.unpin("water/lake");
    NEMI_TEST_CHECK(resources.status().residentReserved==96 && published["water/lake"]==1);
    for(int i=1;i<=3;++i) {
        adapter.release("collision/village");
        NEMI_TEST_CHECK(retired["collision/village"]==i && published["collision/village"]==i);
        NEMI_TEST_CHECK(resources.status().residentReserved==64);
        NEMI_TEST_CHECK(resources.leaseCount("render/shared")==1 && retired["render/shared"]==0);
        if(i==3) break;
        NEMI_TEST_CHECK(resources.pin("collision/village"));
        until([&]{
            resources.update(2,1,16);
            return resources.ready({"collision/village"});
        });
        NEMI_TEST_CHECK(adapter.acquire("collision/village",error));
        resources.unpin("collision/village");
    }
    adapter.release("water/lake");
    adapter.release("render/shared");
    NEMI_TEST_CHECK(prepared==5 && retired["water/lake"]==1);
    NEMI_TEST_CHECK(retired["render/shared"]==1 && published["render/shared"]==1);
    NEMI_TEST_CHECK(resources.leaseCount("render/shared")==0);
    NEMI_TEST_CHECK(resources.status().residentReserved==0);
    NEMI_TEST_CHECK(resources.status().stagingReserved==0);
    NEMI_TEST_CHECK(resources.status().published==0);
}

static void testBudgetAndLateCancellation() {
    sc::SceneResourceBackend resources({
        .stagingBytes=16, .residentBytes=16, .maxConcurrent=1, .maxEntries=8
    });
    std::promise<void> signal;
    const auto gate=signal.get_future().share();
    std::atomic<int> publishCalls=0;
    sc::SceneResourceHooks hooks;
    hooks.prepare=[gate](const std::string& key,std::string&) {
        gate.wait();
        return std::static_pointer_cast<void>(std::make_shared<std::string>(key));
    };
    hooks.publish=[&](const std::string&,
                      const sc::ScenePreparedResource&,std::string&) {
        ++publishCalls; return true;
    };
    hooks.retire=[](const std::string&){};
    NEMI_TEST_CHECK(resources.registerKind(sc::SceneResourceKind::Other,hooks));
    NEMI_TEST_CHECK(resources.define("other/a",
        {sc::SceneResourceKind::Other,16,16,16}));
    NEMI_TEST_CHECK(resources.define("other/b",
        {sc::SceneResourceKind::Other,16,16,16}));
    std::string error;
    NEMI_TEST_CHECK(resources.pin("other/a",&error));
    NEMI_TEST_CHECK(resources.pin("other/b",&error));
    resources.poll(2);
    NEMI_TEST_CHECK(resources.status().preparing==1);
    NEMI_TEST_CHECK(resources.status().pending==1);
    NEMI_TEST_CHECK(resources.status().stagingReserved==16);
    // Cancel must be nonblocking even if worker is waiting.
    resources.unpin("other/a");
    signal.set_value();
    until([&] {
        resources.poll(2);
        return resources.phase("other/a")==sc::SceneResourcePhase::Unknown &&
               resources.phase("other/b")==sc::SceneResourcePhase::Prepared;
    });
    NEMI_TEST_CHECK(resources.publish(1,8)==0); // publish budget too small
    NEMI_TEST_CHECK(resources.phase("other/b")==sc::SceneResourcePhase::Prepared);
    NEMI_TEST_CHECK(resources.publish(1,16)==1);
    NEMI_TEST_CHECK(publishCalls==1);
    NEMI_TEST_CHECK(resources.lease("other/b",error));
    resources.unpin("other/b");
    NEMI_TEST_CHECK(resources.status().published==1);
    resources.unlease("other/b");
    NEMI_TEST_CHECK(resources.status().residentReserved==0);
    NEMI_TEST_CHECK(resources.phase("other/b")==sc::SceneResourcePhase::Unknown);
}

// Review 2026-11-21: an entry cancelled while its worker still runs must be
// resurrected by a new pin (it used to fail forever with an empty error, so
// restored residency could never become ready).
static void testRepinCancelledEntry() {
    sc::SceneResourceBackend resources({
        .stagingBytes=16, .residentBytes=16, .maxConcurrent=1, .maxEntries=8
    });
    std::promise<void> signal;
    const auto gate=signal.get_future().share();
    std::atomic<int> prepareCalls=0;
    sc::SceneResourceHooks hooks;
    hooks.prepare=[gate,&prepareCalls](const std::string& key,std::string&) {
        ++prepareCalls;
        gate.wait();
        return std::static_pointer_cast<void>(std::make_shared<std::string>(key));
    };
    hooks.publish=[](const std::string&,const sc::ScenePreparedResource&,
                     std::string&) { return true; };
    hooks.retire=[](const std::string&){};
    NEMI_TEST_CHECK(resources.registerKind(sc::SceneResourceKind::Other,hooks));
    NEMI_TEST_CHECK(resources.define("other/a",
        {sc::SceneResourceKind::Other,16,16,16}));
    std::string error;
    NEMI_TEST_CHECK(resources.pin("other/a",&error));
    resources.poll(1);
    NEMI_TEST_CHECK(resources.phase("other/a")==sc::SceneResourcePhase::Preparing);
    resources.unpin("other/a");
    NEMI_TEST_CHECK(resources.phase("other/a")==sc::SceneResourcePhase::Cancelled);
    error.clear();
    NEMI_TEST_CHECK(resources.pin("other/a",&error));
    NEMI_TEST_CHECK(error.empty());
    NEMI_TEST_CHECK(resources.phase("other/a")==sc::SceneResourcePhase::Preparing);
    NEMI_TEST_CHECK(resources.status().stagingReserved==16);
    signal.set_value();
    until([&]{
        resources.update(1,1,16);
        return resources.phase("other/a")==sc::SceneResourcePhase::Published;
    });
    NEMI_TEST_CHECK(prepareCalls==1); // The running worker was reused.
    NEMI_TEST_CHECK(resources.status().stagingReserved==0);
    NEMI_TEST_CHECK(resources.status().residentReserved==16);
    resources.unpin("other/a");
    NEMI_TEST_CHECK(resources.phase("other/a")==sc::SceneResourcePhase::Unknown);
    NEMI_TEST_CHECK(resources.status().residentReserved==0);
}

int main() {
    testBackendWorkerAndOwnerHooks();
    testBudgetAndLateCancellation();
    testRepinCancelledEntry();
    std::cout<<"PASS scene resource backend worker and owner hooks, leases, budgets and cancellation\n";
}
