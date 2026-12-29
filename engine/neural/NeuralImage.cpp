// SYNAPSE N5: tiled image filter. The network math runs in NeuralSession (NeuralOps.h, GPU twin GpuNeural.h); the pixels are
// engine/fledge/neural_picture.fdg: control code and file formats, outside the GPU twin rule.
#include "engine/neural/NeuralImage.h"

#include "engine/fledge/Call.h"
#include "engine/neural/OnnxReader.h"

#include <algorithm>

namespace nemi::neural {
namespace {
using namespace fledge::detail;

// Pictures of which Fledge can count the bytes.
bool sized(uint64_t width, uint64_t height) { return width > 0 && height > 0 && height <= kMost && width <= kMost / 4 / height; }
bool sound(const ImageRGBA8& p) { return sized(p.width, p.height) && p.pixels.size() == size_t(p.width) * p.height * 4; }
Items bytes(const std::vector<uint8_t>& list) { return items(std::span<const uint8_t>(list)); }
} // namespace

bool NeuralImageFilter::loadFile(const std::string& path, const ImageFilterOptions& options, std::string& error) {
    NeuralModel m;
    if (!loadOnnxFile(path, m, error)) return false;
    return load(m, options, error);
}

bool NeuralImageFilter::load(const NeuralModel& model, const ImageFilterOptions& options, std::string& error) {
    model_ = model;
    options_ = options;
    scale_ = 0;
    if (model_.inputs.size() != 1 || model_.outputs.empty()) { error = "image model needs one input and one output"; return false; }
    const Shape& in = model_.inputs[0].shape;
    if (in.size() != 4 || (in[1] != 3 && in[1] != -1)) { error = "image model input must be [1, 3, H, W]"; return false; }
    if (options_.tile == 0) { error = "tile size must be positive"; return false; }
    input_ = model_.inputs[0].name;
    output_ = model_.outputs[0].name;
    const int64_t side = options_.tile + 2 * options_.halo;
    SessionOptions so = options_.session;
    so.inputShapes = {{input_, Shape{1, 3, side, side}}};
    if (!session_.create(model_, so, error)) return false;
    const Shape* out = session_.outputShape(output_);
    if (!out || out->size() != 4 || (*out)[1] != 3 || (*out)[2] != (*out)[3] || (*out)[2] % side != 0) {
        error = "image model output must be [1, 3, s*H, s*W]";
        return false;
    }
    scale_ = uint32_t((*out)[2] / side);
    return true;
}

bool NeuralImageFilter::apply(const ImageRGBA8& in, ImageRGBA8& out, std::string& error) {
    if (!scale_) { error = "no model loaded"; return false; }
    const uint32_t s = scale_, T = options_.tile, H = options_.halo, side = T + 2 * H;
    if (!sound(in) || !sized(uint64_t(in.width) * s, uint64_t(in.height) * s)) { error = "bad image"; return false; }
    out = resizeBilinear(in, in.width * s, in.height * s);   // alpha (and a fallback for nothing else)
    const std::span<float> x = session_.input(input_);
    tiles_ = 0;
    for (uint32_t ty = 0; ty < in.height; ty += T) {
        for (uint32_t tx = 0; tx < in.width; tx += T) {
            {
                const ThreadMemory memory;
                nemi_fdg_net_picture_take(view(x), bytes(in.pixels), int(in.width), int(in.height), int(tx) - int(H), int(ty) - int(H), int(side));
            }
            if (!session_.run()) { error = session_.lastError(); return false; }
            const uint32_t w = std::min(T, in.width - tx) * s, h = std::min(T, in.height - ty) * s;
            const ThreadMemory memory;
            nemi_fdg_net_picture_put(bytes(out.pixels), view(session_.output(output_)), int(out.width), int(tx * s), int(ty * s), int(w), int(h), int(side * s),
                                     int(H * s));
            ++tiles_;
        }
    }
    return true;
}

ImageRGBA8 resizeBilinear(const ImageRGBA8& in, uint32_t width, uint32_t height) {
    if (!sound(in) || !sized(width, height)) return {};
    ImageRGBA8 out{width, height, std::vector<uint8_t>(size_t(width) * height * 4)};
    const ThreadMemory memory;
    nemi_fdg_net_picture_resize(bytes(out.pixels), int(width), int(height), bytes(in.pixels), int(in.width), int(in.height));
    return out;
}

double psnrRgb(const ImageRGBA8& a, const ImageRGBA8& b) {
    if (a.width != b.width || a.height != b.height || !sound(a) || !sound(b)) return 0;
    const ThreadMemory memory;
    return nemi_fdg_net_picture_closeness(bytes(a.pixels), bytes(b.pixels));
}

bool readPpm(const std::vector<uint8_t>& file, ImageRGBA8& out) {
    if (file.size() > kMost) return false;
    const ThreadMemory memory;
    const std::vector<int> head = copiedAs<int>(nemi_fdg_net_picture_ppm(bytes(file)));
    if (head.empty() || !sized(uint64_t(head[0]), uint64_t(head[1]))) return false;
    out = {uint32_t(head[0]), uint32_t(head[1]), std::vector<uint8_t>(size_t(head[0]) * size_t(head[1]) * 4)};
    nemi_fdg_net_picture_from_ppm(bytes(out.pixels), bytes(file), head[2]);
    return true;
}

std::vector<uint8_t> writePpm(const ImageRGBA8& im) {
    if (!sound(im)) return {};
    const ThreadMemory memory;
    return copiedAs<uint8_t>(nemi_fdg_net_picture_to_ppm(bytes(im.pixels), int(im.width), int(im.height)));
}

} // namespace nemi::neural
