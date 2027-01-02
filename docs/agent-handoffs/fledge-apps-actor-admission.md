# Actor host connection admission

Implementation 158e5b869d.

Compared the main loop in apps/actor/server.cpp with the local ticket
and gate interfaces. The host reloads at most once per second, rejects
files over one MiB and clears the table on read or validation failure.
An unchanged identity may only shorten the current expiry. Changes to
player or slot revoke the lease. Polling old connections before accepting
gated peers permits immediate reconnect after a close. Pending UDP and
WebSocket clients share a single reservation set.

Five tests passed in both numeric modes. They use actual net_conn pairs,
a file in the test temporary directory, the real ticket table, and a
stand-in for the slot callbacks. They cover competing arrivals, a seat
outside the arena, occupied slots, reconnect, changed owner, shorter
lifetime, rejected reloads, missing and oversized input, and the original
open-server order. Next bind the callbacks to the character authority.
Progress before this stage was 31.3% switched and 57.5% written.
