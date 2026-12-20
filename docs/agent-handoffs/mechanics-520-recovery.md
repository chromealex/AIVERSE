# Workshop regional recovery on 5.2.0

2026-12-20. The [previous run](../evidence/mechanics-520-qa/README.md) recorded failures before the first checkpoint, after relay loss and when validating the restore tick. Start at 3c3272df409baab18add0cabddad1b748dc05a0f. Bring forward only the shared networking owners and their coverage from main fe5586d3020e6fa1a766fb011a8e0fa689039de0. Preserve both lease profiles, one Online writer and ECS as the only gameplay authority.

Reproduce reordered snapshots with the journal. Keep the highest confirmed history and do not refresh its age on stale delivery. Repeat real client recovery with Workshop actions. Record actual client resume, both identities, damage before and after the switch, agreement and continued rendering. Limit claims to measured network conditions.
