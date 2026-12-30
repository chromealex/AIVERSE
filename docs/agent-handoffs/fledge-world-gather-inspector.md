# Gather Lab local component inspection

Implementation 59c9530575.

Started after `8be1c899c0`. Last reported progress was 31.3% switched and 56.4% written.

## Native comparison

`examples/native/universal_ai_gather/native/GatherModule.cpp::inspectComponents`
forwards to `CommunityInspector.h::append`. The Fledge counterpart is
`game/gather_inspector.append(l,state,actor,components,schemas)`. The host
supplies the installed gather module, optional community lab, generation-checked
actor and two existing JSON objects. Only local developer tools should use
these values. Nothing is published to a player snapshot or a provider.

The query appends GatherProgress, CommunitySociety, CommunityEvidence,
CommunityCreativeHistory, CommunityLlmStrategy and CommunityStory only
for existing components. It builds noneditable field schemas, sorts contacts
and workers by packed handle and preserves native row limits. Live references
use a decimal string for packed ID plus one. Historical IDs remain decimal
strings with no link. Evidence, leases, creative history and strategy advice
use their existing owner validators.

`game/gather_journal.valid` checks the QuestJournal.h and
NarrativeScenePersistence.h structural invariants without running an archive
writer on live state. Objective counts come from the installed quest book,
choice ticks from the taken table, and line ticks from the backlog.

## Checks

`tests/fledge/modules/gather_inspector_test.fdg` loads the shipped project and
steps two ticks. The community cases check the match checksum around inspection,
schemas, stale handles, 64-bit values, journal and line limits, choice timing,
an invalid journal, evidence provenance, a completed sequence and cached advice.
The last cases seed specific historical records locally without external calls.

The bare variant initially failed because `gather_module.install` only called
the host's connection hook when a community existed. The host needs to retain
the gather module even when there is no community state.
Using `project_modules.attach_collect` now captures the installation result
directly while preserving the original guard. The bare test checks that only
GatherProgress appears and that unrelated fields remain intact. A separate
test inserts 70 contacts in reverse order and verifies sorting before the
64-row limit, the total count and stale endpoints.

The pinned interpreter passed 5/5 fixed and 5/5 float with the
`gather inspector` filter. No native build or provider request ran.
Next verify that the local host exposes the query separately from
viewer-filtered presentation when the remaining callers switch.
