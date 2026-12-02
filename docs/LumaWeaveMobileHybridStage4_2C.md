# Stage 4.2C

1e07946cdb31f8a643ee94a7c246efcf0c6ba943 adds strict same-device/grid/revision checks including resident brick revisions. 99ae83c6f6719dc6c856744743ce36854df42014 adds runDdgiTrace composing GPU ray generation and SDF batch tracing, validates capacities and ray-step budget. Caller owns buffers, level origins, fences and update commit. Empty residency is allowed and yields unknown samples, not sky. No radiance evaluation, environment provider, atlas or native activation yet. No builds/tests or main merge. Next: hit radiance evaluation.
