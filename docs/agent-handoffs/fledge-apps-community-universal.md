# macOS universal Gather from the pinned compiler

Base 69119fccd8. Registered in a8ab7f5151, implemented in 5017b220fe.
Base progress was 31.4% switched and 58.7% written.

## Scope

`apps/headless/fledge/Community.cmake` accepts the shared compiler selector's
`universal` result for Apple only. Both direct headless and the independent
Gather checkout for a native project keep their existing option precedence.
No kit, architecture whitelist, network selector or native fallback was changed.
The job spool uses Darwin fstatat on arm64 and fstatat64 on x86_64.
Building one target-typed C file for both slices would also mislabel float replay IDs.

`tests/tools/fledge_community_universal.py` checks the exact slice pair and
undefined spool imports, then runs the existing provider-free Gather acceptance
suite on every locally runnable slice. With both architectures available, it
checks cross-playback for fixed and rejection of the other producer for float.
On a Mac without the other runtime it prints the static-only scope for that slice.
The ordinary host acceptance test still runs on the original universal executable.

## Checks

- The existing mixed-project `fledge_community_auto.cmake` passed. Joining previously
  built compiler-produced hosts with lipo passed both numeric modes on both
  architectures. A thin input and a deliberately wrong mode failed as expected.
- The shared selector and generator under integration were staged with this
  Community.cmake and test on the designated build volume. The existing
  `tests/tools/fledge_headless_targets` fixture configured a deterministic
  arm64 then x86_64 pair with explicit HEADLESS ON, toggling COMMUNITY_HOST ON
  then OFF in the same build. All three Gather tests appeared only while enabled.
- Built `nemi_community_llm_host` from the pinned compiler with float,
  x86_64 then arm64, AUTO and a custom native project carrying missing
  project-only script inputs. The project runner remained native. The independent
  Gather target generated both C files, and lipo confirmed both slices.
  CTest passed `fledge_community_host` and `fledge_community_universal` in 18.34 s
  with both runtimes available. No provider or network was used.
- A fresh two-slice deterministic build, the full engine and the final merged
  tree gate were not run here. Verify those in the integration build.
