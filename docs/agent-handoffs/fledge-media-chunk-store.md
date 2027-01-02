# Downloading and mounting split packs

Implementation c987bffefa.

Compared Chunks.h, Chunks.cpp, the pack digest wrappers and pack_loads.cpp.
chunk_store now runs the chunk_loads decisions against real files and
asynchronous transfer callbacks. It stages downloads, verifies the digest in
bounded reads, validates the header and exposes the part to actor_content.
As in C++, remounting an existing cache checks its header. The ordinary
offline reader never starts a network transfer. HTTP and Android VM setup
remain platform operations. Native clients still use the C++ manager.

The native pack_chunk_manager_sources_cache_and_tampering filter passed.
The deterministic Fledge replay matched 58debeb6ca0a226b across the 150
recorded C++ sessions with 40 polls each. The module runner passed pack_cache,
chunk_store and actor_content including retries, failure messages, adjacent
parts and reading a cell after download and cache remount. Actor content
also passed five targeted cases per numeric mode before integration.

Next, check the Release runner against native content fixtures. Live remote
mirrors and protected builds have not been tested here.

## Integrated verification at c910c53859

The shared branch includes the regenerated game translation unit. Clang
syntax validation passed. The nine module fixtures passed together
(pack_cache, chunk_store, actor_content, actor_stream_world, twin_pairs,
field_permissions, nature_rigid, system_registration, module_callbacks).
After integration chunk_store passed 4/4 and actor_content 5/5 in both
numeric modes.

Built the arm64 deterministic Release kit with 7e23e18aa9. Root CMake
compiled nemi_headless from the kit without the compiler on PATH or the
C++ game library. The runner passed the CLI and replay smoke tests,
seven native comparisons and all three restoration paths on 30 templates.
Native and Fledge saves resumed in both directions for loose, stored and
split actor worlds with checksum 16446338482562249221 at tick 20.

Skirmish, default map, seed 1, one worker, headless_speed.py with 12
alternating pairs against the pre-switch Release binary from 257968fad3.

| Ticks | Checksum in both | C++ loop ms | Fledge loop ms | C++ p95 us | Fledge p95 us |
|---|---|---:|---:|---:|---:|
| 1200 | 3903ba358c23ab26 | 100.5 | 86 | 199.5 | 198 |
| 2400 | 6b8c4058502650e5 | 252 | 220 | 234.5 | 226 |

Progress was 31.3% switched and 58.4% written. This benchmark covers
simulation speed only. Network throughput and the full engine suite remain
unchecked for this revision. Next, verify host adapters before retiring
the native callers.
