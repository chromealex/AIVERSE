#pragma once
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
enum class HybridTraceBackend {Disabled,ScreenOnly,SoftwareCompute,NativeRayQuery};
struct HybridBackendRequest {
 bool enabled=true,allowNative=true,allowSoftware=true,allowScreen=true;
 bool requireHardware=true;
};
struct HybridBackendResources {
 bool screenReady=false,softwareReady=false,nativeSceneReady=false,nativeKernelReady=false;
 // Explicit effect-specific admission; generic fused hybrid kernels still
 // require Metal/Vulkan until independently ported.
 bool softwareGlesReady=false;
};
HybridTraceBackend selectHybridBackend(gfx::Device& dev,const HybridBackendRequest& req,const HybridBackendResources& res);   // engine/fledge/mixed_rays.fdg
// Native scene and kernels must be certified for the requested effect and
// current world/camera snapshot. Screen-only is a capability selection, not
// a GLES implementation. Missing evidence remains unknown.
}
