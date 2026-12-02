# Block D8

2832dd9ae16a19e6277d7d9b52831b6ad67bd264 fixes duplicate hard/soft receiver type. 05e6d957c3c8a1ed513359dc9d9536640fb6eab4 composes AO and soft contact ray generation, host trace callback and visibility reductions with shared work budget, buffer checks and ordering. Both effects required by this wrapper. Host supplies contact ranges, evidence, actual barriers, composition and native invocation. No builds/tests or main merge.
