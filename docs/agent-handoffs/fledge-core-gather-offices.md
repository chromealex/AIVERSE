# Depot leadership and delegation

Implementation 1116453685.

Based on 32bbe02b5c. Compared sampleCommunity and prepareCommunity in
examples/native/universal_ai_gather/native/Community.h. Reuse the shared
mind_groups nomination, expiry and assignment routines. The caller supplies
worker eligibility and observed discipline plus delivery scores. Set the
election sample before turns.give and consume only the organization channel.
Persist the group board, links and hierarchy without a group plan.

Fixed the initial integer width diagnostics for the two rights masks.
The focused interpreter test passed with three workers, delegation expiry,
leader loss, reelection on the next grant and an unavailable depot.
The native match and integrated checks remain pending until the next
build window.
