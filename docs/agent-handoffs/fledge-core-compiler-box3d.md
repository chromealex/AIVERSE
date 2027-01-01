# Box3D compiler and engine packages

Implementation c521e222e8. Fledge PR 149 merged at 82c0dd9f after 36
active checks passed and ten were skipped. Main alone lacks cells.box.
Fledge claude/engine-next 7e23e18aa9 joins that commit and daf7494932.
It keeps the flat row index and main's wide swept comparisons. Spatial
passed 8/8 in JIT, interpreter and release. Navigation passed 16/16.

Built release with locked Cargo dependencies. Refreshed all five git
dependency manifests in a clean home. All five locked fetches passed,
14 packages for engine/fledge. The first generation diagnosed the missing
spatial API, then a sprite mask with signed literal inference. Explicit
u32 preserves the two masks. Core check and sprite test passed. Normalized
trailing blanks in emitted C and headers. Regenerated all 21 libraries with
tools/fledge/generate.py --raise. Checked the staged diff and all VERSIONs.

The module sweep started on cbe22a3b79's predecessor with the new compiler
and locks. 53 modules passed at this checkpoint. The full suite, final
merged generation and native build remain open. No old C++ was removed.
Next merge rigid scenes and verify the resulting build. At the checkpoint
31.3% switched, 58.1% written.
