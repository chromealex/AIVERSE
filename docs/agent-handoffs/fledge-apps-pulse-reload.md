# Pulse factory and client loader

Plan ec670334bd on 0946418fe4, implementation 5c2ac040e1.

The two registrations share a factory, module ID and state version. The v2 tick adds twice the configured amount. AUTO now checks the selected golden source together with the registration and project installer and repeats the check at build time. An unexpected AI installer or altered factory returns the build to native selection. The unselected golden file can change independently.

The compiler selection fixture passed both numeric modes with the client loader, v1 and v2, including altered inputs, added AI and negative controls. The desktop arm64 Release cache built the Pulse hot module and independent C executable twice. The configured client link kept both native dependencies, the standalone runner neither. Each version passed the Pulse CTest against both Lua twins. Compared to the original 257968fad3 runner objects relinked with each verified PulseModule.cpp and native registrar, both cross-replays agreed from 0 to 40 and saves and logs matched byte for byte.

Seed 5 over 20001 ticks, eight paired runs. V1 a4e53aa54e9b565d, median loop 35.5 to 18 ms. V2 79525b904b7c4537, 35.5 to 17 ms. Both p95 steps 3 to 1 us. The build replaced the installed static logic between runs. Live library replacement inside a running client and new float Pulse binaries were not tested.

Next verify the remaining custom project paths with the same static versus loader boundary.
