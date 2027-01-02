# Actor history capture on racing ticks

Base 6f44f4c845. Implementation 6eaa9d1d4f. Shared progress before
integration was 31.4% switched and 58.5% written.

## Native comparison

engine/actor/ActorModule.cpp captures snapshots before tickPeople, including
when a race is active. The newest rewindTicks+1 frames stay in ascending
order. ActorPeople.cpp looks backwards in those frames. Checksums and save
files also use them. The native save includes character and melee state
even when a race never uses lag compensation.

engine/fledge/game/actor.fdg captures the complete frame at the same point,
trims older frames before insertion and then appends. This avoids growing
the array beyond its limit or moving the incoming frame during eviction.
It also trims multiple expired entries after a window change. No expired
frame is recycled or overwritten.

engine/fledge/game/actor_people.fdg uses the array copy operation for whole
columns. The two outer lists now use map with an exact result length.
Each player receives independent bags, strike state, names, times and hit
targets including fresh empty lists. Only the immutable column layout at
is shared as before. No codec, check, race controller or wire layout changed.

## Verification

tests/fledge/modules/actor_history_test.fdg passed 3/3 in both fixed and
float with the actor history JIT filter. The first rollback test mutated
health directly after share_moment without calling before_write. It failed
on restore. The test now invokes that required barrier for an out-of-step
write. It checks retained evicted frames, zero rewind, replay checksums,
all mutable columns, nested ownership and rejection of duplicate strike
targets without mutating the receiving match. The fixed actor_match_test
matched all 32 C++ records across 2,147 ticks.

Isolated JIT comparison on the build volume, same process and alternating
order across eight pairs. Each sample copied a fresh four-player crowd
4,000 times, varying the first input word and retaining 13 frames with the
same push and remove loop in both arms. The reference was the original
copied function from 6f44f4c845. Median time in microseconds fell from
2,205 to 2,043.5 in fixed and from 2,239 to 2,057 in float. This measures
copying with a common queue only. Integrated Release racing times and
checksums remain for the integration pass.
