# Block B3

Commit efad9b36614096294b14d27f3a5d9aac74810d7e adds shared GLSL/MSL directional sampling from host-provided candidate ranges, spatial and visibility weights, revision/age validation and finest valid cascade selection. Query ABI 48 bytes, candidate ABI 32 bytes, output float4 RGB/confidence. Host must supply candidate geometry and independently established visibility. RHI dispatch, cascade storage/scheduling, native GI integration and multi-bounce remain pending. No builds/tests or main merge.
