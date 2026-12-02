# Stage 3D.8.3.8

Commit 316f74f89fbe10c2b640a8960a4e300156ba3f9a adds planet-scoped packed region IDs, canonical direction-to-tile mapping, cardinal same-level neighbor center remapping and extended UV ghost directions. Region ID is unique only within planet; host must include planet/world identity. Neighbor center mapping is not conservative overlap coverage at corners or mixed LODs. Ghost samples require authoritative continuous radial height source. Cross-region journal propagation, PHYSIS gravity and native TerraWeave integration remain pending. No builds/tests or main merge.
