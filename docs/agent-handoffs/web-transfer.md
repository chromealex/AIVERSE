# Web transfer

From d7206580d0. Compare early raw player downloads and precompressed Brotli variants against existing raw and gzip Release deployments. Verify repeat visits and absence of duplicate payloads.

7db4c690da9c342710342cc3b43c0155ae18a9e6 — docs/features/web-transfer.json, build roadmap and policy. Staged checks and feed passed. Next compare raw and negotiated release loads.

9f205661c00bc719518cab5ee99cdbf281ef982e — CMakeLists.txt, cmake/WebPlayerShell.cmake, tools/web/{serve,stage_static}.py, tests/web/{serve,stage_static}_test.py, docs/renderbench-walk-web.md. Preview and staging scripts passed before final HTTP/1.1 regression assertion. Chrome repeat raw HTTP/1.0 re-downloaded WASM, HTTP/1.1 reused it. Next verify final staged assets and CTest.
