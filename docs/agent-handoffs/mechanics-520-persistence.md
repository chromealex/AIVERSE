# Workshop save compatibility

In progress in `codex/aiv520_persistence` from `6693d65b73487f31e2851a8e62374f3304c92dd4`.
This stage covers `checks.persistence` only. Capture real in-flight saves from
`3c3272df409baab18add0cabddad1b748dc05a0f` and verify their continuation
under the same Workshop rules and map. Track simulation archive, native module
and ECS schema versions separately. Reject incompatible versions and corrupted
records without changing the resident match. Introduce a migration reader only
if the actual historical layout requires one. Exercise both numeric modes
where available, including the supported conversion direction.
