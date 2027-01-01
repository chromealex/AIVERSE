# Stage one project rule binding for judge and peers

Implementation 35bf041b19.

The server_data owner already passes the compiled project binding to
headless_rules.bind for both the judge and the peer. The builder used
to reject those two applications. Allow them to use the same selected
rules and map entry points as headless and battle. Standalone.cmake
tracks that input list, writes a separate dependency key per target and
passes the optional project_server registry to the server only.

Two compiler-free builder tests passed across the four supported and two
unrelated applications. These tests mock staging and verify the actual
arguments received by each stage. No compiler or socket was opened.
The new CMake selection still needs configuration after the quiet window,
including a transition from a scripted build to a generic one. Then check
the selected server, netbot and battle against the same project.
