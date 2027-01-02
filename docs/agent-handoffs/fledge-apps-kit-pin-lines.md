# Verify compiler pins across Git checkouts

Implementation 888c520f7f.

A generic arm64 deterministic kit from another clean 4758bf115a worktree
was rejected by headless_kit.py. Comparing the complete input inventory
found one mismatch, the CRLF terminator on engine/fledge/generated/VERSION
versus LF in this checkout. Both named compiler 7e23e18aa9. The source
packager already handles this conversion when writing an SDK archive.

Verification now accepts the two exact digests of the same single terminated
compiler line. The manifest pin, payload and every other source keep their
original byte comparisons. Creation is unchanged. No simulation code changed.

Kit.test_pin_line_endings, Kit.test_modified_inputs and Kit.test_local_reuse
passed. Covered both directions, a missing newline, extra lines and spaces,
a bare CR, another compiler and a changed Fledge module. Reconfigured the
same real kit with the compiler environment unset. The renamed action RPG
selected standalone and factory, kit and data checks passed. The previous
failure happened before any compilation or game execution.
