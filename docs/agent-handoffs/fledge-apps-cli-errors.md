# Headless CLI error streams

Implementation ecc20e4d7e.

Compared main.cpp argument dispatch, the next-value helper and the restore
preflight. A missing argument exits 2 silently. Unknown options write the
native usage line to stdout with status 2. A conflicting restore request
writes the original diagnostic to stderr before attempting project IO.
Malformed numbers still use explicit Fledge errors.

The new host test passed under the interpreter in both numeric modes.
The complete headless_options test entry including imports passed 20/20
in each JIT run, including 4096 native argument lists. No executable rebuilt.
Next compare actual streams with the newly compiled host.
