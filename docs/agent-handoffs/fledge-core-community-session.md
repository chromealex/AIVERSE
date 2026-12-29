# Local Gather Lab session

Implementation b7e029630c.

Based on c94b6a8303. The last progress run measured 31.3% switched and
55.5% written. Compared make, live, authorization and submission in
apps/headless/CommunityLlmHost.cpp. The host now uses the standard match
setup with a callback to retain the community installed by project_modules.
It restricts factories to the Gather Lab, checks the placed speaker,
listener and depot, and revalidates the current observations before export.
A command must come from the local authority and target the one speaker
at the next tick before the recording ends.

Pinned fledge check passed. Both local Gather host tests passed in the
fixed interpreter. The local and standard checksums agreed at setup and
after one step. The tests reject missing advice, a foreign factory,
wrong player, wrong actor, network session and out-of-range execution.
They also verify a valid command enters the queue. That is distinct from
delivery, which is still subject to live edit precedence at 0x7ffe.
Next verify with the host transport and the original replay reader.
