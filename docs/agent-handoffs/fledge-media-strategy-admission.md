# Strategy session admission on the shared connection interface

Implementation 31141f2ea8.

Compared libraries/include/nemilib/net/Admission.h with engine/net/Conn.h,
examples/native/strategy/AdmissionConsumer.cpp and the rejection section
of SessionProbe.cpp. The original C++ Probe.cpp linked against the native
Strategy.cpp, AdmissionConsumer.cpp and existing headless libraries. It
passed admission, ten simulation libraries, routed commands, pending
reactions and the 200-step restore.

The Fledge module wraps net_conn.Conn. A trusted host callback supplies
the principal. The gate checks audience, slot and expiration before
sending the version 1 acknowledgement. The client withholds game messages
until receipt. Access revocation is shared with the host. A caller closes
connections explicitly as for net_conn. The clock uses nonnegative host
milliseconds. Time never enters simulation state.

Six strategy admission cases passed in both fixed and float with the
pinned compiler. They cover the original reliable message exchange and
revocation, all five native rejection cases, queue capacity, timeout,
malformed packets, acknowledgement size and version, clock reversal,
delayed links, expiration and boundary lengths. The first module run
reported an invalid byte constructor in the oversized fixture. Replaced
it with a typed array and reran. No transport DLL or network service is
needed for these loopback checks.

The C++ authority and UDP portions of SessionProbe.cpp remain. Next attach
the session to the Fledge authority and repeat those scenarios. The last
measurement before this stage was 31.3% switched and 57.5% written.
