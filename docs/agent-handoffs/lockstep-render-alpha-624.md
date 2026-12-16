# Lockstep frame interpolation, #624

Owner network, base cec3f65ba501b99f70aa7642b6494677e40be8cb.
Follow-up to lockstep-module L4-L5, roadmap lockstep-render-alpha.

The session accumulates elapsed time and advances Simulation by explicit
ticks. GameClient currently samples the single-player accumulator online.
Plan to expose the session fraction for presentation only, bound it to the
last known tick and test intermediate frames, stalls, clock rate and late
confirmation with both snapshot strategies. Leave gameplay, authoritative
input, local play and replay timing unchanged. The reported project camera
script is outside this checkout. No tests run at planning time.
