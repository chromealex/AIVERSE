# The independent Gather host can initialize this in function scope.
# Later directory-level consumers still need their own project settings.
include_guard()
# Build the same target for existing CTest, importers and packaging. The emitted
# translation unit includes the Fledge runtime but not its native image codecs.
include("${CMAKE_CURRENT_LIST_DIR}/Runtime.cmake")
nemi_fledge_target_arch(_headless_arch)
if(MSVC)
    message(FATAL_ERROR "Standalone Fledge requires a native GCC or Clang build")
elseif(CMAKE_CROSSCOMPILING)
    if(NOT _nemi_mingw_checkout OR NOT MINGW OR NOT CMAKE_SYSTEM_NAME STREQUAL "Windows"
       OR NOT _headless_arch STREQUAL "x86_64" OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic")
        message(FATAL_ERROR "Standalone Fledge cross-compilation requires deterministic MinGW Windows x64 headless")
    endif()
    # CMAKE_EXECUTABLE_SUFFIX describes the target, not the host compiler.
    nemi_host_fledge_compiler(_compiler "${NEMI_FLEDGE_SOURCE}")
else()
    set(_compiler "${NEMI_FLEDGE_SOURCE}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}")
endif()
if(NOT EXISTS "${_compiler}")
    message(FATAL_ERROR "Set NEMI_FLEDGE_SOURCE to the pinned Fledge checkout after cargo build --release")
endif()
set(_engine "${PROJECT_SOURCE_DIR}/engine/fledge")
set(_builder "${PROJECT_SOURCE_DIR}/tools/fledge/build_battle.py")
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
function(nemi_fledge_standalone_program name app entry stem)
    set(_extra)
    set(_target_args)
    if(CMAKE_CROSSCOMPILING)
        if(NOT app STREQUAL "headless" OR NOT name STREQUAL "nemi_headless")
            message(FATAL_ERROR "Only nemi_headless can use the MinGW host compiler path")
        endif()
        set(_target_args --target-os windows)
    endif()
    if(app STREQUAL "headless")
        list(APPEND _rules_inputs "${_work}/binding.key")
    else()
        set(_rules_args)
        set(_rules_inputs)
    endif()
    if(app MATCHES "^(battle|server|netbot|city)$")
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
    if(app MATCHES "^(battle|server|netbot|city|actor-server|actor-probe|voxel-server)$")
        set(_system "${PROJECT_SOURCE_DIR}/engine/system/fledge")
        file(GLOB _transport CONFIGURE_DEPENDS "${_system}/*.fdg")
        list(APPEND _extra "${_system}/SocketHost.c" "${_system}/NativeCall.c" "${_system}/AppleCalls.c")
        list(APPEND _rules_inputs ${_transport} ${_extra})
    endif()
    if(IS_ABSOLUTE "${entry}")
        get_filename_component(_entry "${entry}" ABSOLUTE)
    else()
        get_filename_component(_app_dir "${entry}" DIRECTORY)
        get_filename_component(_file "${entry}" NAME)
        set(_entry "${PROJECT_SOURCE_DIR}/apps/${_app_dir}/fledge/${_file}.fdg")
    endif()
    set(cpus "${_headless_arch}")
    if(_headless_arch STREQUAL "universal")
        set(cpus arm64 x86_64)
    endif()
    foreach(cpu IN LISTS cpus)
        set(folder "${_work}")
        if(_headless_arch STREQUAL "universal")
            string(APPEND folder "/${cpu}")
        endif()
        add_custom_command(OUTPUT "${folder}/${stem}.c"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${folder}"
            COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}"
                "${Python3_EXECUTABLE}" -B "${_builder}" --app ${app} --release
                --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${cpu}" ${_target_args}
                ${_rules_args} --emit-c-only "${folder}/${stem}.pending.c"
            COMMAND "${CMAKE_COMMAND}" -E rename "${folder}/${stem}.pending.c" "${folder}/${stem}.c"
            DEPENDS ${_rules_inputs} ${_modules} "${_compiler}" "${_builder}" "${_entry}"
                "${CMAKE_CURRENT_FUNCTION_LIST_FILE}"
                "${PROJECT_SOURCE_DIR}/CMakeLists.txt" "${PROJECT_SOURCE_DIR}/tools/release/release_assets.py"
                "${_engine}/fledge.lock" "${_engine}/fledge.toml" "${_engine}/generated/VERSION"
            VERBATIM)
    endforeach()
    if(_headless_arch STREQUAL "universal")
        nemi_fledge_universal_source("${_work}/${stem}.c" "arm64/${stem}.c" "x86_64/${stem}.c"
            "${_work}/arm64/${stem}.c" "${_work}/x86_64/${stem}.c")
    endif()
    nemi_add_fledge_executable(${name} "${_work}/${stem}.c" "${NEMI_FLEDGE_SOURCE}" ${_extra})
endfunction()
