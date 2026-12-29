#pragma once
// The pointer over a flat panel of Studio, over flat_hand.fdg: a choice, a drag, a way over the panel, and the keys next to them.
#include <cstdint>
#include <vector>

namespace nemi::fledge {
// What stays between two samples of the input.
struct FlatHand {
    double pressX = 0, pressY = 0, travel = 0;
    double pressure = 1; // of the pen
    int32_t held = 0, dragging = 0, aborted = 0;
};
enum class FlatEventKind : int32_t {
    Select, DragStart, Drag, DragEnd, DragCancel, Pan, Zoom, Hover, Rotate, Delete, Cancel, Undo, Redo, Rename, Focus, Duplicate
};
struct FlatSample {
    double x, y; // where the pointer is now
    float motionX, motionY, panX, panY, zoom, pressure;
    int32_t left, middle, right;
    int32_t pointer, moved, pen; // is it a sample of a pointer; did it move with no button down; is it a pen
    int32_t draws, lists;        // drawing on the panel; a list of objects, where the keys do other things
    int32_t rotates, deletes, cancels, rightEnds, undoes, redoes;
    FlatEventKind command; // Rename, Focus, Duplicate or 0
};
struct FlatEvent {
    double x, y, dx, dy, amount;
    FlatEventKind kind;
};
std::vector<FlatEvent> flatEvents(const FlatHand& before, const FlatSample& sample);
FlatHand flatNext(const FlatHand& before, const FlatSample& sample);
} // namespace nemi::fledge
