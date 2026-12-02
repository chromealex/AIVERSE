# Check deformation buffer size before allocation

PR 283, issue 260. The vertex byte count uses a wide intermediate on every architecture.

Implementation paths: engine/render/RtDeform.cpp.

Combined native and platform verification is pending.
