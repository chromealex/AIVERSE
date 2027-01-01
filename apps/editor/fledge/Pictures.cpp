#include "Pictures.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

namespace {

std::string bytes(const fl_arr_u8& made) {
    return made.len ? std::string(reinterpret_cast<const char*>(made.ptr), size_t(made.len)) : std::string();
}

// The parts one after another, and their lengths.
struct Joined {
    std::string all;
    std::vector<int32_t> lengths;
    explicit Joined(std::span<const std::string> parts) {
        for (const auto& part : parts) {
            all += part;
            lengths.push_back(int32_t(part.size()));
        }
    }
    std::span<const uint8_t> data() const { return {reinterpret_cast<const uint8_t*>(all.data()), all.size()}; }
};

} // namespace

std::vector<uint8_t> resizedPicture(Pixels from, int w, int h) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_picture_resized(items(from.px), from.w, from.h, w, h));
}

Paint pictureEdge(Pixels from) {
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_picture_edge(items(from.px), from.w, from.h);
    return {made.r, made.g, made.b, made.a};
}

void flattenPicture(std::span<uint8_t> px, Paint on) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_flatten(items(px), value(on));
}

void blitPicture(Canvas to, Pixels from, int x, int y, float opacity) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_blit(items(to.px), to.w, to.h, items(from.px), from.w, from.h, x, y, opacity);
}

void fillPicture(Canvas to, int x, int y, int w, int h, Paint paint) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_fill(items(to.px), to.w, to.h, x, y, w, h, value(paint));
}

void maskPicture(Canvas to, PictureMask shape, float radius) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_mask(items(to.px), to.w, to.h, int32_t(shape), radius);
}

void drawPicture(Canvas to, Pixels from, const TurnedPicture& place) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_quad(items(to.px), to.w, to.h, items(from.px), from.w, from.h, value(place));
}

void drawLetters(Canvas to, int x, int y, std::string_view text, Paint paint, int scale) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_letters(items(to.px), to.w, to.h, x, y, given(text), value(paint), scale);
}

std::vector<uint8_t> averagedPicture(Pixels from, int w, int h, bool mean) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_picture_averaged(items(from.px), from.w, from.h, w, h, mean));
}

std::vector<uint8_t> shrunkPicture(Pixels from, int w, int h) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_picture_shrunk(items(from.px), from.w, from.h, w, h));
}

void turnGreenDown(Canvas normals) {
    const EditorMemory memory;
    nemi_editor_fdg_picture_green_down(items(normals.px), normals.w, normals.h);
}

std::vector<uint8_t> markPicture(int size) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_icon_mark(size));
}

std::vector<uint8_t> pagePicture(int size) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_icon_page(size));
}

std::vector<uint8_t> haloPicture(std::span<const uint8_t> art, int size, int step) {
    const EditorMemory memory;
    if (size <= 0 || art.size() < size_t(size) * size_t(size) * 4) return {};
    return copiedAs<uint8_t>(nemi_editor_fdg_icon_halo(items(art), size, step));
}

std::string iconBitmap(Pixels from) {
    const EditorMemory memory;
    return bytes(nemi_editor_fdg_icon_bitmap(items(from.px), from.w, from.h));
}

std::string iconRuns(std::span<const uint8_t> px) {
    const EditorMemory memory;
    return bytes(nemi_editor_fdg_icon_runs(items(px)));
}

std::string icoFile(std::span<const int32_t> sizes, std::span<const std::string> parts) {
    const Joined joined(parts);
    const EditorMemory memory;
    return bytes(nemi_editor_fdg_ico(items(sizes), items(std::span(joined.lengths)), items(joined.data())));
}

std::string icnsFile(std::string_view names, std::span<const std::string> parts) {
    const Joined joined(parts);
    const EditorMemory memory;
    return bytes(nemi_editor_fdg_icns(given(names), items(std::span(joined.lengths)), items(joined.data())));
}

} // namespace nemi::fledge
