# Bunker Wars caster host

Implementation ea6d387867.

Base `d2d675760a`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared `games/bunker-wars/native/bw-ai/BwAISkills.cpp` and the
existing targeting functions in `games/bunker-wars/fledge/skills.fdg`.
`engine/fledge/game/bw_ai_skills.fdg` reads effects through four
payload edges, infers the caster from the first non-delivery effect,
and applies the profile delay to the compact list of owned active
abilities. A configured None still allows inference. The current level,
resource costs and screen restrictions come from engine owners.

The tick reads the shared Bunker Wars world, passes point states,
movement, status and targeting data to the existing game algorithms,
and consumes random draws only when the algorithm reports using them.
The host supplies cast and send_percent callbacks. Use prepare_to_send
for ordinary unit orders. Follow-ups include hypnosis retries, illusions
and teleport. Slots update in reverse order. Name lookup and role
mapping stay in bw_ai_config.

`tests/fledge/modules/bw_ai_skills_test.fdg` passed 6/6 fixed and
6/6 float under the pinned interpreter filter `bw skills`. The
temporary package included engine sources, C support files, lock and
manifest, plus battle, ranks, skills and script from the game. The
first staging attempt missed gpu.c. The initial BFG test assumed a
long route sufficed. The actual worth_a_gun test compares squared
straight distance divided by squared route length against 9/4.
The final case checks its other criterion, a nearer point of the
same opponent, while varying route access and timer readiness.
The tests also exercise effect priority and depth, ownership and
slot delays, targeting with an ECS world, dormant and blocked casters,
RNG preservation and deferred orders.

No native run, full controller comparison or build. Next verify actual
command submissions and continuation after restoring an active move
task under the complete controller.
