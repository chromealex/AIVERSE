# Stage 4.11E

4ef4f0e427c6b0a5bf4b5f91bd71e715d7f83e31 adds explicit DDGI host frame lifecycle, adaptive budget observation, view registry access, schedule grants, cascade sampling and signed PBR delta resolve. Caller supplies camera/grid plans, actual queries/material/weight/exact baseline, updates probes and applies delta once. Existing view configuration is reused without resize or scrolling; caller must explicitly manage changes. No native renderer/LENS call site, GBuffer producer or scene composite yet. No builds/tests or main merge. Next: native integration and feature closure audit.
