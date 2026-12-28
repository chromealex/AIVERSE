# fledge-media — speed: nothing slower than the C++

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-net-secure.md.

The owner wants no part slower than the C++ (2026-12-28). Changed here, results the same:

- Links: messages go to memory of the host, which gives it once; errors are numbers until somebody asks for the text.
- Movies: heads are read first, tables stay in the bytes; writing counts the room and fills it in one call.
- `sealing.fdg` works on eight blocks at a time, `blake.fdg` on numbers of 64 bits with its rounds written out.
- Effects and notes: rounding and the part after the point without calls. Words of Russian: letters are numbers, not texts.

Times as shares of the C++ (Linux, x64), with the compiler of pull request 79 for links and movies:

| Part | Before | Now |
|---|---|---|
| Tick with 60 bytes / 20 000 bytes | 4.3 / 0.86 | 1.25 / 0.34 |
| Movie: read, write, one sample, lengths of a picture | 1.8, 1.8, 4, 1.7 | 0.75, 0.75, 1.2, 0.5 |
| Effects, notes | 1.2, 1.1 | 0.92, 1.02 |
| Plan of a line | 1.2, short Russian ones 2.8 | 0.8 |
| Sealing 1200 bytes, 64 KB | 1.8, 1.6 | 1.7, 1.3; with 78 and 79: 0.9, 0.7 |
| Blake2b 32, 4096 bytes | 5.5, 7.3 | 1.3, 1.6 |

Checks: old and new code in one program, 0 differ: links 10 000 cases, movies 5 000, codec records 100 000, sealing 20 000, Blake2b 200 000,
effects 1 500, notes 1 500, speech 3 000. CTest: 85 of 85 (Fledge parts of all areas, contact sounds, speech, battles,
list of GPU twins).

Pull request 79 of chromealex/fledge: loops without checks are the likely ones for the C compiler, also with `a[i*k+c]`; small arrays of zeros.
Its checks have not finished.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, the whole suite.

Next: merge pull request 79, agree with the other threads on moving `generated/VERSION`, then land the resonators of contact sounds (four samples
at a time: 1.03 times the C++ with the new compiler, but 2.6 with the present one, so they wait outside the tree). Still slower: Blake2b,
small ticks, short packets. Then no copies of what Fledge has, then rollback, smoothing, reports of desyncs, replication.
