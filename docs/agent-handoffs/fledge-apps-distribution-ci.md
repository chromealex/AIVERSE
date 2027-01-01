# A C-only consumer in post-merge validation

Base 7520d3dbeb. Plan 062feab90c. Job and test 5bcd90d389.
Progress at the last project measurement was 31.4% switched and 59.1% including ready code.

The independent Ubuntu job in `.github/workflows/nemi-postmerge-full-validation.yml`
uses the existing nightly and manual triggers. It resolves the compiler suffix in
`engine/fledge/generated/VERSION` to one full commit from the public Fledge entries
in `engine/fledge/fledge.lock`. Both Git HEAD and the resulting binary's version
must match before a locked package fetch. An anonymous request to GitHub returned
7e23e18aa90dd9f0094718d8a5a196d803fc169c. The job uses no release credentials
and publishes no artifacts.

Reproduce with that compiler, a populated locked package cache and a clean source tree.

```sh
cmake -S . -B "$PRODUCER" -DNEMI_HEADLESS_ONLY=ON -DNEMI_BUILD_TESTS=OFF \
  -DNEMI_FETCH_TEMPLATES=OFF -DNEMI_PORTABLE_PATHS=ON -DCMAKE_BUILD_TYPE=Release \
  -DNEMI_FLEDGE_SOURCE="$COMPILER"
cmake --build "$PRODUCER" --target nemi_headless_distribution
python3 -B tests/tools/fledge_distribution_zip.py
python3 -B tests/tools/fledge_distribution_build.py "$PRODUCER/headless-distribution/$HOST-deterministic"
```

Set HOST to linux-x86_64 in CI or to the matching single desktop slice locally.
The new test calls the engine ZIP writer on the headless subset of a real Git
archive, including the shader targets behind FDG links. The first local extraction
omitted a Python import of release_assets.py. Including the release Python modules
restored manifest validation. The consumer sees an empty home, no compiler or
template overrides, no Fledge executable on PATH and an invalid CXX. Its complete
compilation database must contain exactly the extracted program, GPU support and
four C codecs. Only an extracted copy of program.c is modified for the last check.

Local macOS x86_64 Release results with a newly produced deterministic kit
and the actual compiler matched the expected build. All eight existing ZIP tests
passed. The new extracted CLI test passed with checksum `1632ef13df07a022`
and a replay of 60 ticks, zero commands and three checkpoints. The kit check
rejected an appended newline after the original mtime was restored.
The workflow parsed as YAML, the producer passed Bash syntax checking and the
Python 3.12 pin resolver selected the public SHA above. No remote run or release
was requested. Confirm the Linux host on the next regular post-merge run.

The ordinary feature manifest check passed. The strict check needs a clean
checkout and, after committing this report, still listed 18 unresolved entries
in the aggregate apps manifest. This focused test does not certify the full area.
