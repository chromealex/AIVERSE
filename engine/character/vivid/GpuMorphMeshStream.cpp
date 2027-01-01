#include "GpuMorphMeshStream.h"
#include <limits>

namespace nemi::vivid {
namespace {
constexpr std::size_t kMostBytes = 512ull * 1024 * 1024;
constexpr const char* kWho = "VIVID mesh stream";
} // namespace

bool GpuMorphMeshStream::initialize(gfx::Device& device, std::span<const render::ModelVertex> vertices) {
    release();
    error_.clear();
    if (!device.supportsCompute()) return error_ = "VIVID mesh stream: compute is not available", false;
    if (vertices.empty() || vertices.size() > kMostBytes / (2 * sizeof(render::ModelVertex)))
        return error_ = "VIVID mesh stream: vertex count or 512 MiB budget exceeded", false;
    FaceCard::Shared data;
    data.vertices = vertices.data(), data.vertexCount = vertices.size();
    if (!card_.share(device, data, false, true, kWho, error_) || !card_.own(device, vertices.size(), 0, false, true, true, kWho, error_)) return false;
    device_ = &device;
    return true;
}

bool GpuMorphMeshStream::dispatch(gfx::BufferHandle deformed, std::size_t deformedVertexCount) {
    if (!ready()) return error_ = "VIVID mesh stream: invalid deformer buffer or vertex count", false;
    if (!card_.pack(*device_, deformed, deformedVertexCount, kWho, error_)) return false;
    error_.clear();
    return true;
}

bool GpuMorphMeshStream::download(std::span<render::ModelVertex> output) const {
    return ready() && output.size() == vertexCount() && device_->readBuffer(vertexBuffer(), output.data(), output.size_bytes());
}

void GpuMorphMeshStream::release() noexcept {
    if (device_) card_.drop(*device_);
    device_ = nullptr;
}

} // namespace nemi::vivid
