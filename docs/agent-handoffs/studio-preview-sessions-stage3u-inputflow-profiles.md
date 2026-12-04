# Stage 3u — preview keyboard profiles

Implementation d6afdb989f000880abc7e361543f4c93d4f58ca4; branch feature/studio-preview-sessions.

Added explicit stable mapping IDs, canonical InputFlow profile validation/application, local editor-only profile persistence via existing loadProfileFile/saveProfileFile, trusted shell get/set and InputPanel settings. Seven A-Z navigation/focus bindings are editable, conflicts rejected transactionally. Existing sessions retain their maps until reopened (avoids stale physical input). Restricted SDK views cannot read/write settings RPC. Invalid stored profiles use defaults and report a warning. Mouse, touch, gamepad and main Scene profile integration remain pending. No authored game data or dependency changes.

Regression source covers remapping, owner isolation, rejection and reset. Native/TS tests NOT RUN; git ls-remote in build container failed DNS. Next return effective bindings per opened session and update UI hints in both consumers, then device support and acceptance. No main merge.
