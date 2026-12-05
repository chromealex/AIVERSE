# Motion Lab in Studio

On an Apple Silicon Mac use Window → Plugin Manager to install Medical SDK 1.1 and restart Studio and MCP. Open Modeling → Graph → Motion Lab. The existing studio.op bridge uses anatomy_atlas_preview with a motion object. No new base panel or host operation is required.

Pin the first frame, follow wrist.L and play. Mirror flips the projection and side labels together. Frames 55–59 interrupt the path. Frame 60 restores it. Sensors shows a −25 ms correction. Tracking edits are undoable. Session exports measurement data to a local JSON field. Import only de-identified data.

See [Motion Lab](../../medical-motion.md) for calibration, decoded device input, signal units, sample limits and assumptions. Run apps/studio-web/tests/motionLab.tsx in the installed desktop profile. Verify narrow panels with the clinical scroll container and keep at least 8 CSS pixels between controls. Hardware calibration and capture latency are per-device checks.
