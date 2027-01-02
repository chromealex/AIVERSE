# ECS owner diagnostics and concurrent snapshot requests

Base `cbcbb0f370`, plan `44c7419425`, implementation `4634f6d25f`.
Last team progress was 31.4% switched and 59.4% including Ready.

## Contract

Use `ecs_threads.owner()` on the owner and pass the token to
`ecs_threads.audit(token)` when binding a recorder. In ecs_world an optional
owner predicate now protects reads, writes, names, ordered destruction and
structural reporting. The default local recorder keeps its previous behavior.
Only ecs_threads imports OS symbols. On Apple the thread ID uses
pthread_mach_thread_np with pthread_self, avoiding ownership of a Mach port.

The initial attempt to put the entire registry in a mutex failed with
FDG0012. Its closures cannot be shared across tasks. Instead create a
store on the owner and pass only its queue to workers. Each request gives a
one-shot reply channel. Call drain on the owner at the desired tick boundary
before waiting on tasks. The owner takes a batch under the mutex, unlocks,
then keeps each snapshot through the existing registry. Requests that arrive
later wait for the next drain. Failure sends the constructor error with ticket
zero. Restore and release valid tickets on the same store. Release every ticket
before discarding the store. A worker waiting for a reply needs an active owner.

## Verification

Clang C++20 -O2 built tests/fledge/compare/old_sums/ecs_threads.cpp with
NEMI_NUMERIC_FLOAT=0 and 1. Both runs printed the same lines.

- `000000` for component, read, resource, resource read, structural and name counts after a foreign call.
- `513 3 15 5 112` for four concurrent snapshots, three shared pages, changed values and owner read diagnostics.
- `256 256 256 256 -1` for four isolated copies after a live mutation.

In tests/fledge/modules/ecs_threads_test.fdg a spawned task exercised the
owner token and its own token with local storage. Four tasks submitted real
requests before a single drain. The same row constructor counts, sharing,
values and diagnostics held, including repeated rollback to each ticket.
A separate error test rejected the first request, retained the second and
checked reply closure, release and retry. Fixed and float passed 9/9 each
in both normal and interpreted tests. Target checks succeeded for Linux,
Windows, iOS and Android. Only macOS ran these tests. A small standalone
Apple ID probe also compiled in release mode.

Regression modules passed in both numeric modes. Counts include dependencies.
Normal and interpreted runs passed copy 10/10, audit 8/8, cow 14/14,
packed 16/16 and capture 9/9. Normal runs passed registry 11/11 and journal 9/9.

## Open

Keep engine/core/ECS.h outside Ready. C++ allows concurrent copies directly
from the same quiescent world. The Fledge queue captures at drain time and
requires owner participation. A directly shared registry would need safe
support for function-bearing data in the runtime. Check OS linkage on each
remaining platform before adopting this optional host there. No full build,
generated files or landing.
