---
name: nemi-random
description: Portable deterministic random streams and integer sampling for native C++ projects.
---
Link `NEMI::lib_random` in native targets.
Use nemilib/algorithms/Random.h, namespace nemi::lib::algorithms. Pcg32 has explicit seed and 63-bit stream selector, serializable state and odd increment, next/next64, unbiased below and advance. deriveSeed is a noncryptographic keyed mixer. randomShuffle and weightedRandom use integer sampling. Preserve existing simulation RNG and save compatibility; persist state explicitly if used in rollback. No tests yet.

Distributions, alias tables and samples are in Fledge's `random` (`normal`, `exponential`, `poisson`, `alias`, `sample`); even points (Halton, Hammersley, Sobol, strata, Latin hypercube, Poisson disks) are in its package [sampling](https://github.com/chromealex/fledge/tree/main/packages/sampling). Their C++ is deleted.
