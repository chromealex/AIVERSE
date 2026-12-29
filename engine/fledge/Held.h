// An object of Fledge with a memory of its own (docs/fledge-in-engine.md, "Objects with state").
#pragma once
#include <functional>
#include <new>
#include <string>
#include <utility>
#include "engine/fledge/Call.h"

namespace nemi::fledge::detail {
// `Function` is what Fledge gave, a C function with a context.
template <class Function> class Held {
public:
    using Make = std::function<Function(const std::string& saved)>;   // "" for a new one, else what the one before wrote down
    explicit Held(Make make) : make_(std::move(make)) { renew({}); }
    ~Held() { nemi_fdg_memory_free(memory_); }
    Held(const Held&) = delete;
    Held& operator=(const Held&) = delete;

    template <class... Args> auto change(Args... args) {
        const Inside inside(memory_);
        return function_.fn(function_.ctx, args...);
    }
    template <class... Args> auto ask(Args... args) const {
        const ThreadMemory memory;
        return function_.fn(function_.ctx, args...);
    }
    // Makes a new object out of what the old one wrote down, and frees all that the old one left behind.
    void renew(const std::string& saved) {
        fl_memory* fresh = nemi_fdg_memory_new(0);
        if (!fresh) throw std::bad_alloc();
        {
            const Inside inside(fresh);
            function_ = make_(saved);
        }
        if (memory_) nemi_fdg_memory_free(memory_);
        memory_ = fresh;
    }

private:
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        Inside(const Inside&) = delete;
        Inside& operator=(const Inside&) = delete;
        fl_memory* before;
    };
    Make make_;
    fl_memory* memory_ = nullptr;
    Function function_{};
};
} // namespace nemi::fledge::detail
