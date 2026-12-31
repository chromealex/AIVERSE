# macOS release headless launch

Implementation 25c4cda026.

Base c511117a06. Integration reading 31.4% switched and 58.9% written.
Even --help took about 16 ms in the mixed runner, compared with about
5 ms in standalone. Dead stripping alone reduced the text size but
left Foundation and libobjc in the Mach-O dependencies. The normal
offline executable needs neither. Keep the platform archive and select
the framework on its final consumer. Unexpected references in a future
ordinary host will fail the link. Retain the framework on debug builds,
native extensions, plugins, hot reload and protected builds.

On macOS arm64, linked the fixed objects with the same Release options
and rebuilt the float OFF executable using CMake. No change to ordinary
standalone Fledge. tests/tools/fledge_headless_mac_launch.py checks actual
load commands and configures ordinary, debug, reload and income projects.
The first fixture used an unused server option. Use NEMI_FLEDGE_NETWORK
for explicit OFF on the native server. The server and community host
must retain Foundation in every configuration.

Compared the stuck vault in tests/tools/fledge_headless_softlock.py with
257968fad3 over 21 measured pairs. Old/new median wall milliseconds were
16.64/11.05 fixed and 16.75/11.17 float without frames and 22.07/16.09
and 22.26/16.82 with frames. Both modes matched all five vaults with
and without pictures. The ten manifest cases also passed. No iOS change
or measurement. Next keep explicit native extensions and offline kits
in the selection checks while reducing the remaining simulation adapter.
