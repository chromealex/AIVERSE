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
set(NEMI_FLEDGE_RULES "" CACHE FILEPATH "Fledge register(s) module for the scripts in NEMI_CONTENT_DIR")
set(NEMI_FLEDGE_RULES_MAP "" CACHE STRING "Project-relative map with additional ported scripts")
if(NEMI_FLEDGE_RULES_MAP AND NOT NEMI_FLEDGE_RULES)
    message(FATAL_ERROR "NEMI_FLEDGE_RULES_MAP needs NEMI_FLEDGE_RULES")
endif()
set(_rules_args)
set(_rules_inputs)
if(NEMI_FLEDGE_RULES)
    if(NOT EXISTS "${NEMI_FLEDGE_RULES}" OR IS_DIRECTORY "${NEMI_FLEDGE_RULES}")
        message(FATAL_ERROR "NEMI_FLEDGE_RULES must name an existing Fledge file")
    endif()
    # Read the same commented game.json and custom rules path as the builder.
    execute_process(COMMAND "${Python3_EXECUTABLE}" -B -c
        "import sys, pathlib; from tools.fledge.build_battle import rules_document; print(rules_document(pathlib.Path(sys.argv[1])).as_posix())"
        "${NEMI_CONTENT_DIR}" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE _rules_document OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${NEMI_CONTENT_DIR}/game.json" "${_builder}" "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py")
    file(GLOB_RECURSE _rules_scripts CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts/*.lua")
    set(_rules_inputs "${NEMI_FLEDGE_RULES}" "${NEMI_CONTENT_DIR}/game.json"
        "${_rules_document}" "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py" ${_rules_scripts})
    set(_rules_args --rules "${NEMI_FLEDGE_RULES}" --rules-project "${NEMI_CONTENT_DIR}")
    if(NEMI_FLEDGE_RULES_MAP)
        get_filename_component(_rules_map "${NEMI_FLEDGE_RULES_MAP}" ABSOLUTE BASE_DIR "${NEMI_CONTENT_DIR}")
        list(APPEND _rules_args --rules-map "${_rules_map}")
        list(APPEND _rules_inputs "${_rules_map}")
    endif()
endif()
# Stage optional installers and AI policies independently. Watching both
# exact names also catches files added after the initial configuration.
set(_project_fledge)
if(_native_dir)
    foreach(_kind IN ITEMS native ai)
        file(GLOB _binding CONFIGURE_DEPENDS "${_native_dir}/project_${_kind}.fdg")
        if(_binding)
            if(IS_DIRECTORY "${_binding}")
                message(FATAL_ERROR "project_${_kind}.fdg must be a file")
            endif()
            list(APPEND _rules_args "--${_kind}" "${_binding}")
            list(APPEND _project_fledge "${_binding}")
            if(_kind STREQUAL "ai")
                file(GLOB _decisions CONFIGURE_DEPENDS "${_native_dir}/../fledge/*.fdg")
                list(APPEND _project_fledge ${_decisions})
            endif()
        endif()
    endforeach()
    list(APPEND _rules_inputs ${_project_fledge})
endif()
# Make also needs a changed prerequisite when switching modules, removing a
# script or returning to the generic build with an older source timestamp.
string(SHA256 _rules_key "${_rules_inputs}")
file(GENERATE OUTPUT "${_work}/binding.key" CONTENT "${_rules_key}\n")
set(_lib "${NEMI_FLEDGE_SOURCE}/std/lib")
find_package(Threads REQUIRED)
function(nemi_fledge_headless_program name app entry stem)
    if(app STREQUAL "community")
        set(_rules_args)
        set(_rules_inputs)
    endif()
    add_custom_command(OUTPUT "${_work}/${stem}.c"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${_work}"
        COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}"
            "${Python3_EXECUTABLE}" -B "${_builder}" --app ${app} --release
            --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}"
            ${_rules_args} --emit-c-only "${_work}/${stem}.pending.c"
        COMMAND "${CMAKE_COMMAND}" -E rename "${_work}/${stem}.pending.c" "${_work}/${stem}.c"
        DEPENDS "${_work}/binding.key" ${_rules_inputs} ${_modules} "${_compiler}" "${_builder}" "${CMAKE_CURRENT_LIST_DIR}/${entry}.fdg"
            "${PROJECT_SOURCE_DIR}/CMakeLists.txt" "${PROJECT_SOURCE_DIR}/tools/release/release_assets.py"
            "${_engine}/fledge.lock" "${_engine}/fledge.toml" "${_engine}/generated/VERSION"
        VERBATIM)
    add_executable(${name} "${_work}/${stem}.c" "${_engine}/gpu.c"
        "${_lib}/jpeg.c" "${_lib}/png.c" "${_lib}/stb.c" "${_lib}/deflate.c")
    target_include_directories(${name} PRIVATE "${NEMI_FLEDGE_SOURCE}/vendor")
    target_compile_features(${name} PRIVATE c_std_11)
    target_compile_options(${name} PRIVATE -w)
    target_link_libraries(${name} PRIVATE Threads::Threads m ${CMAKE_DL_LIBS})
    if(WIN32)
        target_link_libraries(${name} PRIVATE ws2_32)
        target_link_options(${name} PRIVATE -Wl,--stack,8388608)
    endif()
endfunction()
nemi_fledge_headless_program(nemi_headless headless main program)
if(UNIX AND NOT EMSCRIPTEN AND NOT ANDROID AND NOT IOS)
    option(NEMI_FLEDGE_COMMUNITY_HOST "Use the Fledge Gather Lab authority and POSIX spool" OFF)
    if(NEMI_FLEDGE_COMMUNITY_HOST)
        if(NOT ((APPLE AND _headless_arch STREQUAL "arm64") OR
                (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _headless_arch MATCHES "^(arm64|x86_64)$")))
            message(FATAL_ERROR "The Fledge job spool requires macOS arm64 or Linux arm64/x86_64")
        endif()
        nemi_fledge_headless_program(nemi_community_llm_host community community community)
        if(NEMI_BUILD_TESTS)
            add_test(NAME fledge_community_host COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_community_host.py" $<TARGET_FILE:nemi_community_llm_host>)
        endif()
    endif()
endif()
if(NEMI_BUILD_TESTS)
    add_test(NAME fledge_headless_default COMMAND "${CMAKE_COMMAND}" -P
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_default.cmake")
    if(NEMI_NUMERIC_MODE STREQUAL "deterministic")
        add_test(NAME fledge_headless_ai_staging COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_ai_staging.py")
        if(NOT NEMI_FLEDGE_RULES AND NOT _project_fledge)
            add_test(NAME fledge_headless_builtin_lab COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless> --builtin)
        elseif(NEMI_FLEDGE_RULES STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/rules/lab_rules.fdg"
           AND NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/tests/checksums/games/lua_lab")
            add_test(NAME fledge_headless_binding COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless>)
        endif()
        add_test(NAME fledge_headless_modules COMMAND "${Python3_EXECUTABLE}"
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_modules.py" $<TARGET_FILE:nemi_headless>)
    endif()
    add_test(NAME fledge_headless_cli COMMAND "${Python3_EXECUTABLE}"
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_test.py" $<TARGET_FILE:nemi_headless>
        --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}")
endif()
