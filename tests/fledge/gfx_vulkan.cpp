// The Vulkan device of engine/gfx/fledge on a real driver: scopes of GPU time (pairs, bounds, abandoned ones, times that
// come back in order) and reads of buffers below and above the size that takes cached memory. Skips without a driver.
#include "engine/gfx/vulkan/Vulkan.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using namespace nemi::gfx;

namespace {
int errors = 0;
#define CHECK(c) do { if (!(c)) { ++errors; std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

void frame(Device& d) {
    d.beginFrame(16, 16);
    d.endFrame();
}

void scopes(Device& d) {
    CHECK(!d.beginGpuScope(1)); // outside of a frame
    d.beginFrame(16, 16);
    CHECK(!d.beginGpuScope(0));
    if (!d.beginGpuScope(7)) {
        std::printf("no times of the GPU here\n");
        d.endFrame();
        return;
    }
    CHECK(!d.beginGpuScope(8)); // one at a time
    d.endGpuScope();
    d.endGpuScope(); // nothing is open
    PassDesc pass;
    d.beginPass(pass);
    CHECK(!d.beginGpuScope(9)); // not inside of a pass
    d.endPass();
    int taken = 1;
    while (taken < 1000 && d.beginGpuScope(uint64_t(10 + taken))) {
        d.endGpuScope();
        ++taken;
    }
    CHECK(taken == 32);
    d.endFrame();
    CHECK(d.waitForSubmittedGpuWork());
    auto times = d.takeGpuScopeTimings();
    CHECK(int(times.size()) == taken);
    for (size_t i = 0; i < times.size(); ++i) {
        CHECK(times[i].tag == (i == 0 ? 7 : 10 + i));
        CHECK(times[i].milliseconds >= 0 && times[i].milliseconds < 1000);
    }
    CHECK(d.takeGpuScopeTimings().empty());

    // A scope that the frame ends in counts, but has no time.
    d.beginFrame(16, 16);
    CHECK(d.beginGpuScope(99));
    d.endFrame();
    CHECK(d.waitForSubmittedGpuWork());
    times = d.takeGpuScopeTimings();
    CHECK(times.size() == 1 && times[0].tag == 99 && times[0].milliseconds == 0);
}

void reads(Device& d) {
    std::vector<uint32_t> data(256 * 1024), back(data.size());
    for (size_t i = 0; i < data.size(); ++i) data[i] = 0x1234bcdeu ^ uint32_t(i * 2654435761u);
    const BufferHandle b = d.createBuffer({BufferType::Storage, Usage::Dynamic, data.size() * 4, data.data()});
    CHECK(b.valid());
    frame(d);
    for (size_t bytes : {size_t(4), size_t(65536), size_t(65540), size_t(1048576), size_t(65540)}) {
        back.assign(back.size(), 0);
        CHECK(d.readBuffer(b, back.data(), bytes));
        size_t same = 0;
        while (same < back.size() && back[same] == (same < bytes / 4 ? data[same] : 0u)) ++same;
        CHECK(same == back.size());
        CHECK(d.gpuHealthy());
    }
    d.destroyBuffer(b);
}
}

int main() {
    std::string error;
    auto d = createVulkanDevice(VulkanWindow{}, &error);
    if (!d) {
        std::printf("SKIP: %s\n", error.c_str());
        return 77;
    }
    scopes(*d);
    reads(*d);
    std::printf(errors ? "%d checks failed\n" : "gfx vulkan ok\n", errors);
    return errors ? 1 : 0;
}
