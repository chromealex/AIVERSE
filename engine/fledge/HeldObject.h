// An object of Fledge in a memory of its own, on the side of C++ (docs/fledge-in-engine.md, "Objects with state").
#pragma once
#include "engine/fledge/Call.h"
#include <type_traits>

namespace nemi::fledge {

// Fn: what the export gives that makes the object.
template <class Fn> class HeldObject {
public:
    template <class Make> HeldObject(int64_t bytes, Make make) : memory_(nemi_fdg_memory_new(bytes)) {
        const fledge::detail::InMemory here(memory_);
        object_ = make();
    }
    ~HeldObject() { nemi_fdg_memory_free(memory_); }
    HeldObject(const HeldObject&) = delete;
    HeldObject& operator=(const HeldObject&) = delete;

    template <class... Args> int64_t call(Args... args) const {
        const fledge::detail::InMemory here(memory_);
        return object_.fn(object_.ctx, args...);
    }

private:
    fl_memory* memory_;
    Fn object_{};
};

// One value of C++ that has the fields of a struct of Fledge, as an array of one.
template <class Array, class T> Array sameLayout(T& value) {
    using Item = std::remove_pointer_t<decltype(Array::ptr)>;
    static_assert(sizeof(Item) == sizeof(T) && alignof(Item) == alignof(T));
    return {reinterpret_cast<Item*>(&value), 1};
}

} // namespace nemi::voice
