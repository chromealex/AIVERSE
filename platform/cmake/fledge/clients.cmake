# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(actor_hands)
nemi_fledge_test(actor_screen)
nemi_fledge_test(client_files)
target_link_libraries(nemi_fledge_client_files_tests PRIVATE nemi_engine nemi_pack)
nemi_fledge_test(pad_cursor apps/client/ClientGamepad.cpp apps/client/ClientGamepadKeys.cpp
    engine/platform/gamepad/GamepadCommon.cpp engine/platform/gamepad/GamepadNone.cpp)
target_link_libraries(nemi_fledge_pad_cursor_tests PRIVATE nemi_engine)
nemi_fledge_test(place_rules)
include(${NEMI_FLEDGE_ROOT}/demos/anatomy-fps-spas/fledge/Library.cmake)
nemi_fledge_test(anatomy)
target_link_libraries(nemi_fledge_anatomy_tests PRIVATE nemi_anatomy_fledge)
