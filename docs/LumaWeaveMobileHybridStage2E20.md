# Stage 2E.20

Pipeline owner 59d08c554b640c21a4140fa6ee6e2d8fad6e7fed; coordinator 3035297964f1276d3d860270916fec311d303eed; bridge 96b0752e34babeedf2c398e61cb6ea8c7c0d1d0b; conditional material read b958d57f2d0c6bf82ba1aff4bae331c83f8406e0.

Composite pipeline is owned and fence-gated with trace pipelines. compositeView admits SSR only with exact environment lobe and specular weight, SSGI only with disjoint indirect lighting, contact only with exact selected direct lobe. Disabled bindings use valid neutral texture; conditional material read permits small neutral texture. Caller supplies output, matching extents, synchronization and trustworthy lobe flags. No automatic PRISMA publication or native coordinator wiring yet. Metal/Vulkan source paths uncompiled; no builds/tests or main merge. Next: capture specular G-buffer and route composite output to downstream HDR resolve without aliasing.
