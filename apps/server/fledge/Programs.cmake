if(NOT NEMI_DESKTOP OR NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux)$"
   OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic")
    message(FATAL_ERROR "Fledge network programs require a deterministic Linux or macOS desktop build")
endif()
include("${PROJECT_SOURCE_DIR}/apps/headless/fledge/Standalone.cmake")
foreach(_app IN ITEMS server netbot battle)
    nemi_fledge_program(nemi_${_app} ${_app} ${_app}/main ${_app})
endforeach()
if(NEMI_BUILD_TESTS)
    add_test(NAME fledge_battle_cli COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_battle_test.py" $<TARGET_FILE:nemi_battle>)
endif()
