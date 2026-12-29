# Build the same target for existing CTest, importers and packaging. The emitted
# translation unit includes the Fledge runtime but not its native image codecs.
if(CMAKE_CROSSCOMPILING OR MSVC OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic")
    message(FATAL_ERROR "Standalone Fledge headless requires a native deterministic GCC or Clang build")
endif()
set(NEMI_FLEDGE_SOURCE "" CACHE PATH "Pinned Fledge source checkout with a release compiler")
set(_compiler "${NEMI_FLEDGE_SOURCE}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}")
if(NOT EXISTS "${_compiler}")
    message(FATAL_ERROR "Set NEMI_FLEDGE_SOURCE to the pinned Fledge checkout after cargo build --release")
endif()
set(_engine "${PROJECT_SOURCE_DIR}/engine/fledge")
set(_builder "${PROJECT_SOURCE_DIR}/tools/fledge/build_battle.py")
set(_work "${CMAKE_CURRENT_BINARY_DIR}/headless-fledge")
file(GLOB _modules CONFIGURE_DEPENDS "${_engine}/*.fdg" "${_engine}/game/*.fdg")
add_custom_command(OUTPUT "${_work}/program.c"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${_work}"
    COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}" "FLEDGE_EMIT_C=${_work}/pending.c"
        "${Python3_EXECUTABLE}" -B "${_builder}" --app headless --release "${_work}/reference${CMAKE_EXECUTABLE_SUFFIX}"
    COMMAND "${CMAKE_COMMAND}" -E rename "${_work}/pending.c" "${_work}/program.c"
    DEPENDS ${_modules} "${_compiler}" "${_builder}" "${CMAKE_CURRENT_LIST_DIR}/main.fdg"
        "${PROJECT_SOURCE_DIR}/CMakeLists.txt" "${PROJECT_SOURCE_DIR}/tools/release/release_assets.py"
        "${_engine}/fledge.lock" "${_engine}/fledge.toml" "${_engine}/generated/VERSION"
    VERBATIM)
set(_lib "${NEMI_FLEDGE_SOURCE}/std/lib")
add_executable(nemi_headless "${_work}/program.c" "${_engine}/gpu.c"
    "${_lib}/jpeg.c" "${_lib}/png.c" "${_lib}/stb.c" "${_lib}/deflate.c")
target_include_directories(nemi_headless PRIVATE "${NEMI_FLEDGE_SOURCE}/vendor")
target_compile_features(nemi_headless PRIVATE c_std_11)
target_compile_options(nemi_headless PRIVATE -w)
find_package(Threads REQUIRED)
target_link_libraries(nemi_headless PRIVATE Threads::Threads m ${CMAKE_DL_LIBS})
if(WIN32)
    target_link_libraries(nemi_headless PRIVATE ws2_32)
    target_link_options(nemi_headless PRIVATE -Wl,--stack,8388608)
endif()
if(NEMI_BUILD_TESTS)
    add_test(NAME fledge_headless_cli COMMAND "${Python3_EXECUTABLE}"
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_test.py" $<TARGET_FILE:nemi_headless>)
endif()
