#pragma once

namespace aiverse::platform::detail {
// NativeActivity ends this process after the game loop. Never let static
// destructors reclaim GPU owners without a successful final barrier.
template<class Device, class Shutdown>
bool finishAndroidGpu(Device* device, Shutdown shutdown) {
    if (device && (!device->gpuHealthy() || !device->waitForResourceIdle())) return false;
    shutdown();
    return true;
}
}
