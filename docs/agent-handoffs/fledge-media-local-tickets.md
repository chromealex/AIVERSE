# Local tickets for strategy and actor hosts

Implementation 5f3accebe3.

Compared libraries/include/nemilib/net/LocalTickets.h and the localTickets
case in examples/native/strategy/SessionProbe.cpp. The verifier uses the
existing net_admission principal. Duplicate tokens are forbidden globally.
Slots and players must be unique within an audience. A rejected candidate
preserves the prior table, until the caller explicitly clears it.

The monotonic host clock in net_conn uses nonnegative signed milliseconds.
The port rejects deadlines outside that range before adding the remaining
seconds. The C++ clock is unsigned. The 900-second policy, version, numeric
bounds and row cap are unchanged.

The first native link attempt looked for flags at the wrong CMake target.
Linked SessionProbe.cpp using the actor server flags and libraries instead.
Both original runs passed, including the local ticket assertions, loopback
jitter and UDP with 10 percent outgoing loss. The first Fledge test build
rejected a shared struct initializer. After switching to independent nodes,
all three local ticket tests passed in fixed and float. These test the
table and clock conversion only. Next exercise lease revocation on reload
and competing arrivals with the host. Progress before this stage was
31.3% switched and 57.5% written.
