# Headless kit inputs in a source release

Implementation 4653c9a475 on 0f6d5e7c50. Shared reading 31.3% switched,
58.4% written. This stage concerns source distribution only.

## Contract

The original tools/release/package_engine.py writes Git symlinks into
ZIP entries with the relative link target as their text. Some unpackers
leave those bytes in a regular file. tools/fledge/headless_kit.py instead
hashes the resolved source. With a verified kit, pass the open, seekable
Git tar, the parsed manifest and the package exclusions to
tools.release.headless_sources.replacements. Write its overrides as
regular files under Nemi/ using the returned repository-relative names.

The helper reads only regular members by object, checks their SHA-256
against the exact manifest digests, and never executes or unpacks the
snapshot. It rejects escaping links, cycles, directory shadows, omitted
targets, duplicate or ambiguous paths, unsupported tar types and extra
modules discovered by the builder. SourceError contains no archive,
manifest or host path. Non-Fledge UTF-8 text with a line-ending mismatch
can yield an override only if LF or CRLF bytes produce the required digest.
No manifest entry is changed. The caller retains responsibility for kit
trust, schema and payload checks and any conflicts across multiple kits.

## Checks

- python3 -B tests/tools/fledge_headless_sources.py passed 6/6 in memory.
  This includes both directions of line-ending conversion, linked inputs
  in both orders, missing and additional sources, forbidden links,
  malformed manifests, binary data and path-free errors.
- On the base revision, read a selected git archive of the 2163 inputs
  from headless_kit.metadata and all 199 tracked symlinks and their
  targets. Six linked .fdg modules needed overrides. All other bytes
  matched in this checkout. Checked the full 36238 tree member names
  separately for case and normalization collisions. None were found.
- Full ZIP production and the unpacked kit verification belong to the
  package_engine.py integration. No build, land or push was run here.
