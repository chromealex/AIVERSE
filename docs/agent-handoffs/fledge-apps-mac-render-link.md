# Keep window dependencies out of the Mac Debug recording test
Apps, claude/project-thread-85kgdi.
Implementation 902b9817af.


The full build reached nemi_tests at 97% and failed on windowWidth,
windowHeight and dpiScale in FlatDraw::newFrame(). The existing mock
platform in tests/tests_script_commands.cpp only implements touch and
content queries. GameView references drawing methods from that same
object. Use the existing Release dead-strip policy for this Apple Debug
test target too. Unresolved live symbols still fail the link. No window
stub, runtime source or client linker change.

Rebuilt nemi_tests on macOS x86_64 Debug. The original view_entity_fx
filter passed 51 checks and rts_view_commits_visual_epoch passed 11.
Earlier the disk filled at 82%. The same build resumed after free space
returned, including nemi_ecs_native_unit_integration_test. The complete
build has resumed. Next verify the client and remaining programs.
Progress 31.3% switched, 58.3% written.
