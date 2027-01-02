# Gather Lab confirmed inputs

Implementation f894853e15.

Compared CommunityInput in CommunityServerExtension.cpp with match_host.Machine and game/community_session. The reference simulation consumes only final batches, without recording or a command sink. Its replies must be from the speaker, with no sequence, precisely one tick ahead. The relay owns sequencing. Malformed batches are rejected before injection. Checksums retain the latest 256 entries.

The first check required preserving the signed checksum bits in u64. Two interpreted tests on Gather Lab then passed in both fixed and float, including tick checks, session state, codec, expiry and checksum eviction. No real spool, sockets or provider. The project command collides with reserved live edit 0x7ffe in both ServerMatch.cpp and match_host. Keep the reservation. Next implement project configuration and room lifetime. Before integration 31.3% switched, 56.2% written.
