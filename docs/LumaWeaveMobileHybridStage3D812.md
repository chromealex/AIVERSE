# Stage 3D.8.1.2

Commit 593b1a0f8a69a7f670574d5318bc3ba3ac36962f replaces nested duplicate checks and linear entity lookup with two reserved hash indices. Expected O(old+new) time and O(old+new) temporary storage. Event order remains snapshot order. Hash worst-case remains quadratic; allocation overhead and actual 100k entity timings unmeasured. Native ECS producer, reusable indices and STRATA integration pending. No builds/tests or main merge.
