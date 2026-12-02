# LumaWeave — exact custom opaque receiver bridge

Base: 0482f57187dcd3515882a63d08abc8a7e6a2326e. Implementation only; QA deferred.

Renderer3D::drawCustomOpaqueAo pairs an ordinary custom draw with complete immutable indexed source records and a depth-equal native HDR receiver replay. It admits the records through the existing automatic software capture; raw sources deliberately cannot seed static temporal history. The primary colour/depth draw is retained even if the capture rejects. A depthless, non-occluding background can use drawCustomAoBackground. The renderer counts explicitly admitted opaque callbacks, instead of enabling a blanket customSourcesCertified assertion.

Initial receiver route: exactly one custom receiver producer; no uncertified opaque callback or opaque immediate-mesh competitor; opaque-only, native exact-depth replay support, no simultaneous specular or motion MRT. The existing model MRT is opened over loaded primary HDR/depth; replay uses identical geometry/shading and writes the signed normal/indirect diffuse sideband before models. The producer must supply a depth-equal, depth-write-disabled three-attachment HDR pipeline, no different LOD, discard or geometry state. Replay failure suppresses the AO composite for the view; original ordinary colour has already been rendered. Callbacks and refusal state reset at beginScene/discard. The bridge does not by itself certify any custom shader or scene.

Changed Renderer3D.h/.cpp and Renderer3DRayTracing.cpp. Next wire exact bounded planetary terrain. Physical shader/attachment/depth parity, failure recovery and ordinary rendering regression remain outstanding. No test run or merge.
