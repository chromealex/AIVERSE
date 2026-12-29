# AI advice host and transport lifetime

Implementation e2e3997588.

Baseline c94b6a8303. Before integration the progress counter reported 31.3% migrated and 55.5% written.

## Source parity

engine/fledge/game/ai_llm_host.fdg follows libraries/include/nemilib/BehaviorLlmHost.h and BehaviorLlmHostPump.h. The application supplies a bounded queue, label lookup, permission check and future command ingress. The provider payload contains approved labels, numeric facts and options only. Session, ECS identity, revision and expiry stay within the host. A response must contain the four required fields with canonical integer literals and decimal identity strings. Only an offered option or abstention is admissible.

The pump polls at most 32 completions before admitting work for up to 32 ordered actors. It records the request before enqueueing, rechecks permission and the complete request before submitting, and refuses repeated attempts after queue or submission failure. The application calls close explicitly in place of the C++ destructor. Loading or switching projects at the same tick requires an explicit reset with a larger generation. Scope changes, rollback, replay and authority loss invalidate the existing generation.

## Checks

The initial check caught two inline increment statements. Explicit additions fixed them. The pinned compiler then accepted the module. tests/fledge/modules/ai_llm_host_test.fdg passed 4/4 in one filtered interpreter run. The test mirrors tests/ecs_library_access_test.cpp with the same request, two sessions and command 123. A stale completion is dropped. A valid completion creates one future input while the simulation remains waiting. The native envelope fields independently yielded FNV value 8816024273222738705. Additional cases cover oversized and malformed replies, rejected labels, stale permissions and jobs, cancellation, polling limits, duplicate replies and failed submissions. No external provider or filesystem transport was used. A native executable comparison and full numeric suites remain pending.

Next check application integration with the spool transport. The reserved live-edit command collision in Gather Lab is unchanged and documented in fledge-world-ai-llm-bridge.md.
