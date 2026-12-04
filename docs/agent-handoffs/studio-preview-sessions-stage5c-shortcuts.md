# Stage 5c — Scene keyboard shortcut InputFlow

Implementation e362d695428d09bfeb0c0ccdf29c0a96f812dffa; branch feature/studio-preview-sessions.

Added SceneShortcuts context for Q/W/E/R, V hold-to-snap, delete, duplicate, brush radius and Escape. Captured authored interactions suppress conflicting edits; configured Focus/Fly takes priority. Host retains cancellation and transaction logic. macOS forwards up/down/repeat; Windows forwards repeat. Added studio_scene_shortcut_input regression source.

Native compile and tests NOT RUN. Next wire composite physical keyboard edge RPC, GTK repeat handling and cancellation parity. No main merge.
