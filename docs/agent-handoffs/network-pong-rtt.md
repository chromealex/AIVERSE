# Round-trip time in browser matches

Network follow-up to lockstep-module L4-L5, #631, based on
cec3f65ba501b99f70aa7642b6494677e40be8cb. Roadmap network-pong-rtt.

Use echoed pings for clock pacing when the transport reports no round-trip time. Reset measurements on reconnect.
Keep the network protocol and authoritative simulation unchanged.
Record focused regressions and unverified platforms before review.
No tests run at planning time.
