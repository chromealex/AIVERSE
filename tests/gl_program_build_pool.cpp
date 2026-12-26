// ProgramBuildPool (engine/gfx/gl/ProgramBuildPool.h): background GL program builds, without GL.
#include "engine/gfx/gl/ProgramBuildPool.h"
#include "tests/AlwaysCheck.h"

#include <atomic>
#include <chrono>
#include <thread>

int main() {
    using aiverse::gfx::detail::ProgramBuildJob;
    using aiverse::gfx::detail::ProgramBuildPool;
    using namespace std::chrono_literals;
    {
        // Workers whose context fails to start leave an unusable pool: the device builds itself.
        ProgramBuildPool p;
        AIVERSE_TEST_CHECK(p.start(3, [] { return false; }, [](ProgramBuildJob&) {}) == 0);
        AIVERSE_TEST_CHECK(p.threads() == 0);
    }
    {
        // Every job is built once, on the workers, and its result is seen after wait().
        std::atomic<int> inits{0}, exits{0}, built{0};
        ProgramBuildPool p;
        AIVERSE_TEST_CHECK(p.start(3, [&] { ++inits; return true; },
                                   [&](ProgramBuildJob& j) {
                                       std::this_thread::sleep_for(2ms);
                                       j.binary.assign(j.vs.begin(), j.vs.end());
                                       j.binary.insert(j.binary.end(), j.fs.begin(), j.fs.end());
                                       j.format = 7; j.ok = true; ++built;
                                   },
                                   [&] { ++exits; }) == 3);
        AIVERSE_TEST_CHECK(inits == 3);
        std::vector<std::shared_ptr<ProgramBuildJob>> jobs;
        for (int i = 0; i < 40; ++i) jobs.push_back(p.submit("v" + std::to_string(i), "f"));
        for (int i = 0; i < 40; ++i) {
            auto& j = *jobs[size_t(i)];
            if (!j.done() && ProgramBuildPool::claim(j)) continue;   // the device thread took it
            p.wait(j);
            AIVERSE_TEST_CHECK(j.done() && j.ok && j.format == 7);
            AIVERSE_TEST_CHECK(std::string(j.binary.begin(), j.binary.end()) == "v" + std::to_string(i) + "f");
        }
        p.stop();
        AIVERSE_TEST_CHECK(exits == 3);
        int claimed = 0;
        for (auto& j : jobs) claimed += j->state.load() == ProgramBuildJob::Claimed;
        AIVERSE_TEST_CHECK(built + claimed == 40);   // nothing built twice, nothing lost
    }
    {
        // A claimed job is never built by a worker, and a job a worker runs cannot be claimed.
        std::atomic<bool> release{false};
        std::atomic<int> built{0};
        ProgramBuildPool p;
        AIVERSE_TEST_CHECK(p.start(1, [] { return true; },
                                   [&](ProgramBuildJob&) { while (!release) std::this_thread::sleep_for(1ms); ++built; }) == 1);
        auto a = p.submit("a", "a");
        while (a->state.load() != ProgramBuildJob::Running) std::this_thread::sleep_for(1ms);
        auto b = p.submit("b", "b");
        AIVERSE_TEST_CHECK(!ProgramBuildPool::claim(*a));
        AIVERSE_TEST_CHECK(ProgramBuildPool::claim(*b));
        release = true;
        p.wait(*a);
        p.stop();
        AIVERSE_TEST_CHECK(built == 1 && a->done() && b->state.load() == ProgramBuildJob::Claimed);
    }
    {
        // Wanted jobs go first, the smallest fragment source first. One nobody wants waits, once the
        // scene is drawn, until somebody wants it. Frames before anything is wanted do not count.
        std::atomic<bool> release{false};
        std::string order;   // written by the one worker, read after wait() or stop()
        ProgramBuildPool p;
        AIVERSE_TEST_CHECK(p.start(1, [] { return true; }, [&](ProgramBuildJob& j) {
                                       while (!release) std::this_thread::sleep_for(1ms);
                                       order += j.vs;
                                   }) == 1);
        const auto frames = [&] { for (uint32_t i = 0; i <= ProgramBuildPool::kAheadFrames; ++i) p.frame(); };
        auto first = p.submit("1", "f");
        while (first->state.load() != ProgramBuildJob::Running) std::this_thread::sleep_for(1ms);
        auto unwanted = p.submit("u", "f");
        auto big = p.submit("b", "ffff"), small = p.submit("s", "ff");
        p.want(big);
        p.want(small);
        frames();
        auto loading = p.submit("l", "f");
        frames();   // a loading screen
        release = true;
        p.wait(*loading);
        AIVERSE_TEST_CHECK(order == "1sbl" && unwanted->state.load() == ProgramBuildJob::Queued);
        p.want(unwanted);
        p.wait(*unwanted);
        AIVERSE_TEST_CHECK(order == "1sblu");
    }
}
