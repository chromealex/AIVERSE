# Explicit headless distribution target

Base `0f6d5e7c50`, implementation `57c19da1f4`. Last shared progress was 31.3% switched and 58.4% written.

Configure a generic standalone runner with the pinned Fledge checkout. Both standalone configurations include `apps/headless/fledge/Program.cmake`. Use the separate target when the source kit is needed.

```sh
cmake --build "$BUILD_DIR" --target nemi_headless_distribution
```

The destination is `$BUILD_DIR/headless-distribution/<sys.platform>-<arch>-<mode>`. The architecture comes from the same resolver as the executable. The target uses the configured release compiler and Python interpreter. It has no dependency on the executable and creates no default-build or clean rule for the kit.

`Distribution.cmake` calls `tools/fledge/headless_kit.py create` only for an absent destination. It calls `verify` on every existing destination. Mismatched engine inputs, kit contents or an unrelated directory fail without replacing anything. A symlink at the output root or kit directory is rejected, including a dangling link. Use a fresh build directory to produce a changed kit. A local manifest checks consistency only. Use trusted sources and trusted kit directories.

Imported kits, explicit native directories, project installers and project rules cannot produce this generic distribution. Requesting the target in those configurations reports the restriction at build time. Normal standalone compilation is unaffected. No changes were made to the builder, package script or C++ code.

`python3 -B tests/tools/fledge_headless_kit.py Kit.test_distribution_target` passed. The fixture runs real CMake configuration, the real kit builder and verifier and a small compiler double. It compares with the direct CLI manifest, checks that the executable translation unit was not built, and exercises reuse, corrupt data, unrelated directories, links, an explicit native directory, an inferred installer, project rules and an imported kit. An early fixture run left a custom project in the cache while testing the generic import. Restoring the standard content path before that case fixed the setup. The integration owner will exercise the full compiler and packaging.
