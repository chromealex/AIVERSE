#include "engine/platform/android/GpuExit.h"
#include "tests/AlwaysCheck.h"

int main() {
    using aiverse::platform::detail::finishAndroidGpu;
    struct Device {
        bool healthy = false, idle = false;
        int waits = 0;
        bool gpuHealthy() const { return healthy; }
        bool waitForResourceIdle() { ++waits; return idle; }
    } d;
    int shutdowns = 0;
    auto shutdown = [&] { ++shutdowns; };
    AIVERSE_TEST_CHECK(!finishAndroidGpu(&d, shutdown));
    AIVERSE_TEST_CHECK(!d.waits && !shutdowns);
    d.healthy = true;
    AIVERSE_TEST_CHECK(!finishAndroidGpu(&d, shutdown));
    AIVERSE_TEST_CHECK(d.waits == 1 && !shutdowns);
    d.idle = true;
    AIVERSE_TEST_CHECK(finishAndroidGpu(&d, shutdown));
    AIVERSE_TEST_CHECK(d.waits == 2 && shutdowns == 1);
    AIVERSE_TEST_CHECK(finishAndroidGpu<Device>(nullptr, shutdown));
    AIVERSE_TEST_CHECK(shutdowns == 2);
}
