// What the decoders and encoders of this folder share: one codec of engine/video/windows/fledge/codecs.fdg.
#pragma once
#include "engine/fledge/ThreadEnd.h"
#include "engine/video/windows/fledge/generated/nemi_codecs_fdg.h"
#include <cstdint>

namespace nemi::video {

// Held during calls. The functions give numbers and free what they made; a thread keeps one small block, which goes with it.
struct CodecMemory {
    struct End {
        static void run() { nemi_codecs_fdg_thread_end(); }
    };
    CodecMemory() { fledge::detail::atThreadEnd<End>(); }
};

struct SystemCodec {
    alignas(16) uint8_t state[208] = {};   // codecs.BYTES
    SystemCodec() = default;
    SystemCodec(const SystemCodec&) = delete;
    SystemCodec& operator=(const SystemCodec&) = delete;
    ~SystemCodec() {
        const CodecMemory memory;
        nemi_codecs_fdg_close(state);
    }
    void reset(bool pictures) {
        const CodecMemory memory;
        nemi_codecs_fdg_reset(state, pictures);
    }
    void flush() {
        const CodecMemory memory;
        nemi_codecs_fdg_flush(state);
    }
    // `put` gives a sample, `pull` takes what is ready; a full codec wants the second before it takes the sample.
    template <class Put, class Pull> static bool feed(Put&& put, Pull&& pull) {
        int taken = put();
        if (taken == 2) {
            if (!pull()) return false;
            taken = put();
        }
        return taken == 1 && pull();
    }
};

} // namespace nemi::video
