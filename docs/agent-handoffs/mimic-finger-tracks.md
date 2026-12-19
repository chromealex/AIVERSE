# MIMIC finger tracks, 2026-12-19

MotionWeave, A3, video-mocap. Local review branch feature/aiv20261219_mocap_fingers.
Base dd994f3cd2b8b9bdf48829e5821663d29a3d6c42. Scope is the existing WholeBody capture path.
Keep the body solver and the shared finger solver. Preserve per-side observations across
save, reopen and processing. Verify that changing only finger tips changes only finger
curves. Existing projects and captures without hand observations keep body-only results.
