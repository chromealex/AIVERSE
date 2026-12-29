# Build the same target for existing CTest, importers and packaging. The emitted
# translation unit includes the Fledge runtime but not its native image codecs.
if(CMAKE_CROSSCOMPILING OR MSVC)
    message(FATAL_ERROR "Standalone Fledge headless requires a native GCC or Clang build")
endif()
set(_compiler "${NEMI_FLEDGE_SOURCE}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}")
if(NOT EXISTS "${_compiler}")
    message(FATAL_ERROR "Set NEMI_FLEDGE_SOURCE to the pinned Fledge checkout after cargo build --release")
endif()
set(_engine "${PROJECT_SOURCE_DIR}/engine/fledge")
set(_builder "${PROJECT_SOURCE_DIR}/tools/fledge/build_battle.py")
# Fledge may run on a different CPU than the C compiler (e.g. Rosetta).
# Float replay IDs must describe the final executable.
set(_headless_arch "${CMAKE_SYSTEM_PROCESSOR}")
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    list(LENGTH CMAKE_OSX_ARCHITECTURES _headless_count)
    if(_headless_count GREATER 1)
        message(FATAL_ERROR "Fledge embeds one architecture in each replay ID. Build nemi_headless separately for each architecture.")
    endif()
    set(_headless_arch "${CMAKE_OSX_ARCHITECTURES}")
endif()
string(TOLOWER "${_headless_arch}" _headless_arch)
if(_headless_arch MATCHES "^(amd64|x64)$")
    set(_headless_arch x86_64)
elseif(_headless_arch STREQUAL "aarch64")
    set(_headless_arch arm64)
endif()
set(_work "${CMAKE_CURRENT_BINARY_DIR}/headless-fledge/${NEMI_NUMERIC_MODE}/${_headless_arch}")
file(GLOB _modules CONFIGURE_DEPENDS "${_engine}/*.fdg" "${_engine}/game/*.fdg")
add_custom_command(OUTPUT "${_work}/program.c"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${_work}"
    COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}"
        "${Python3_EXECUTABLE}" -B "${_builder}" --app headless --release
        --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}"
        --emit-c-only "${_work}/pending.c"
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
    add_test(NAME fledge_headless_default COMMAND "${CMAKE_COMMAND}" -P
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_default.cmake")
    if(NEMI_NUMERIC_MODE STREQUAL "deterministic")
        add_test(NAME fledge_headless_modules COMMAND "${Python3_EXECUTABLE}"
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_modules.py" $<TARGET_FILE:nemi_headless>)
    endif()
    add_test(NAME fledge_headless_cli COMMAND "${Python3_EXECUTABLE}"
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_test.py" $<TARGET_FILE:nemi_headless>
        --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}")
endif()
