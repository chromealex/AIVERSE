# fledge-apps, stage 43: what was slower than the C++ before is sped up

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-softlock.md, target `6.0.0`. The owner's rule of
28 December: everything that is slower than the C++ before is sped up, small calls and merged parts too.

Old and new code side by side on random input (Linux container, GCC, -O3, other builds running, so only ratios count); 0 differences
except the two that docs/agent-handoffs/fledge-apps-telemetry.md names:

| Part | C++ before | Fledge before | Fledge now |
|---|---|---|---|
| Longer ramps, 256 x 256: a ramp in each ninth cell; no ramps | 209; 34 us | 1.6 times as long | 71; 6 us |
| Name, version of a plugin | 14; 69 ns | 24; 59 ns | 12; 64 ns |
| Title of a plugin, file of a material | 47; 56 ns | 98; 73 ns | 51; 57 ns |
| Crash report made; read | 13.8; 3.2 us | - | 6.5; 2.2 us |
| All 4383 JSON files of the repository: written with lines; in one line; read | 107; 105; 278 ms | - | 97; 101; 232 ms |
| Sounds of a build, the rules for 500 | 0.56 ms | 0.65 ms | 0.57 ms |

Names need the compiler of chromealex/fledge pull request 87 for these times, and so does the count of one frame (2.7 ns before, 3.4 now).
With the compiler of today a call costs about 20 ns more. Mirrored maps need pull request 91 (loops backwards): 2.5 times as fast as
the C++ for cells, 4 times for details, half as fast for heights (5 and 2.6 us of a map of 256 x 256).

What changed: exports that only compute take bytes and write into the memory of the caller; rows of numbers in JSON are written eight
letters at a time and the document goes straight into the text that is returned; ramps have no branch for each cell and skip rows
without one; the rules of sounds make nodes only of what they read.

Still slower: JSON documents of a few letters (60 and 120 ns to read `{"a":1}`) and the smallest brushes (10 to 20 ns a stroke), which is
the price of a call (pull requests 87 and 89); writing single JSON documents above 100 KB, 2 to 6 %, because C++ still holds the tree.

Not run on this commit: the full build, nemi_tests, Studio, WebAssembly, MSVC, macOS, iOS, Android.

Next step: raise the compiler once 87, 89 and 91 are in it, measure again; then `PlaytestReport`.
