# Block F4 batch

2ebe03b8052567bc7e3415f7f098e698a95470fb adds Metal/Vulkan material-aware batch shader builders and dispatch using RtFrameResources, shared geometry/traversal and RT material alpha rules. Mask 5 excludes transmission. Caller certifies table bounds, texture indices, geometry residency, snapshot and coverage. Invalid records skipped by shared traversal cannot certify misses. Shader compilation, native frame invocation and GPU acceptance pending. No builds/tests or main merge.
