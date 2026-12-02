# Stage 4.11F.3N

45cfc7eab62a285828e597afdada94d43d6145c7 adds compact shadow queue to existing SDF fallback trace bridge, optional indirect arguments, identity grid transform, revision/capacity/step checks and shared visibility classification helper. Clear is accepted only when the full shadow range is covered. Unknown and overflow must remain unknown. Actual dense visibility scatter, reduction, spatial light index and native integration remain pending. Reuses normal-generating fallback trace, which is unnecessary overhead for shadows. No builds/tests or main merge.
