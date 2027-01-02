// Adapt synchronous Simulation host operations to generated Fledge callbacks.
// The operation and its captures live until the native call returns. No C++
// exception crosses the C boundary, including from editor and custom hosts.
#pragma once
#include <cstdint>
#include <exception>
#include <type_traits>

namespace nemi::game {

template<class F> struct MatchCallback {
    std::exception_ptr& error;
    F call;
    int64_t failedTick = 0; // the playtest step reserves a negative tick for crashes

    template<class R, class... A> static R invoke(void* ctx, A... args) noexcept {
        auto& self = *static_cast<MatchCallback*>(ctx);
        if (!self.error) {
            try { return self.call(args...); }
            catch (...) { self.error = std::current_exception(); }
        }
        if constexpr (std::is_same_v<R, int64_t>) return self.failedTick;
        return {};
    }
    template<class Callback> operator Callback() { return {invoke, this}; }
};

} // namespace nemi::game
