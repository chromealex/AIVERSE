#include "engine/fledge/ObjectEdits.h"

#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {
using namespace detail;

void keep(void* user, fl_str s) { static_cast<std::vector<std::string>*>(user)->push_back(text(s)); }
std::span<const uint8_t> raw(std::string_view s) { return {reinterpret_cast<const uint8_t*>(s.data()), s.size()}; }
std::string bytesOf(const fl_arr_u8& list) { return {reinterpret_cast<const char*>(list.ptr), size_t(list.len)}; }

struct Asked {
    EditedGame& game;
    EditedGame::Value value;
};

int64_t know(void* user, int32_t what, fl_str a, fl_str b) {
    auto& [game, value] = *static_cast<Asked*>(user);
    switch (what) {
        case 0: return game.fieldKind(text(a), text(b));
        case 1: return game.canRemove();
        case 2: return game.canSpawn();
        case 3: return game.players();
        case 4: return game.component(text(a), value);
        default: return game.usual(text(a), value);
    }
}

int64_t shape(void* user, int32_t what, int32_t at) {
    const auto& value = static_cast<Asked*>(user)->value;
    switch (what) {
        case 0: return value.known;
        case 1: return int64_t(value.bytes.size());
        case 2: return uint8_t(value.bytes[size_t(at)]);
        case 3: return int64_t(value.widths.size());
        default: return value.widths[size_t(at)];
    }
}
} // namespace

bool objectEdits(EditsOf whose, std::string_view payload, EditedGame& game, std::vector<ObjectEdit>& out, std::string& why) {
    const ThreadMemory memory;
    Asked asked{game, {}};
    std::vector<std::string> names;
    fl_arr_long said{};
    if (nemi_fdg_object_edits(int32_t(whose), given(payload), {know, &asked}, {shape, &asked}, {keep, &names}, &said)) {
        const char* error = nemi_fdg_error();
        why = error ? error : "json";
        return false;
    }
    const int64_t* at = said.ptr;
    for (size_t i = 0; i + 1 < names.size(); i += 2) {
        ObjectEdit e{int(*at++), std::move(names[i]), std::move(names[i + 1]), {}, {}, {}};
        for (int64_t n = *at++; n > 0; --n) e.values.push_back(*at++);
        for (auto& p : e.point) p = *at++;
        for (int64_t n = *at++; n > 0; --n) e.bytes.push_back(char(*at++));
        out.push_back(std::move(e));
    }
    return true;
}

std::vector<int64_t> componentSlots(std::string_view bytes, std::span<const uint8_t> widths) {
    const ThreadMemory memory;
    return copiedAs<int64_t>(nemi_fdg_component_slots(items(raw(bytes)), items(widths)));
}

bool packedSlots(std::span<const uint8_t> widths, std::span<const int64_t> slots, std::string& out) {
    const ThreadMemory memory;
    bool good = false;
    out = bytesOf(nemi_fdg_component_pack(items(widths), items(slots), items(std::span(&good, 1))));
    return good;
}

std::string bytesHex(std::string_view bytes) {
    const ThreadMemory memory;
    return text(nemi_fdg_bytes_hex(items(raw(bytes))));
}

} // namespace nemi::fledge
