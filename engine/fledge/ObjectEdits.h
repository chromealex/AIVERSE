#pragma once
// Edits of things in a running game (engine/livepatch/ObjectPatch.h) read from JSON: object_patch.fdg.
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

enum class EditsOf : int { World, Entity, NoAddress, GoneEntity };

// What the edits ask of the game. Each answers for the thing that is edited.
class EditedGame {
public:
    virtual ~EditedGame() = default;
    virtual int fieldKind(const std::string& component, const std::string& field) = 0;   // 0 none, 1 whole number, 2 number, 3 three numbers
    virtual bool canRemove() = 0;
    virtual bool canSpawn() = 0;
    virtual int64_t players() = 0;
    // The value of a component: 1 the thing has it, 0 it does not, -1 there is no such component. `widths` empty and `known` false: its fields are not known.
    struct Value { std::string bytes; std::vector<uint8_t> widths; bool known = true; };
    virtual int component(const std::string& id, Value& out) = 0;
    virtual bool usual(const std::string& id, Value& out) = 0;   // what a new one gets
};

struct ObjectEdit {
    int what = 0;                    // LiveEditOp
    std::string component, field;
    std::vector<int64_t> values;     // whole numbers, or 1/65536
    int64_t point[3]{};              // 1/65536
    std::string bytes;
};
// All edits, or none and `why`.
bool objectEdits(EditsOf whose, std::string_view payload, EditedGame& game, std::vector<ObjectEdit>& out, std::string& why);

std::vector<int64_t> componentSlots(std::string_view bytes, std::span<const uint8_t> widths);
bool packedSlots(std::span<const uint8_t> widths, std::span<const int64_t> slots, std::string& out);
std::string bytesHex(std::string_view bytes);

} // namespace nemi::fledge
