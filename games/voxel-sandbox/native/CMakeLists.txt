# Voxel sandbox game (docs/voxel.md, skills/workflow/nemi-voxel-game): module + session, dedicated server,
# desktop client, tests. The voxel library packages come from libraries/catalog.json (NEMI::lib_voxel_*).
# Game code outside the engine (games/README.md): the engine core never names it; VoxelHostRegistration.cpp
# registers its systems with the one game host (engine/game/HostSystems.h).
set(VOXEL_GAME_DIR "${CMAKE_CURRENT_LIST_DIR}/..")
set(NEMI_VOXEL_LIBS NEMI::lib_voxel_world NEMI::lib_voxel_light NEMI::lib_voxel_mesh NEMI::lib_voxel_gen
    NEMI::lib_voxel_ticks NEMI::lib_voxel_nav)
# Compile the simulation once. Keep the complete archive for direct linkers,
# while offline GameCore hosts need neither VoxelSession nor its transport.
add_library(nemi_voxelgame_objects OBJECT VoxelGame.cpp)
target_include_directories(nemi_voxelgame_objects PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(nemi_voxelgame_objects PUBLIC nemi_engine ${NEMI_VOXEL_LIBS})
add_library(nemi_voxelgame_core STATIC)
target_link_libraries(nemi_voxelgame_core PUBLIC nemi_voxelgame_objects nemi_game)
add_library(nemi_voxelgame STATIC VoxelSession.cpp)
target_link_libraries(nemi_voxelgame PUBLIC nemi_voxelgame_objects nemi_game nemi_net NEMI::lib_voxel_replication)
add_library(NEMI::voxelgame ALIAS nemi_voxelgame)
if(NEMI_GAME_WITH_VOXEL_SYSTEMS)
    # Every program that links the game host gets the registration object; it references makeVoxelHost(), which
    # pulls the module out of the static library. The object only needs the engine headers (no link to
    # nemi_game, which would make a cycle through these interface sources).
    add_library(nemi_voxelgame_registration OBJECT VoxelHostRegistration.cpp)
    target_link_libraries(nemi_voxelgame_registration PRIVATE nemi_engine)
    target_include_directories(nemi_voxelgame_registration PRIVATE ${PROJECT_SOURCE_DIR})
    target_sources(nemi_game INTERFACE $<TARGET_OBJECTS:nemi_voxelgame_registration>)
    target_link_libraries(nemi_game INTERFACE nemi_voxelgame_core)
else()
    # Packaged client without the module: voxel projects are refused with the packaging.engineModules message.
    add_library(nemi_voxelgame_registration OBJECT VoxelHostDisabled.cpp)
    target_link_libraries(nemi_voxelgame_registration PRIVATE nemi_engine)
    target_include_directories(nemi_voxelgame_registration PRIVATE ${PROJECT_SOURCE_DIR})
    target_sources(nemi_game INTERFACE $<TARGET_OBJECTS:nemi_voxelgame_registration>)
endif()
if(NEMI_BUILD_TESTS)
    add_executable(nemi_voxel_game_tests ${VOXEL_GAME_DIR}/tests/game_tests.cpp)
    target_link_libraries(nemi_voxel_game_tests PRIVATE nemi_voxelgame)
    add_test(NAME voxel_game COMMAND nemi_voxel_game_tests ${PROJECT_SOURCE_DIR})
    if(TARGET nemi_headless)   # bot match runner on a voxel project (GameCore host systems, grid bots idle)
        add_test(NAME voxel_bot_match COMMAND nemi_headless --project ${NEMI_TEMPLATES_DIR}/voxel_sandbox --seed 1 --max-seconds 10)
        # Debug options that read the grid state: --dump skips it, the benchmarks refuse voxel projects.
        add_test(NAME voxel_bot_match_dump COMMAND nemi_headless --project ${NEMI_TEMPLATES_DIR}/voxel_sandbox --seed 1 --max-seconds 2 --dump)
        add_test(NAME voxel_bench_refused COMMAND nemi_headless --project ${NEMI_TEMPLATES_DIR}/voxel_sandbox --seed 1 --bench-paths 10)
        set_tests_properties(voxel_bench_refused PROPERTIES PASS_REGULAR_EXPRESSION "not supported on voxel projects")
    endif()
endif()
if(NEMI_BUILD_SERVER AND NOT EMSCRIPTEN)
    if(_standalone_network)
        # Programs.cmake in the parent directory has initialized the standalone toolchain.
        nemi_fledge_standalone_program(nemi_voxel_server voxel-server
            "${VOXEL_GAME_DIR}/apps/fledge/server.fdg" voxel_server)
    else()
        add_executable(nemi_voxel_server ${VOXEL_GAME_DIR}/apps/server.cpp)
        target_link_libraries(nemi_voxel_server PRIVATE nemi_voxelgame)
    endif()
    if(NEMI_BUILD_TESTS)
        if(_standalone_network AND _headless_arch STREQUAL "universal")
            add_test(NAME fledge_voxel_universal COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_network_universal.py" --voxel $<TARGET_FILE:nemi_voxel_server>)
            set_tests_properties(fledge_voxel_universal PROPERTIES TIMEOUT 180)
        endif()
        if(_standalone_network AND NEMI_GAME_WITH_VOXEL_SYSTEMS)
            add_executable(nemi_voxel_live_client "${PROJECT_SOURCE_DIR}/tests/fledge/voxel_live.cpp")
            target_link_libraries(nemi_voxel_live_client PRIVATE nemi_voxelgame)
            add_test(NAME fledge_voxel_live COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_voxel_live.py"
                $<TARGET_FILE:nemi_voxel_server> "${NEMI_TEMPLATES_DIR}/voxel_sandbox"
                $<TARGET_FILE:nemi_voxel_live_client>)
            set_tests_properties(fledge_voxel_live PROPERTIES TIMEOUT 150)
        endif()
        add_test(NAME voxel_server COMMAND nemi_voxel_server --project ${NEMI_TEMPLATES_DIR}/voxel_sandbox --ticks 100 --loopback --port 27290)
    endif()
endif()
# Voxel projects run in the one game client (apps/client/main.cpp: game.json "module" "voxel").
# Every platform: NEMI_CLIENT_TARGET is "main" (a shared library) on Android, nemi_client elsewhere.
if(NEMI_BUILD_CLIENT AND NOT NEMI_SCENE_CLIENT AND NEMI_GAME_WITH_VOXEL_SYSTEMS)
    target_sources(${NEMI_CLIENT_TARGET} PRIVATE ${VOXEL_GAME_DIR}/apps/client.cpp view/VoxelView.cpp)
    target_link_libraries(${NEMI_CLIENT_TARGET} PRIVATE NEMI::libraries)
    target_compile_definitions(${NEMI_CLIENT_TARGET} PRIVATE NEMI_CLIENT_VOXEL=1)
    target_link_libraries(${NEMI_CLIENT_TARGET} PRIVATE nemi_voxelgame)
endif()
