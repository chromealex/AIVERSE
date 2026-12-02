# MACRO backlit grass and physical solar disc

Baseline `13141c83e9dc00c07ee7251f3d5639c176de3916`. The hero blade preset points toward the plant with the sun behind the viewer. Add a repeatable view from the other side, preserve the original presets and compare imported Thin-sheet materials with an otherwise identical transmission-disabled control at fixed exposure. Inspect the physical sun at the projected directional-light position with the authored clouds enabled.

At `d7ff4fa3560360e72c9dc37d21a7897934430ba7`, macOS Release Metal produced these [fixed-exposure SSS off/on captures](../evidence/macro-sand-grass-20261202/sunlight-transmission.jpg) and [interactive camera 8 capture](../evidence/macro-sand-grass-20261202/sunlight-review.jpg). The generated mesh and WindRig passed the asset verifier. The measured median leaf luminance gain was 104.3/255 in the fixed comparison. The sun projected to (1084.3, 530.2) on a 1920 × 1080 frame; median disc luminance exceeded the adjacent sky by 27.6/255. Both runs submitted shadow casters, used identical wind, cloud and light parameters, and completed 35 warmup / 30 measured frames. The original hero camera presents the lit side; preset 8 now shows the opposite side and the unobstructed physical sun.

Run `bash demos/macro-sand-grass/run.command backlight` for the live preset and `bash demos/macro-sand-grass/run.command transmission` for the fixed-exposure verifier. Source and generated-asset scope only; full integration gate pending. Next, inspect the reported close-up shadow staircase in the left leaf of the sunlit view.

## Contact-shadow correction in progress

Reproduced the reported staircase at native pixels x=4..239, y=498..1063. Individually removing MACRO relief, the normal map or the thickness map preserved it; disabling only directional shadow sampling removed it. Compare receiver depth on the fitted plane at the true shadow texel centres, then validate contact contrast and discontinuities against the shadow-disabled control.
