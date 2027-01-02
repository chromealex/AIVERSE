# NativeLua state proxy and rules lookups

Base 1e3d3999dd. Registrations df6478ad0d and d15548f984, implementation and
tests 832c3ff5f7. Latest shared progress was 31.4% switched and 59.1% written.

## Native comparison

`engine/game/NativeLua.cpp` uses Lua userdata for values and arrays. Keys
must be 1..128 bytes, including any embedded zero bytes. Lua checks them at
access. All four active hook scopes pass readOnly=false. A filter may write.
The wrapper has three named fields and no raw sequence. Scalar writes accept
integers or delete on nil. Array reads create independent tables, and writes
replace a whole array only after validating its raw sequence.

- `game/lua_tokens.fdg` and `game/twin_syntax.fdg` defer oversized dotted
  keys to access in the extended loader. A right-hand side can run before
  a bad write fails. The strict parser retains its original limits, as do
  local identifiers, overall source size, token count and depth.
- Bracketed assignments such as `s[slot][key]=v` share ordinary indexed
  assignment and the existing proxy owner in `game/twin_tick.fdg`.
  Root lookups distinguish userdata from strings with the same internal name.
  Copying the wrapper to an array produces an empty sequence.
- The existing twin_tick lookup and twin_api already handle integer and
  fixed-point rule indices, out-of-range nil and invalid argument types.

## Checks

Built tests/fledge/compare/old_sums/twin_state_proxy.cpp with the flags and
libraries of nemi_livepatch_object_tests in place of its test main. The
x86_64 GameCore and makeLuaTwin checks passed. Five scalar keys included
one with an embedded NUL. The saved row stayed [42,7,-3] after copy edits.
Seven error cases checked both proxy kinds, invalid array replacement,
non-string and empty keys and resource and type lookup errors.

The first Fledge test draft attempted an unsupported conversion of an integer
list to a string. After comparing individual entries, all four initial tests
failed on the original syntax. With the changes and extra guard cases,
`tests/fledge/modules/twin_state_proxy_test.fdg` passed 5/5 fixed and 5/5
float in the pinned interpreter. Fixed regressions passed 12/12 twin syntax,
5/5 twin keys, 4/4 twin array copy and 3/3 twin names.

The scope is the supported NativeState protocol. Replacing the wrapper's
own bindings remains unsupported because it can retain VM-local mutations
outside saved state. No general Lua compatibility or whole-file Ready claim
here. Next, rerun with the other dispatch and loading changes integrated.
