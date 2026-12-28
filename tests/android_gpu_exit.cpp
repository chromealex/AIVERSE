#include "engine/platform/android/GpuExit.h"
#include "tests/AlwaysCheck.h"

int main() {
    using nemi::platform::detail::finishAndroidGpu;
    struct Device {
        bool healthy = false, idle = false;
        int waits = 0;
        bool gpuHealthy() const { return healthy; }
        bool waitForResourceIdle() { ++waits; return idle; }
    } d;
    int shutdowns = 0;
    auto shutdown = [&] { ++shutdowns; };
    NEMI_TEST_CHECK(!finishAndroidGpu(&d, shutdown));
    NEMI_TEST_CHECK(!d.waits && !shutdowns);
    d.healthy = true;
    NEMI_TEST_CHECK(!finishAndroidGpu(&d, shutdown));
    NEMI_TEST_CHECK(d.waits == 1 && !shutdowns);
    d.idle = true;
    NEMI_TEST_CHECK(finishAndroidGpu(&d, shutdown));
    NEMI_TEST_CHECK(d.waits == 2 && shutdowns == 1);
    NEMI_TEST_CHECK(finishAndroidGpu<Device>(nullptr, shutdown));
    NEMI_TEST_CHECK(shutdowns == 2);
}
