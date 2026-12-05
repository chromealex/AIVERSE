# Stage 5g — native preview gamepad fallback

Implementation 1c903863d8d0551f42b51ae146f4bd75b835a1f3; branch feature/studio-preview-sessions.

Focused Studio preview may request nativePad:true in physical input batches if no standard browser pad is available. Native shell attaches foreground focus metadata, host validates session owner and package scope; no raw native state returned. Exclusive native preview pad acquisition resets on source/session/controller changes and retirement; polling shared and throttled with native Scene, disabled when Game host owns polling. Browser pad handling preserved. React opt-in implemented.

Verification: source changes only. Native/TypeScript/hardware/GPU tests NOT RUN (container git ls-remote failed DNS). Next connect Hospital, verify fallback transitions and run acceptance. No main merge or release.
