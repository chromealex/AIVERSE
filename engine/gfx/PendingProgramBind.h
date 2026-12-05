#pragma once
// Whether a pipeline bind may skip its draws while the program's build is still pending instead of waiting
// for the driver. Only the GL device with deferred builds and KHR_parallel_shader_compile skips; the rule is
// kept here, without GL types, so it is testable without a GPU.
//
// Never skipped:
// - a shader made with ShaderDesc::requireLinkedProgram (linked at creation; its HDR variant keeps the flag),
// - any bind inside a pass made with PassDesc / RenderTargetPassDesc::requireLinkedPrograms: a pass that draws
//   once into a texture it keeps (capture, bake, cached field) would otherwise stay empty for good,
// - with AIVERSE_BLOCKING_SHADERS set (the waiting bind of earlier builds).

namespace aiverse::gfx {

struct PendingProgramBindState {
    bool deferredBuild = false;        // Device::setDeferredShaderBuild(true)
    bool parallelCompile = false;      // KHR_parallel_shader_compile: the driver builds in the background
    bool blockingBinds = false;        // AIVERSE_BLOCKING_SHADERS
    bool shaderRequiresLinked = false; // ShaderDesc::requireLinkedProgram (also on its HDR variant)
    bool passRequiresLinked = false;   // PassDesc / RenderTargetPassDesc::requireLinkedPrograms of the open pass
};

constexpr bool bindMaySkipPendingProgram(const PendingProgramBindState& s) {
    return s.deferredBuild && s.parallelCompile && !s.blockingBinds && !s.shaderRequiresLinked &&
           !s.passRequiresLinked;
}

} // namespace aiverse::gfx
