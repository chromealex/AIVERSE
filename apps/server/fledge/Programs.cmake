if(NOT NEMI_DESKTOP OR NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux)$"
   OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic")
    message(FATAL_ERROR "Fledge network programs require a deterministic Linux or macOS desktop build")
endif()
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Standalone.cmake")
set(NEMI_FLEDGE_SERVER_EXTENSIONS "" CACHE FILEPATH "Fledge project_server module for the standalone server")
if(NEMI_FLEDGE_SERVER_EXTENSIONS AND NOT EXISTS "${NEMI_FLEDGE_SERVER_EXTENSIONS}")
    message(FATAL_ERROR "NEMI_FLEDGE_SERVER_EXTENSIONS must name a Fledge file")
endif()
foreach(_app IN ITEMS server netbot city)
    nemi_fledge_standalone_program(nemi_${_app} ${_app} ${_app}/main ${_app})
endforeach()
if(NEMI_BUILD_TESTS)
    if(_headless_arch STREQUAL "universal")
        set(_reader)
        if(TARGET nemi_headless AND _use_fledge_headless)
            set(_reader --headless $<TARGET_FILE:nemi_headless>)
        endif()
        add_test(NAME fledge_network_universal COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_network_universal.py"
            --network $<TARGET_FILE:nemi_server> $<TARGET_FILE:nemi_netbot> $<TARGET_FILE:nemi_battle> ${_reader})
        set_tests_properties(fledge_network_universal PROPERTIES TIMEOUT 180)
    endif()
    add_test(NAME fledge_city_udp COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_city_udp.py" $<TARGET_FILE:nemi_city>)
    set_tests_properties(fledge_city_udp PROPERTIES TIMEOUT 60)
    add_test(NAME fledge_server_netbot COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_server_netbot.py"
        $<TARGET_FILE:nemi_server> $<TARGET_FILE:nemi_netbot> --repeat)
    set_tests_properties(fledge_server_netbot PROPERTIES TIMEOUT 90)
    if(TARGET nemi_headless AND _use_fledge_headless)
        add_test(NAME fledge_server_replay COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_server_netbot.py"
            $<TARGET_FILE:nemi_server> $<TARGET_FILE:nemi_netbot>
            --headless $<TARGET_FILE:nemi_headless>)
        set_tests_properties(fledge_server_replay PROPERTIES TIMEOUT 90)
        if(NOT NEMI_FLEDGE_RULES AND NOT _project_fledge AND EXISTS "${NEMI_TEMPLATES_DIR}/scripted/game.json")
            add_test(NAME fledge_server_scripted COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_server_netbot.py"
                $<TARGET_FILE:nemi_server> $<TARGET_FILE:nemi_netbot>
                --scripted "${NEMI_TEMPLATES_DIR}/scripted" --headless $<TARGET_FILE:nemi_headless>)
            set_tests_properties(fledge_server_scripted PROPERTIES TIMEOUT 90)
        endif()
    endif()
endif()

include("${PROJECT_SOURCE_DIR}/apps/battle/fledge/Program.cmake")

# The native target still supports other snapshot types and persistent worlds.
option(NEMI_FLEDGE_ACTOR_ARENA "Build standalone actor arenas and their session probe" OFF)
if(NEMI_FLEDGE_ACTOR_ARENA)
    foreach(_role IN ITEMS server probe)
        nemi_fledge_standalone_program(nemi_fledge_actor_${_role} actor-${_role} actor/${_role} actor_${_role})
    endforeach()
    if(NEMI_BUILD_TESTS)
        add_test(NAME fledge_actor_arena COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_actor_server.py"
            $<TARGET_FILE:nemi_fledge_actor_server> --probe $<TARGET_FILE:nemi_fledge_actor_probe>)
        set_tests_properties(fledge_actor_arena PROPERTIES TIMEOUT 180)
        if(NEMI_NUMERIC_MODE STREQUAL "deterministic" AND EXISTS "${NEMI_TEMPLATES_DIR}/fps_training/game.json")
            add_test(NAME fledge_actor_catalog COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_actor_catalog.py"
                $<TARGET_FILE:nemi_fledge_actor_server> "${NEMI_TEMPLATES_DIR}"
                --probe $<TARGET_FILE:nemi_fledge_actor_probe>)
            set_tests_properties(fledge_actor_catalog PROPERTIES TIMEOUT 300)
        endif()
    endif()
endif()
