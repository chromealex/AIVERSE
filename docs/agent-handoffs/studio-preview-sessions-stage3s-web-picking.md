# Stage 3s — React preview Select

Implementation 7aabed7d2cd97f40a252325772469490c7884bd8; branch feature/studio-preview-sessions.

React captures every physical press/move/release and only converts displayed-frame coordinates into a candidate. Native InputFlow chooses Select; no direct physical pick RPC or local drag threshold remains. Queue overflow cancels instead of dropping press/release edges. Programmatic camera changes invalidate pending selection without resetting unrelated held controls. Native permission and generation checks remain. No saved data or public programmatic pick API removed.

Native/TS/GPU NOT RUN; connector-only source edits and review. Next migrate Hospital, validate grant denial and actual frame selection. Main unchanged.
