#include "JitterBuffer.h"
#include <algorithm>

namespace nemi::voice {

FrameKind JitterBuffer::pull(std::span<float> out) {
    std::fill(out.begin(), out.end(), 0.f);
    if (out.size() != size_t(kVoiceFrameSamples)) return FrameKind::Silence;
    const auto [kind, packet] = queue_.next();
    switch (kind) {
    case FrameKind::Silence: break;
    case FrameKind::Fec: decoder_.decodeFec(packet, out); break;
    case FrameKind::Concealed: decoder_.conceal(out); break;
    case FrameKind::Decoded:
        if (decoder_.decode(packet, out)) break;
        decoder_.conceal(out);
        queue_.broken();
        return FrameKind::Concealed;
    }
    return kind;
}

} // namespace nemi::voice
