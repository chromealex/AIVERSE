#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace aiverse::gfx {
// Attribute boundaries in a tightly packed record, including its end.
// The plane for byte offset x begins at x * vertexCount.
struct VertexPlanes {
    uint32_t offsets[9];
    uint32_t count;

    bool valid(size_t bytes) const {
        if (!count || count > 8 || offsets[0] || !bytes) return false;
        for (uint32_t i = 0; i < count; ++i)
            if (offsets[i] >= offsets[i+1]) return false;
        return bytes % offsets[count] == 0;
    }
    size_t address(size_t bytes, size_t base, size_t field, size_t width) const {
        const size_t stride = offsets[count];
        return field * (bytes / stride) + (base / stride) * width;
    }
    // Called only after valid(). Write directly to mapped GPU storage.
    void pack(void* output, const void* input, size_t bytes) const {
        const size_t stride = offsets[count], vertices = bytes / stride;
        const auto* src = static_cast<const unsigned char*>(input);
        auto* dst = static_cast<unsigned char*>(output);
        for (uint32_t a = 0; a < count; ++a) {
            const size_t field = offsets[a], width = offsets[a+1] - field;
            for (size_t i = 0; i < vertices; ++i)
                std::memcpy(dst + field * vertices + i * width, src + i * stride + field, width);
        }
    }
};
} // namespace aiverse::gfx
