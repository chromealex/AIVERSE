# The independent Gather host can initialize this in function scope.
# Later directory-level consumers still need their own project settings.
include_guard()
# Build the same target for existing CTest, importers and packaging. The emitted
# translation unit includes the Fledge runtime but not its native image codecs.
if(CMAKE_CROSSCOMPILING OR MSVC)
    message(FATAL_ERROR "Standalone Fledge requires a native GCC or Clang build")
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
        message(FATAL_ERROR "Fledge embeds one architecture in each replay ID. Build each program separately for each architecture.")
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
# Module test runners can briefly link test cases into the import root.
list(FILTER _modules EXCLUDE REGEX "/([^/]+_test|test_process_[^/]+)[.]fdg$")
set(NEMI_FLEDGE_RULES "" CACHE FILEPATH "Fledge register(s) module or JSON map-to-module index")
set(NEMI_FLEDGE_RULES_MAP "" CACHE STRING "Project-relative map with additional ported scripts")
if(NEMI_FLEDGE_RULES_MAP AND NOT NEMI_FLEDGE_RULES)
    message(FATAL_ERROR "NEMI_FLEDGE_RULES_MAP needs NEMI_FLEDGE_RULES")
endif()
set(_script_args)
set(_script_inputs)
if(NEMI_FLEDGE_RULES)
    if(NOT EXISTS "${NEMI_FLEDGE_RULES}" OR IS_DIRECTORY "${NEMI_FLEDGE_RULES}")
        message(FATAL_ERROR "NEMI_FLEDGE_RULES must name a Fledge module or rule index")
    endif()
    # Read the same commented game.json and custom rules path as the builder.
    execute_process(COMMAND "${Python3_EXECUTABLE}" -B -c
        "import sys, pathlib; from tools.fledge.build_battle import rule_inputs; print(';'.join(p.as_posix() for p in rule_inputs(pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2]))))"
        "${NEMI_CONTENT_DIR}" "${NEMI_FLEDGE_RULES}" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        OUTPUT_VARIABLE _rules_documents OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${NEMI_CONTENT_DIR}/game.json" "${NEMI_FLEDGE_RULES}" ${_rules_documents} "${_builder}" "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py")
    file(GLOB_RECURSE _rules_scripts CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts/*.lua")
    set(_script_inputs "${NEMI_FLEDGE_RULES}" "${NEMI_CONTENT_DIR}/game.json"
        ${_rules_documents} "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py" ${_rules_scripts})
    set(_script_args --rules "${NEMI_FLEDGE_RULES}" --rules-project "${NEMI_CONTENT_DIR}")
    if(NEMI_FLEDGE_RULES_MAP)
        get_filename_component(_rules_map "${NEMI_FLEDGE_RULES_MAP}" ABSOLUTE BASE_DIR "${NEMI_CONTENT_DIR}")
        list(APPEND _script_args --rules-map "${_rules_map}")
        list(APPEND _script_inputs "${_rules_map}")
    endif()
endif()
set(_lib "${NEMI_FLEDGE_SOURCE}/std/lib")
find_package(Threads REQUIRED)
function(nemi_fledge_standalone_program name app entry stem)
    set(_extra)
    if(app STREQUAL "headless")
        list(APPEND _rules_inputs "${_work}/binding.key")
    else()
        set(_rules_args)
        set(_rules_inputs)
    endif()
    if(app MATCHES "^(battle|server|netbot)$")
        set(_rules_args ${_script_args})
        set(_rules_inputs ${_script_inputs})
        if(app STREQUAL "server" AND NEMI_FLEDGE_SERVER_EXTENSIONS)
            list(APPEND _rules_args --server-extensions "${NEMI_FLEDGE_SERVER_EXTENSIONS}")
            list(APPEND _rules_inputs "${NEMI_FLEDGE_SERVER_EXTENSIONS}")
        endif()
        string(SHA256 _network_key "${_rules_args};${_rules_inputs}")
        file(GENERATE OUTPUT "${_work}/${stem}.key" CONTENT "${_network_key}\n")
        list(APPEND _rules_inputs "${_work}/${stem}.key")
    endif()
    if(app MATCHES "^(battle|server|netbot|actor-server|actor-probe)$")
        set(_system "${PROJECT_SOURCE_DIR}/engine/system/fledge")
        file(GLOB _transport CONFIGURE_DEPENDS "${_system}/*.fdg")
        list(APPEND _extra "${_system}/SocketHost.c" "${_system}/NativeCall.c" "${_system}/AppleCalls.c")
        list(APPEND _rules_inputs ${_transport} ${_extra})
    endif()
    get_filename_component(_app_dir "${entry}" DIRECTORY)
    get_filename_component(_file "${entry}" NAME)
    add_custom_command(OUTPUT "${_work}/${stem}.c"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${_work}"
        COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}"
            "${Python3_EXECUTABLE}" -B "${_builder}" --app ${app} --release
            --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}"
            ${_rules_args} --emit-c-only "${_work}/${stem}.pending.c"
        COMMAND "${CMAKE_COMMAND}" -E rename "${_work}/${stem}.pending.c" "${_work}/${stem}.c"
        DEPENDS ${_rules_inputs} ${_modules} "${_compiler}" "${_builder}" "${PROJECT_SOURCE_DIR}/apps/${_app_dir}/fledge/${_file}.fdg"
            "${PROJECT_SOURCE_DIR}/CMakeLists.txt" "${PROJECT_SOURCE_DIR}/tools/release/release_assets.py"
            "${_engine}/fledge.lock" "${_engine}/fledge.toml" "${_engine}/generated/VERSION"
        VERBATIM)
    add_executable(${name} "${_work}/${stem}.c" "${_engine}/gpu.c" ${_extra}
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
