// What the decoders and encoders of this folder share: one codec of engine/system/fledge/codecs_android.fdg.
#pragma once
#include "engine/system/fledge/Memory.h"

namespace nemi::video {

// What comes back for each result (codecs_android.fdg says what the numbers are): `Class::take(planes, numbers, size, flags, time)`.
struct Planes {
    const uint8_t *y, *u, *v;   // v only for three planes; of sound and coded samples only y, the data
};
enum : int32_t { kWholePicture = 1, kConfiguration = 2 };   // flags

struct SystemCodec {
    int64_t cells[32] = {};
    SystemCodec() = default;
    SystemCodec(const SystemCodec&) = delete;
    SystemCodec& operator=(const SystemCodec&) = delete;
    ~SystemCodec() {
        const native::Memory memory;
        nemi_system_fdg_media_close(row());
    }
    void reset() {
        const native::Memory memory;
        nemi_system_fdg_media_reset(row());
    }
    fl_arr_long row() { return {cells, 32}; }
};

// `f(planes, a, b, c, d, size, flags, time)` as a function of Fledge; it must outlive the call.
template <class F> auto taker(F& f) {
    return fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void{
        [](void* to, void* y, void* u, void* v, int32_t a, int32_t b, int32_t c, int32_t d, int32_t size, int32_t flags, int64_t time) {
            (*static_cast<F*>(to))(Planes{static_cast<const uint8_t*>(y), static_cast<const uint8_t*>(u), static_cast<const uint8_t*>(v)}, a, b, c, d, size, flags, time);
        }, &f};
}

inline void* bytes(const void* p) { return const_cast<void*>(p); }

} // namespace nemi::video
