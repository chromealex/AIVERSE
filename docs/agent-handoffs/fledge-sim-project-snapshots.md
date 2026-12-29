# Rollback for persistent project components

Implementation cffd396c2a.

Based on 8a69937aeb. Unlike the native world snapshot, crossing.save only
knows built-in pools. Project installers can add schemas after those.
match_setup records the existing schemas before attaching modules.
match_run keeps the additional schema references in save order, including
ones that sort before engine entries. Reuse the payload readers after
restoring entity liveness, as required by PersistentEcs.h. No change to
game saves, checksums or the existing built-in pool snapshots.

Native CTest static_box_registry passed including truncated restore and
stale entity checks. project_snapshot_test passed 204 checks including
imports in each of fixed and float. It checks component removal, shared
and immediate rewind, rollback after a short save, and a valid reload
with a different component value. Next exercise a real project installer.
