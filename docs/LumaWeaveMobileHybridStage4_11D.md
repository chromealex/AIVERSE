# Stage 4.11D

0cc9bb8c02bb97ae77a69b5853c1446ce8d359ae adds registry keyed by world/camera/grid/device generation, up to 32 view runtimes, aggregate logical memory budgets, explicit idle removal and shared ray budget grants. Caller supplies unique volume IDs and grid-local plans. Scheduler currently accepts at most 256 volumes, so larger combinations require a follow-up; classification metadata is not yet published by update pass, and grants are not consumed automatically. No native LENS call site, actual GPU timing or tests. No main merge.
