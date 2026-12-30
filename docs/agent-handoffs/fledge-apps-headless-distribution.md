# Headless in an offline engine source distribution

Branch `codex/nemi-kit-check`, base `10ba777d43`, implementation `8abd182af6`. Latest shared progress was 31.3% switched and 58.4% written. Plan and delivery record in docs/fledge/apps.md, manifest in docs/features/fledge-apps.json.

## Distribution producer

Use a trusted checkout and the pinned Fledge release executable. Prepare a fresh source distribution on the build volume with identical engine inputs. For a macOS arm64 deterministic build run these commands from the original tree.

```sh
kit="$DIST/apps/headless/fledge/distribution/darwin-arm64-deterministic"
python3 -B tools/fledge/headless_kit.py create "$kit" --arch arm64 --mode deterministic
python3 -B tools/fledge/headless_kit.py verify "$kit" --arch arm64 --mode deterministic
python3 -c 'from pathlib import Path; import hashlib,sys; print(hashlib.sha256(Path(sys.argv[1]).read_bytes()).hexdigest())' "$kit/manifest.json" > "$kit.sha256"
```

Ship this directory intact, including licences, together with the adjacent digest in the trusted distribution. Replace the three name components with the producer's sys.platform (darwin, linux or win32), the final architecture (arm64 or x86_64) and numeric mode (deterministic or float). Keep the source bytes and line endings stable. Use one kit per supported combination. The two files containing checksums detect changes relative to the distributed source tree. Authenticating that tree is the distributor's responsibility. The installer does no downloading. Never accept a sidecar from an untrusted source.

The tested program.c was 185,924,985 bytes. This exceeds the 100 MB Git file limit. Keep kits out of Git and compress once when distributing the source tree. See docs/agents/contracts/release-site.md for the 95 MB builds-branch ZIP threshold. There is no change to publication, archives, or generated files in Git.

## Selection

apps/headless/fledge/Default.cmake only discovers the generic distribution kit when no compiler or explicit kit is selected. There is no search of game folders, home directories or PATH. An explicit project module, custom rules, hot reload, protection, unsupported compiler or architecture and explicit OFF retain their previous behavior. An explicit kit uses the established project-aware checks. AUTO without a valid matching kit or compiler retains native support. The build rechecks the digest it received on configure plus the ordinary inputs and payload before compiling.

## Checks

- tests/tools/fledge_headless_kit.py passed 8/8. The new CMake fixture reuses a cache through missing and incorrect pins, overrides, mode and architecture changes, a self-consistent program and manifest substitution after configuration and stale game sources.
- Pinned compiler 7e23e18aa9 created a generic deterministic arm64 kit on the build volume. Staged its input files, CMake files, tests/tools/fledge_headless_targets and verifier into a fresh source tree. Cleared FLEDGE, FLEDGE_HOME and NEMI_FLEDGE_SOURCE. Ninja was unavailable, so configured a fresh Unix Makefiles tree with EXPECT=ON and built nemi_headless. Both kit and checkout cache paths remained empty. The fixture enables only C and checks native actor and content links are absent. The real executable printed usage.
- tests/tools/fledge_headless_actor_content.py with the resulting program and the native arm64 executable passed loose, stored and split packs. Each verified restoration and resumed the other's save with tick 20 checksum 16446338482562249221.
- tests/tools/fledge_headless_kit_auto.py passed for the same real kit supplied explicitly, including its stale-codec refusal.

The full engine configure still enables C++. No full release, universal build, Linux or Windows binary was tested here. Next prepare and authenticate kits in the source distribution process before relying on automatic selection outside this fixture.
