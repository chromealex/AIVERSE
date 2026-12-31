# Serial generation on a small build volume

Base d3b3f840ad, implementation df86c4c8b6. Switched 31.3%, written 58.4%.
Compiler 7e23e18aa9. Two full land attempts failed with OS error 28 in
the serial build. The compiler keys object and precompiled header reuse by
the compiler path, which changes for each temporary SDK. Keep the stub
compiler's cache inside its own new scratch area. A serial native build
may retry once inside that same SDK after temporary units are released.
The compiler emits the full C again on each invocation. Other errors and
a second out-of-space failure still abort generation.

Two subsequent generate --check runs got past nemi_fdg compilation on retry,
then failed removing a new temporary directory because Finder created
.DS_Store. A hidden directory alone did not prevent the race. Handle only
ENOTEMPTY with that single metadata entry during automatic cleanup. Leave
the metadata alone. No removal of older build folders.

tests/tools/fledge_generation_order.py passed for sequential and parallel
ordering, retry limits, unchanged invocation and isolated cache. Simulated
metadata-only and extra-file races verify propagation of the original
exception and rejection of remaining build files. Next run the complete
serial land gate and compare all generated outputs to the shared branch.
