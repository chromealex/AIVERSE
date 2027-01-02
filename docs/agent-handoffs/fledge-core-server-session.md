# Dedicated server startup and update order

Implementation 1f460581b6.

Base bcb41168c3. Measured 31.3% switched and 56.0% written.
Compared apps/server/main.cpp and engine/net/server/ServerExtension.h.
game/server_session configures the registered extensions, creates a
match_host.Server with the shared arbiter, starts listeners and extensions
and polls control, player transports and extensions in that order.
Explicit close is idempotent and stops the server before its listeners.

server_session_test passed 2/2 fixed and 2/2 float in the interpreter.
Verified startup messages, the 60000 ms boundary, shutdown, unknown
extension, unreadable config and failed startup with injected ports.
The server was real and no sockets were opened. Next wire match_ports
and add a standalone host. Native extensions still need a native build.
