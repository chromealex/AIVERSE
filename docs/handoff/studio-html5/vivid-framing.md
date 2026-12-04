# VIVID face preset and paired profiles

Base 05f5e2f32 in feature/medical_sdk. The native face preset takes its orbit pivot and distance from the two eye joints after body proportion edits. Full-body and torso views retain their prior framing. An invalid pair uses the existing height-based fallback. No per-frame camera tracking or new bridge operation.

The first native run vmx8ujkg6 used unadjusted bind joints. Ada's eyes appeared about 160 pixels higher than the same-scale library eyes. The repeated vmx8up80e series uses the same body transformation as the renderer. At 678 × 576 the darkest 6 × 6 pupil patches in the four frontal portraits lie at y=261–263. Review all faces in profile and at 45 degrees. The imported hair and eyes do not reproduce the original Epic render.

Tests, source paths and exact implementation SHA are recorded in docs/agent-handoffs/vivid.md and docs/evidence/vivid-framing-mac.json. See tests/vivid/REFERENCE.md for the two capture commands and local viewer. Keep Ada and all comparison frames containing Ada private.
