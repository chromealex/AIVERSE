# Headless from a local source kit

Implementation f4ff4c2248.

Selector 913537ece0, kit producer 70b6afb6ba and CMake fixture b5f7dac661
(renamed in 4fe6453649). See docs/fledge/apps.md for the two build steps.
The producer uses the pinned compiler. The consumer can build the generic
runner without a checkout. AUTO with no trusted kit or checkout still falls
back to C++. No package was uploaded or committed.

The first real generation failed because Finder inserted .DS_Store.
Generate under a hidden staging directory and only take the resulting C.
Ignore regular Finder metadata on macOS, reject links and unknown sources.
Producer suite 4/4. The real kit, generated on arm64 with 7e23e18aa9, passed
the release path scan. It verified 2146 repository inputs and 55 payload
files. The CMake fixture passed 28 configurations, including 12 cache
round trips and rejection of a modified codec at build time with its file
timestamp preserved. Original headless, battle and community AUTO suites passed.

Built the root Release nemi_headless target on macOS arm64 with empty
NEMI_FLEDGE_SOURCE and no fledge on PATH. The link used program.c, gpu.c
and four codec objects. Compared seven examples and cross-loaded saves
against 257968fad3. All 30 template restore cases passed. The first CLI
run failed on zero-duration profile tails, covered in the profile handoff.

Skirmish seed 1 fixed mode, one worker, twelve alternating pairs after warmup.
1200 ticks 3903ba358c23ab26 loop 100 to 85.5 ms, step 64.78 to 58.93 us,
p95 197 to 195 us. 2400 ticks 6b8c4058502650e5 loop 249 to 220 ms,
step 85.29 to 78.93 us, p95 230 to 221 us. No float kit or other OS built.
Next check float and protect custom module setups before retiring C++.
Progress 31.3% switched, 58.3% written.
