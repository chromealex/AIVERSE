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
