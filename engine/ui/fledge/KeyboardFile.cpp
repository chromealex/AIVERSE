// Calls of ui_keyboard.fdg.
#include "KeyboardFile.h"
#include "engine/fledge/Call.h"

namespace nemi::ui {
using namespace fledge::detail;

static auto texts(const JsonRows& r) { return items(std::span(reinterpret_cast<const uint8_t*>(r.texts.data()), r.texts.size())); }

int KeyboardFile::first() const {
    const ThreadMemory memory;
    return nemi_fdg_keyboard_first(texts(rows_), items(std::span(rows_.rows)));
}
int KeyboardFile::ofLanguage(const std::string& tag) const {
    const ThreadMemory memory;
    return nemi_fdg_keyboard_language(texts(rows_), items(std::span(rows_.rows)), given(tag));
}
KeyboardState KeyboardFile::press(const KeyboardState& was, const std::string& gives, double now) const {
    const ThreadMemory memory;
    const auto s = nemi_fdg_keyboard_press(texts(rows_), items(std::span(rows_.rows)), {was.since, was.layout, was.before, was.shift, was.caps}, given(gives), now);
    return {s.since, s.layout, s.before, s.shift, s.caps};
}
std::vector<KeyboardKey> KeyboardFile::keys(const KeyboardState& s) const {
    std::vector<KeyboardKey> out;
    const ThreadMemory memory;
    nemi_fdg_keyboard_keys(texts(rows_), items(std::span(rows_.rows)), {s.since, s.layout, s.before, s.shift, s.caps},
        {[](void* to, int32_t id, fl_str label, fl_str look, fl_str gives) {
            static_cast<std::vector<KeyboardKey>*>(to)->push_back({text(label), text(look), id, text(gives)});
        }, &out});
    return out;
}

} // namespace nemi::ui
