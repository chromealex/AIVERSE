// Keyboard key names, one table for the engine (InputFlow action assets and rebind profiles, client hotkeys and
// script key events, top-down control buttons). Names follow platform::Key. The table is Fledge (engine/fledge/input_file.fdg).
#pragma once
#include "Platform.h"
#include <string_view>

namespace nemi::platform {

const char* keyName(Key key);   // "Unknown" for a number that is no key

// Exact table names (case-sensitive), plus the short forms authors write: a lowercase letter, a digit 0-9, and
// Shift / Ctrl / Alt / Super for the left modifier. Key::Unknown when nothing matches.
Key keyFromName(std::string_view name);

// The systems whose key codes the engine knows (engine/fledge/key_codes.fdg).
enum class KeyCodes { MacOS, IOS, Windows, Android, X11 };
// macOS: kVK_*; iOS: UIKeyboardHIDUsage; Windows: VK_*, where shift, control and alt give the left key; Android:
// AKEYCODE_*; X11: keysyms. Key::Unknown for a code without a key.
Key keyFromCode(KeyCodes system, unsigned long code);
Key keyFromBrowser(std::string_view code);   // KeyboardEvent.code

} // namespace nemi::platform
