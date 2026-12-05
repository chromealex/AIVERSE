// Platforms without a haptics backend (and headless tests): no devices, every call is a no-op.
#include "engine/platform/Haptics.h"

namespace aiverse::platform::haptics::detail {
const Backend& platformBackend() {
    static const Backend none{};
    return none;
}
} // namespace aiverse::platform::haptics::detail
