# Stage 4e — shared mouse/gamepad navigation profile

Implementation b7aaa63c18f52fb7a73ed644fbc71e4691c928f7; branch feature/studio-preview-sessions.

Canonical version-1 InputFlow profile now supports right/middle mouse swap (left remains selection), stick pair swap, trigger pair swap and pad up/down/focus button assignments. Existing keyboard-only profiles and saves remain compatible. Main Scene mouse bindings and native macOS/Windows/Linux physical masks use the same validated profile; independent preview sessions also apply pad bindings. Main Scene gamepad routing remains pending. Validation rejects malformed/partial pair swaps, unsupported controls and duplicate buttons before replacing live mappings. Added regression source for remapping and transactional rejection.

Native C++/TS/GPU tests NOT RUN; git ls-remote in build container failed DNS. Next wire trusted profile settings UI and effective consumer hints, then main Scene gamepad support. No main merge or release.
