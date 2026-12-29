#pragma once
#include "MarkupSession.h"
#include <span>

namespace nemi::markup {
// Attachment is a copy of the captured image, never a new gameplay frame.
// Output is bounded for chat sharing; normalized marks survive resizing.
struct Image {
    int width{}, height{};
    std::vector<std::uint8_t> rgba;
};
std::optional<Image> attachmentImage(FrameKey frame, std::span<const std::uint8_t> rgba,
                                     const std::vector<Stroke>& strokes, int maxSide=1600);
} // namespace nemi::markup
