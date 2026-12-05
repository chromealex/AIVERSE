// ResidentMaterialOptions without the rest of TextureGraphGpuOwner.h, so APIs that take it (GameClient)
// do not pull the texture-graph GPU owner into every unit that declares them (build memory).
#pragma once

namespace aiverse::render::texture_graph {
// Typed native convenience options; the same JSON compiler and request lifecycle
// are used by the Studio/MCP adapter and game hosts.
enum class ResidentAcceptance { CpuReference, FenceOnly };
struct ResidentMaterialOptions {
    ResidentAcceptance acceptance=ResidentAcceptance::CpuReference;
    bool mipmaps=true;
    bool fusePointwise=false;
    bool incremental=false;
    int timeoutMs=60000;
    bool incrementalOutputs=false; // target-bound FenceOnly material path
};
}  // namespace aiverse::render::texture_graph
