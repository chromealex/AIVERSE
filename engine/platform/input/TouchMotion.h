// Fingers on a screen as controls of InputFlow (engine/fledge/touch_motion.fdg).
#pragma once
#include "EnhancedInputCore.h"

#include <array>
#include <cstdint>

namespace nemi::lib::gameplay::enhanced {

// Device::Touch of the finger with index 0 to 31: code 0 = down, 1 and 2 = its motion since the last update. While exactly two fingers are
// down, index 0 has also: 3 = change of their distance, 4 and 5 = motion of the middle between them, 6 = turn in radians.
class TouchMotion {
public:
    enum class Kind : std::int32_t { Begin, Move, End, Cancel };
    struct Finger { std::int64_t id = 0; float x = 0, y = 0; bool down = false; };
    struct Pair { float distance = 0, x = 0, y = 0, angle = 0; bool known = false; };

    void step(InputFlow& input, Kind kind, std::int64_t id, float x, float y);
    void clear() { *this = {}; }

private:
    std::array<Finger, 32> fingers_{};
    Pair pair_{};
};

} // namespace nemi::lib::gameplay::enhanced
