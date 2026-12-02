# Stage 4.8

7c9747fdc4b4b73def9c343ad36d64c1defee5df adds transactional camera-centered cascade planning, power-of-two spacing, grid-snapped origins, unique volume IDs, aggregate logical GPU budget (three irradiance/visibility atlases plus metadata/evidence), and smooth containment edge weight. Budget excludes temporary rays, CPU metadata and RHI overhead. No scrolling history reuse, multi-camera registry, allocation or GPU cascade sampling yet. Grid-local eye coordinates required for planetary patches. No builds/tests or main merge. Next: cascade runtime and scrolling.
