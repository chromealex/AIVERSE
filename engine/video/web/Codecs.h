// One codec of the browser for the C++ of VideoCodecWeb.cpp and VideoEncoderWeb.cpp (engine/platform/web/fledge/web/codecs.fdg).
#pragma once
#include "engine/platform/web/fledge/Web.h"
#include "engine/platform/web/fledge/generated/nemi_web_fdg.h"

#include <cstddef>
#include <utility>

namespace nemi::video::web {

inline void* codecEars() {
    static void* const ears = [] {
        nemi::web::hearErrors();
        void* all = nemi_web_fdg_codec_ears();
        nemi_web_fdg_keep();
        return all;
    }();
    return ears;
}

class Codec {
public:
    explicit Codec(bool movie) : movie_(movie) {}
    Codec(const Codec&) = delete;
    Codec& operator=(const Codec&) = delete;
    ~Codec() { take(nullptr); }
    void take(void* next) {
        if (void* gone = std::exchange(one_, next)) nemi_web_fdg_codec_close(gone, movie_);
    }
    void* get() const { return one_; }
    bool broken() const { return !one_ || nemi_web_fdg_codec_broken(one_); }
    size_t waiting() const { return one_ ? size_t(nemi_web_fdg_codec_waiting(one_, movie_)) : 0; }

private:
    void* one_ = nullptr;
    bool movie_;
};

} // namespace nemi::video::web
