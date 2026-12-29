// An ARCore of this computer, for tests/fledge/android_ar.cpp: the library that played_arcore.cpp makes has the names of libarcore_sdk_c.so, libEGL.so,
// libGLESv3.so and liblog.so. The test chooses what the camera sees.
#pragma once
#include <cstdint>
#include <string>

namespace played {
struct Arcore {
    int availability = 203, configured = 0, resumed = 0;   // what the phone answers
    bool gl = true, depth = true;
    std::string said;      // calls that a caller can see from outside
    int alive = 0;         // objects that somebody still holds
    int wrong = 0;         // uses of what is gone
};
Arcore& arcore();
void scene(uint32_t seed);              // empties the room
void next(bool newer, int planes = -1); // the next picture; `planes`: so many stay, -1: they come and go
}
