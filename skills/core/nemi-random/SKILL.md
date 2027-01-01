---
name: nemi-random
description: Random numbers that repeat on every platform: generators, shuffles, weights, distributions and even points, in Fledge.
---
New code is Fledge: `use random`. `random.pcg(seed, stream)` makes a generator that repeats everywhere, for the simulation, maps and tests; `draw`, `below`, `shuffle_with`, `weighted` take it. Never use `random.int` or `random.f64` in the simulation: they draw from the sequence of the thread. `fledge spec random` lists all.

Distributions, alias tables and samples are in Fledge's `random` (`normal`, `exponential`, `poisson`, `alias`, `sample`); even points (Halton, Hammersley, Sobol, strata, Latin hypercube, Poisson disks) are in its package [sampling](https://github.com/chromealex/fledge/tree/main/packages/sampling). Their C++ is deleted.

C++ that is not moved yet draws from `Pcg32` of nemilib/algorithms/Random.h (`NEMI::lib_random`; `next`, `next64`, `below`, `advance`, `deriveSeed`). Persist its state if a rollback needs it.
