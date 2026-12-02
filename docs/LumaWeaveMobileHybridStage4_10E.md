# Stage 4.10E

f8b57fba81387996d03efc5ca0bfdcfe006a717d adds Metal/GLSL pairwise cascade composition, smooth spatial edge fade, confidence weighting, grid slot/revision check and checked RHI dispatch. Caller composes coarsest to finest with initialized buffers, distinct output and actual capacities; all inputs must share grid and revision. No orchestration loop, query producer, PBR resolve or native renderer integration yet. No builds/tests or main merge.
