// The layouts of the on-screen keyboard and what its keys do. Written in Fledge: ui_keyboard.fdg.
#pragma once
#include "engine/data/Json.h"

#include <string>
#include <vector>

namespace nemi::ui {

struct KeyboardState {
    double since = -1;      // when {shift} was pressed last, seconds
    int layout = 0, before = 0;
    int shift = 0, caps = 0;
};
struct KeyboardKey {
    std::string label, cls;
    int id = -1;            // -1: a new line
    std::string gives;      // text, or "{special}"
    bool operator==(const KeyboardKey&) const = default;
};

class KeyboardFile {
public:
    explicit KeyboardFile(const Json& file = {}) { rows_.add(file); }
    int first() const;
    int ofLanguage(const std::string& tag) const;   // -1: none
    KeyboardState press(const KeyboardState& was, const std::string& gives, double now) const;
    std::vector<KeyboardKey> keys(const KeyboardState& state) const;

private:
    JsonRows rows_;
};

} // namespace nemi::ui
