# Stage 3D.8.4.13

Commits d1ef30de0cfd89e4053437ed8e95da9ed2b38d40 and b30a6527b2a9c01ae11f59e0cbc0e271b4bd3d6a add normalized surface-area proxy and adaptive refit/rebuild controller. Default ratio 1.5, configurable rebuild permission, deferred rebuild retains valid refitted tree. Topology changes require permitted rebuild. Budget counts entries, not wall time or peak memory; copies are used. Caller must validate snapshot revision semantics before controller update. GPU streaming, sparse refit, signed atlas, native integration and tests pending. No builds or main merge.
