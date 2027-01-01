// What the files of Android share: the Java side of the game, NemiActivity (engine/system/fledge/activity.fdg), and its input. All on the thread of
// the game.
#pragma once
#include "InputWatchdog.h"
#include "engine/platform/Gamepad.h"
#include "engine/platform/Plugins.h"
#include "engine/system/fledge/Glue.h"

#include <array>

namespace nemi::platform::detail {

struct AndroidGame {   // PlatformAndroid.cpp fills it before anything else runs
    int64_t vm = 0, activity = 0;   // JavaVM*, jobject
    std::array<std::pair<const char*, int64_t>, 32> methods{};
    int64_t* method(std::string_view name) {   // what activity.fdg keeps of a method; the names are literals, so their address is enough
        for (auto& [of, id] : methods) {
            if (!of) of = name.data();
            if (of == name.data()) return &id;
        }
        return &(methods.back().second = 0);
    }
};
inline AndroidGame androidGame;

inline constexpr int64_t kNoMethod = -2, kJavaThrew = -1;   // else what the method gives

inline int64_t callActivity(std::string_view name, std::string_view kind, const std::vector<std::string>& texts = {}, std::vector<int64_t> numbers = {},
                            std::string* told = nullptr) {
    const native::Memory memory;
    std::string unused;
    return nemi_system_fdg_activity_call(androidGame.vm, androidGame.activity, {androidGame.method(name), 1}, {name.data(), int64_t(name.size())}, {kind.data(), int64_t(kind.size())},
                                         native::Names(texts), {numbers.data(), int64_t(numbers.size())}, native::into(told ? *told : unused));
}

// Gamepads as android_input.fdg writes them: 4 rows with whether it is there, the buttons, the axes
inline constexpr int kPadCells = 1 + int(PadButton::Count) + int(PadAxis::Count);
static_assert(kPadCells == 22);
inline std::array<float, size_t(kMaxGamepads * kPadCells)> androidPads{};
inline std::array<int64_t, 24> androidInput{};   // the numbers of android_input.fdg
inline HeldInput androidHeld;   // what is down, for InputWatchdog.h

bool androidEvent(const void* event, float density);   // an AInputEvent; whether the game took it

} // namespace nemi::platform::detail

namespace nemi::platform {
plugins::detail::Backend& androidPlugins();
} // namespace nemi::platform
