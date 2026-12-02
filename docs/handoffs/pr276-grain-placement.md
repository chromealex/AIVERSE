# Grain placement on authored surface relief

Validate MACRO terrain material placement using independent height and tangent-space normal inputs. Cover the primary hit, microshadow occluder and mixed material owner, with flat controls and close native Metal depth captures. Compare existing quartz, sand shoulder and soil material bindings in the generated demo.

Quartz and shoulder binding landed at `215e927e2`. Shared normal-based physical grain rotation landed at `a083685ce`, with the uploaded support range and normal-owner shader interface joined in `6e8c4f904`. The low-angle interval and calibrated substrate changes are in `5c00977a4` and `e6fb7a386`. [Normal and mixed-owner tests](pr276-grain-support-normal.md), [quartz height and oblique-camera tests](../agent-handoffs/macro-quartz-grain-height-2026-12-02.md), [medium-distance material and capture](pr276-ground-mesoscale.md).
