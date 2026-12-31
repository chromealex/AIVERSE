# Detaching ECS storage during rollback

Base a02abb8cbf. Registration 021ff2374b. Implementation 7cf082ca50.

The individual ECS module tests passed. A combined nine-module build
including headless_lab failed with FDG0013 and FDG0008 on old.discard().
The compiler treated the call as a fragment shader statement. Renamed
the internal callback to detach_storage and exercised both detach points
in tests/fledge/modules/ecs_copy_test.fdg. After replacement the old pool
holds no cached page and the old resource handle is empty. Restoring the
later snapshot still recovers its values. Both deep and paged modes run.

Rebuilt tests/fledge/compare/old_sums/ecs_copy.cpp against ECS.h as
C++20 with -O2 and NEMI_NUMERIC_FLOAT=0 and 1. Outputs matched, including
the two successive late component and resource pairs 3/4 and 33/44.
module_tests.py passed ecs_copy, ecs_audit and project_programs. In a
staged package with the locked compiler, imported mechanic_composer,
ecs_registry, ecs_copy, ecs_journal, ecs_audit, project_attrition,
project_programs, twin_fields and headless_lab test modules into a
single test entry. Passed 403/403 fixed and 403/403 float.

See fledge-core-ecs-audit.md for remaining ECS.h differences. Registry
tests cover the Fledge module directly. The standalone game does not
yet instantiate that general registry.
