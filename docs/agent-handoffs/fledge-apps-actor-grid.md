# A shared grid on the standalone actor host
Apps, claude/project-thread-85kgdi.
Implementation 4bc635a047.


Follow engine/net/authority/Session.cpp and launch the shared simulation
with the authority role, configured rate and zero delay. Reuse the
headless mixed installer, world reader and per-player grid records.
The supported case has neither commander connections nor rule scripts.
Those cases still require native hosting.

The CLI fixture adds an owned pawn at (4, 4) and checks one visible
unit after receiving acknowledged inputs. The first compiled probe
failed the unit check. The initial expectation used 100 for full health,
but engine/game/SharedMatch.cpp scales this value to 255. Rebuilt with
the corrected check and separate count, owner and health diagnostics.

The deterministic native and standalone servers both produced
17266802166041903342 at tick 60. The native client against standalone,
standalone against native and both standalone passed UDP admission,
WebSocket reconnect and revocation. The catalog CTest also passed.
actor_server_test.fdg passed four tests per numeric mode including
a scripted grid refusal. No commander or persistence checks here.
