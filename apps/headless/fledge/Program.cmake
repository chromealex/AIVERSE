# An unset interpreter option is project-dependent. Never cache its default
# when the same build directory may next select a different project.
# STRING preserves a relative -D value for rejection instead of making it absolute.
set(NEMI_FLEDGE_SCRIPT_BINDINGS "" CACHE STRING "Absolute path to one trusted C or C++ script bindings source")
set(NEMI_FLEDGE_COMPILED_BINDINGS "" CACHE STRING "Absolute path to one trusted C or C++ project bindings source")
if(NOT "${NEMI_FLEDGE_SCRIPT_BINDINGS}" STREQUAL "" AND NOT NEMI_FLEDGE_INTERPRETER)
    message(FATAL_ERROR "NEMI_FLEDGE_SCRIPT_BINDINGS requires NEMI_FLEDGE_INTERPRETER=ON")
endif()
# Check the final entry again on incremental builds, including same-time symlink swaps.
set(_check_binding "import os, sys; p=sys.argv[1]; sys.exit(os.path.islink(p) or not os.path.isfile(p))")
foreach(_option IN ITEMS NEMI_FLEDGE_SCRIPT_BINDINGS NEMI_FLEDGE_COMPILED_BINDINGS)
    set(_source "${${_option}}")
    if("${_source}" STREQUAL "")
        continue()
    endif()
    cmake_path(IS_ABSOLUTE _source _binding_absolute)
    if(NOT _binding_absolute OR "${_source}" MATCHES "[;\r\n]|[$]<" OR NOT "${_source}" MATCHES "[.](c|cpp)$")
        message(FATAL_ERROR "${_option} must name one absolute .c or .cpp source")
    endif()
    execute_process(COMMAND "${Python3_EXECUTABLE}" -I -B -c "${_check_binding}" "${_source}"
        RESULT_VARIABLE _binding_status ERROR_QUIET)
    if(NOT _binding_status STREQUAL "0")
        message(FATAL_ERROR "${_option} requires a regular source file, not a link")
    endif()
    if(_source MATCHES "[.]cpp$" AND NOT CMAKE_CXX_COMPILER_LOADED)
        enable_language(CXX)
    endif()
endforeach()
if(NEMI_FLEDGE_INTERPRETER AND (NEMI_FLEDGE_RULES OR NEMI_FLEDGE_RULES_MAP))
    message(FATAL_ERROR "Migrate legacy script bindings to fledgeRules before using NEMI_FLEDGE_INTERPRETER")
endif()
if(_nemi_headless_kit)
    nemi_fledge_target_arch(_headless_arch)
    set(_rules_args)
    set(_rules_inputs)
    add_custom_target(nemi_headless_kit_check COMMAND ${_nemi_kit_verify} VERBATIM)
    set(_interpreter_root "${NEMI_FLEDGE_INTERPRETER_RUNTIME}")
    nemi_add_headless_from_kit()
    add_dependencies(nemi_headless nemi_headless_kit_check)
else()
    include("${CMAKE_CURRENT_LIST_DIR}/Standalone.cmake")
    set(_rules_args ${_script_args})
    set(_rules_inputs ${_script_inputs})
    set(_interpreter_root "${NEMI_FLEDGE_SOURCE}")
endif()
if(NEMI_FLEDGE_INTERPRETER)
    include("${CMAKE_CURRENT_LIST_DIR}/Interpreter.cmake")
    nemi_headless_script_library("${_interpreter_root}")
    if(NOT _nemi_headless_kit)
        list(APPEND _rules_args --interpreter "$<TARGET_FILE:nemi_script>")
        list(APPEND _rules_inputs nemi_script)
    endif()
endif()
# Stage optional installers and AI policies independently. Watching both
# exact names also catches files added after the initial configuration.
set(_project_fledge)
# A pinned project copy uses the engine's generic installer. Its own
# installer is an input to the factory guard, never a compiler override.
get_property(_builtin_copy DIRECTORY PROPERTY NEMI_HEADLESS_BUILTIN_COPY)
get_property(_planet_copy DIRECTORY PROPERTY NEMI_HEADLESS_PLANET_COPY)
get_property(_bw_registration DIRECTORY PROPERTY NEMI_HEADLESS_BW_REGISTRATION)
set(_installer_dir "${_native_dir}")
if(_bw_registration)
    set(_installer_dir "${PROJECT_SOURCE_DIR}/games/bunker-wars/native")
endif()
get_property(_typed_income DIRECTORY PROPERTY NEMI_HEADLESS_TYPED_INCOME)
if(_typed_income)
    set(_binding "${PROJECT_SOURCE_DIR}/engine/fledge/game/income_typed.fdg")
    list(APPEND _rules_args --native "${_binding}")
    list(APPEND _project_fledge "${_binding}")
    list(APPEND _rules_inputs "${_binding}")
elseif(_installer_dir AND NOT _builtin_copy)
    foreach(_kind IN ITEMS native ai)
        file(GLOB _binding CONFIGURE_DEPENDS "${_installer_dir}/project_${_kind}.fdg")
        if(_binding)
            if(IS_DIRECTORY "${_binding}")
                message(FATAL_ERROR "project_${_kind}.fdg must be a file")
            endif()
            list(APPEND _rules_args "--${_kind}" "${_binding}")
            list(APPEND _project_fledge "${_binding}")
            get_filename_component(_installer_name "${_installer_dir}" NAME)
            set(_shared "${_installer_dir}/../fledge")
            if(IS_SYMLINK "${_binding}" OR IS_SYMLINK "${_installer_dir}" OR
               (_installer_name STREQUAL "native" AND IS_SYMLINK "${_shared}"))
                message(FATAL_ERROR "Linked Fledge installer path")
            endif()
            if(_kind STREQUAL "ai")
                file(GLOB _decisions CONFIGURE_DEPENDS "${_shared}/*.fdg")
                list(APPEND _project_fledge ${_decisions})
            elseif(_installer_name STREQUAL "native")
                # Watch the complete sibling set. Only generated installers
                # enter the build inputs here, AI stages its own decisions.
                file(GLOB _siblings CONFIGURE_DEPENDS "${_shared}/*")
                foreach(_part IN LISTS _siblings)
                    get_filename_component(_file "${_part}" NAME)
                    if(_file MATCHES "^nemi_install_[a-z][a-z0-9_]*_module[.]fdg$")
                        if(IS_DIRECTORY "${_part}" OR IS_SYMLINK "${_part}")
                            message(FATAL_ERROR "Expected a regular Fledge installer module")
                        endif()
                        list(APPEND _project_fledge "${_part}")
                    endif()
                endforeach()
            endif()
        endif()
    endforeach()
    list(REMOVE_DUPLICATES _project_fledge)
    list(APPEND _rules_inputs ${_project_fledge})
endif()
set(_pulse_version)
if(_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/pulse/native")
    option(NEMI_TEST_PULSE_V2 "Select the doubled Pulse logic for this test project" OFF)
    set(_pulse_version 1)
    if(NEMI_TEST_PULSE_V2)
        list(APPEND _rules_args --pulse-v2)
        set(_pulse_version 2)
    endif()
endif()
if(NOT "${NEMI_FLEDGE_COMPILED_BINDINGS}" STREQUAL "")
    if(_nemi_headless_kit OR CMAKE_CROSSCOMPILING OR NOT "${_native_dir}/project_native.fdg" IN_LIST _project_fledge)
        message(FATAL_ERROR "NEMI_FLEDGE_COMPILED_BINDINGS requires a compiled project_native.fdg installer")
    endif()
    add_custom_target(nemi_compiled_binding_check
        COMMAND "${Python3_EXECUTABLE}" -I -B -c "${_check_binding}" "${NEMI_FLEDGE_COMPILED_BINDINGS}" VERBATIM)
    # Fledge also links a temporary reference program. Its linker loads
    # each declared library on the host. Use the same trusted source with
    # the correct C or C++ driver, even for an x86 target on an ARM host.
    add_library(nemi_compiled_project SHARED "${NEMI_FLEDGE_COMPILED_BINDINGS}")
    add_dependencies(nemi_compiled_project nemi_compiled_binding_check)
    set_target_properties(nemi_compiled_project PROPERTIES PREFIX "lib"
        C_VISIBILITY_PRESET default CXX_VISIBILITY_PRESET default WINDOWS_EXPORT_ALL_SYMBOLS ON)
    if(APPLE)
        execute_process(COMMAND lipo -archs "${_compiler}" OUTPUT_VARIABLE _compiler_arches
            OUTPUT_STRIP_TRAILING_WHITESPACE COMMAND_ERROR_IS_FATAL ANY)
        string(REPLACE " " ";" _compiler_arches "${_compiler_arches}")
        set_property(TARGET nemi_compiled_project PROPERTY OSX_ARCHITECTURES "${_compiler_arches}")
    endif()
    get_filename_component(_compiled_dir "${NEMI_FLEDGE_COMPILED_BINDINGS}" DIRECTORY)
    set_property(SOURCE "${NEMI_FLEDGE_COMPILED_BINDINGS}" APPEND PROPERTY COMPILE_OPTIONS
        "-ffile-prefix-map=${_compiled_dir}/=bindings/")
    if(NEMI_FLEDGE_COMPILED_BINDINGS MATCHES "[.]cpp$")
        target_compile_features(nemi_compiled_project PRIVATE cxx_std_20)
    else()
        target_compile_features(nemi_compiled_project PRIVATE c_std_11)
    endif()
    list(APPEND _rules_args --compiled-project "$<TARGET_FILE:nemi_compiled_project>")
    list(APPEND _rules_inputs nemi_compiled_project)
endif()
if(NOT _nemi_headless_kit)
    # Make also needs a changed prerequisite when switching modules, removing a
    # script or returning to the generic build with an older source timestamp.
    string(SHA256 _rules_key "${_rules_args};${_rules_inputs};${NEMI_NUMERIC_MODE}")
    file(GENERATE OUTPUT "${_work}/binding.key" CONTENT "${_rules_key}\n")
    nemi_fledge_standalone_program(nemi_headless headless headless/main program)
endif()
if(TARGET nemi_compiled_project)
    # The shipped executable owns the code. No dependency on the temporary
    # compiler-side shared library or its location survives this link.
    add_dependencies(nemi_headless nemi_compiled_binding_check)
    target_sources(nemi_headless PRIVATE "${NEMI_FLEDGE_COMPILED_BINDINGS}")
    target_compile_options(nemi_headless PRIVATE -fvisibility=hidden)
    if(NEMI_FLEDGE_COMPILED_BINDINGS MATCHES "[.]cpp$")
        target_compile_features(nemi_headless PRIVATE cxx_std_20)
        set_target_properties(nemi_headless PROPERTIES VISIBILITY_INLINES_HIDDEN ON)
    endif()
endif()
if(NEMI_FLEDGE_INTERPRETER)
    nemi_headless_link_script(nemi_headless)
endif()
# Explicit packaging only. Do not mark the kit as a build byproduct:
# another run may find an existing distribution and must never clean it.
set(_distribution_kind generic)
if(_nemi_headless_kit)
    set(_distribution_kind imported)
elseif(NEMI_NATIVE_DIR OR NEMI_FLEDGE_RULES OR NEMI_FLEDGE_RULES_MAP OR _rules_args OR _project_fledge)
    set(_distribution_kind bound)
endif()
set(_dist_arches "${_headless_arch}")
if(_headless_arch STREQUAL "universal")
    set(_dist_arches arm64 x86_64)
endif()
if(_distribution_kind STREQUAL "generic" AND NOT CMAKE_CROSSCOMPILING)
    # Advertise only the slices produced by this configuration. No local
    # compiler paths or stale directories from previous builds are needed.
    set(NEMI_HEADLESS_DISTRIBUTION_ARCHES "${_dist_arches}" CACHE INTERNAL "SDK source kit targets")
endif()
set(_dist_apps headless planet bw)
set(_dist_target "")
if(_nemi_mingw_checkout)
    # A cross kit is usable directly, but is not a native SDK producer.
    set(_dist_apps headless)
    set(_dist_target win32)
endif()
foreach(_dist_app IN LISTS _dist_apps)
    set(_dist_commands)
    foreach(cpu IN LISTS _dist_arches)
        list(APPEND _dist_commands
            COMMAND "${CMAKE_COMMAND}" -E env "FLEDGE=${_compiler}"
                "${CMAKE_COMMAND}" "-DKIND=${_distribution_kind}" "-DPYTHON=${Python3_EXECUTABLE}"
                "-DAPP=${_dist_app}" "-DTARGET_PLATFORM=${_dist_target}" "-DARCH=${cpu}" "-DMODE=${NEMI_NUMERIC_MODE}"
                "-DDESTINATION=${CMAKE_BINARY_DIR}/headless-distribution"
                -P "${CMAKE_CURRENT_LIST_DIR}/Distribution.cmake")
    endforeach()
    add_custom_target(nemi_${_dist_app}_distribution ${_dist_commands}
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" VERBATIM)
endforeach()
get_property(_guard_reload DIRECTORY PROPERTY NEMI_HEADLESS_CHECK_NO_FACTORY)
if(_guard_reload)
    # A glob change can share the timestamp of the last configuration.
    get_filename_component(_reload_dir "${_native_dir}" ABSOLUTE)
    if(_guard_reload STREQUAL "REGISTRY")
        # A Fledge-only directory must exist. The data check below verifies
        # its contents, while this guard rejects either C++ registry path.
        string(APPEND _reload_dir "/CMakeLists.txt")
    endif()
    add_custom_target(nemi_headless_reload_check
        COMMAND "${CMAKE_COMMAND}" "-DCHECK_NO_PROJECT_NATIVE=${_reload_dir}"
            "-DCHECK_EXPORTED_FACTORY=${PROJECT_SOURCE_DIR}/native/CMakeLists.txt"
            -P "${CMAKE_CURRENT_LIST_DIR}/Default.cmake" VERBATIM)
    add_dependencies(nemi_headless nemi_headless_reload_check)
endif()
get_property(_data_only DIRECTORY PROPERTY NEMI_HEADLESS_DATA_PROJECT)
get_property(_catalog_pin DIRECTORY PROPERTY NEMI_HEADLESS_CATALOG)
if(_data_only)
    # A same-timestamp edit can escape CMake's reconfigure check on
    # coarse filesystems. Do not silently build with the wrong runner.
    get_property(_installer_arg DIRECTORY PROPERTY NEMI_HEADLESS_BOUND)
    if("${_native_dir}/project_native.fdg" IN_LIST _project_fledge)
        list(APPEND _installer_arg --installer)
    endif()
    if("${_native_dir}/project_ai.fdg" IN_LIST _project_fledge)
        list(APPEND _installer_arg --ai)
    endif()
    add_custom_target(nemi_headless_data_check
        COMMAND "${Python3_EXECUTABLE}" -B -m tools.fledge.headless_data "${NEMI_CONTENT_DIR}" --check ${_installer_arg}
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" VERBATIM)
    add_dependencies(nemi_headless nemi_headless_data_check)
endif()
if(NOT _nemi_headless_kit)
    include("${CMAKE_CURRENT_LIST_DIR}/Community.cmake")
    nemi_add_community("")
endif()
if(NEMI_BUILD_TESTS AND CMAKE_CROSSCOMPILING)
    # Pass the full emulator command to the replay check. The other tests
    # run entirely on the build host.
    if(_nemi_headless_kit)
        add_test(NAME fledge_headless_kit_verify COMMAND ${_nemi_kit_verify})
        set(_mingw_input --kit "${_nemi_headless_kit}")
    else()
        set(_mingw_input --source "${NEMI_FLEDGE_SOURCE}")
    endif()
    if(EXISTS "${NEMI_TEMPLATES_DIR}/skirmish/game.json")
        add_test(NAME fledge_headless_mingw COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_mingw.py"
            ${_mingw_input} --templates "${NEMI_TEMPLATES_DIR}")
    endif()
    if(CMAKE_CROSSCOMPILING_EMULATOR AND EXISTS "${PROJECT_SOURCE_DIR}/examples/projectiles/game.json")
        add_test(NAME fledge_headless_mingw_projectiles COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_mingw.py"
            --run ${CMAKE_CROSSCOMPILING_EMULATOR} $<TARGET_FILE:nemi_headless>)
    endif()
elseif(NEMI_BUILD_TESTS)
    if(NEMI_FLEDGE_INTERPRETER)
        set(_kit_runtime_args)
        if(_nemi_headless_kit)
            set(_kit_runtime_args --interpreter-runtime "${_interpreter_root}")
        else()
            add_test(NAME fledge_module_generator COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_module_generator.py")
            add_test(NAME fledge_income_interpreter_auto COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_income_interpreter_auto.py" "${NEMI_FLEDGE_SOURCE}")
            add_test(NAME fledge_project_twins COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_project_twins.py" "${NEMI_FLEDGE_SOURCE}")
            add_test(NAME fledge_project_interpreter COMMAND "${CMAKE_COMMAND}" -E env
                "FLEDGE=${_compiler}"
                "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tests/tools/fledge_project_interpreter.py"
                $<TARGET_FILE:nemi_script>)
            add_test(NAME fledge_parity_isolation COMMAND "${CMAKE_COMMAND}" -E env
                "FLEDGE=${_compiler}"
                "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tests/tools/fledge_parity_isolation.py"
                $<TARGET_FILE:nemi_script>)
            add_test(NAME fledge_interpreter_sources COMMAND "${CMAKE_COMMAND}" -E env
                "FLEDGE=${_compiler}"
                "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tests/tools/fledge_interpreter_sources.py" "${_work}/program.c")
            add_test(NAME fledge_headless_interpreted_commands COMMAND "${CMAKE_COMMAND}" -E env
                "FLEDGE=${_compiler}"
                "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tests/tools/fledge_interpreted_commands.py"
                $<TARGET_FILE:nemi_script>)
        endif()
        if(NEMI_NUMERIC_MODE STREQUAL "deterministic" AND NOT _nemi_headless_kit)
            add_test(NAME fledge_interpreter_rules COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_interpreter_rules.py" $<TARGET_FILE:nemi_headless>)
        endif()
        set(_interpreter_cases)
        if(NEMI_NUMERIC_MODE STREQUAL "deterministic" AND _pulse_version STREQUAL "1")
            list(APPEND _interpreter_cases $<TARGET_FILE:nemi_headless> --pulse $<TARGET_FILE:nemi_headless>)
            add_test(NAME fledge_headless_interpreted_live COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_interpreted_live.py" $<TARGET_FILE:nemi_headless>)
        endif()
        add_test(NAME fledge_headless_interpreted_twins COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_interpreted_twins.py" ${_interpreter_cases}
            --library $<TARGET_FILE:nemi_script> --include "${_interpreter_root}/include")
    endif()
    if(_typed_income)
        add_test(NAME fledge_headless_typed_income COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_typed_income.py" $<TARGET_FILE:nemi_headless>
            --numeric-mode "${NEMI_NUMERIC_MODE}")
    endif()
    if(_nemi_headless_kit)
        add_test(NAME fledge_headless_kit_verify COMMAND ${_nemi_kit_verify})
        if(_catalog_pin)
            add_test(NAME fledge_headless_catalog_kit_data
                COMMAND "${Python3_EXECUTABLE}" -B -m tools.fledge.headless_data "${NEMI_CONTENT_DIR}" --check ${_installer_arg}
                WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
        endif()
    endif()
    if(_nemi_headless_kit AND _headless_arch STREQUAL "universal")
        add_test(NAME fledge_headless_universal_kit COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_kit.py" Kit.test_universal_distribution Kit.test_universal_catalog Kit.test_universal_income Kit.test_universal_typed_income
            Kit.test_universal_typed_income_missing_twin Kit.test_universal_bw_registration)
    elseif(_nemi_headless_kit AND NOT _catalog_pin AND NOT _project_fledge AND NOT NEMI_FLEDGE_RULES)
        add_test(NAME fledge_headless_kit COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_kit_auto.py" "${_nemi_headless_kit}" ${_kit_runtime_args}
            --arch "${_headless_arch}" --mode "${NEMI_NUMERIC_MODE}")
    elseif(_nemi_headless_kit AND _pulse_version)
        add_test(NAME fledge_headless_pulse_kit COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_kit_auto.py" "${_nemi_headless_kit}" ${_kit_runtime_args}
            --arch "${_headless_arch}" --mode "${NEMI_NUMERIC_MODE}" --pulse "${_pulse_version}")
    elseif(NOT _nemi_headless_kit)
        add_test(NAME fledge_headless_auto COMMAND "${CMAKE_COMMAND}"
            "-DSOURCE=${NEMI_FLEDGE_SOURCE}" "-DBUILD=${CMAKE_CURRENT_BINARY_DIR}/headless-auto-test"
            -P "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_auto.cmake")
        add_test(NAME fledge_headless_only COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_only.py" "${NEMI_FLEDGE_SOURCE}")
        if(NOT NEMI_HEADLESS_ONLY)
            add_test(NAME fledge_headless_native_dir COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_native_dir.py" "${NEMI_FLEDGE_SOURCE}")
        endif()
        if(UNIX)
            add_test(NAME fledge_compiled_selection COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_compiled_selection.py" --source "${NEMI_FLEDGE_SOURCE}")
        endif()
        add_test(NAME fledge_headless_copies COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_copies.py" "${NEMI_FLEDGE_SOURCE}")
        add_test(NAME fledge_headless_data COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_data.py" "${NEMI_FLEDGE_SOURCE}")
        if(EXISTS "${NEMI_TEMPLATES_DIR}/scripted/scripts/lib/util.lua" AND
           EXISTS "${NEMI_TEMPLATES_DIR}/boss_arena/game.json" AND
           EXISTS "${NEMI_TEMPLATES_DIR}/extraction/game.json" AND
           EXISTS "${NEMI_TEMPLATES_DIR}/perk_arena/game.json")
            add_test(NAME fledge_wizard_auto COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_wizard_auto.py"
                "${NEMI_FLEDGE_SOURCE}" "${NEMI_TEMPLATES_DIR}")
            add_test(NAME fledge_headless_catalog_auto COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_catalog_auto.py"
                "${NEMI_FLEDGE_SOURCE}" "${NEMI_TEMPLATES_DIR}")
        endif()
        add_test(NAME fledge_project_hooks_auto COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_project_hooks_auto.py" "${NEMI_FLEDGE_SOURCE}")
        add_test(NAME fledge_headless_auto_lab COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_auto_lab.py" "${NEMI_FLEDGE_SOURCE}")
    endif()
    add_test(NAME fledge_headless_speed_checks COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_speed.py")
    add_test(NAME fledge_headless_rule_sets COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_rule_sets.py")
    add_test(NAME fledge_headless_default COMMAND "${CMAKE_COMMAND}" -P
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_default.cmake")
    if(NOT NEMI_FLEDGE_RULES AND NOT _project_fledge)
        set(_demo_args)
        if(NEMI_NUMERIC_MODE STREQUAL "float")
            list(APPEND _demo_args --float)
        endif()
        add_test(NAME fledge_headless_demos COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_demos.py" $<TARGET_FILE:nemi_headless> ${_demo_args})
        add_test(NAME fledge_headless_examples COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_examples.py" $<TARGET_FILE:nemi_headless>
            --numeric-mode "${NEMI_NUMERIC_MODE}")
    endif()
    if(NOT NEMI_FLEDGE_RULES AND NOT _project_fledge AND EXISTS "${NEMI_TEMPLATES_DIR}/road_race/game.json")
        add_test(NAME fledge_headless_catalog_restore COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_catalog_restore.py"
            $<TARGET_FILE:nemi_headless> "${NEMI_TEMPLATES_DIR}" $<$<BOOL:${NEMI_FLEDGE_INTERPRETER}>:--interpreter> COMMAND_EXPAND_LISTS)
    endif()
    if(NOT NEMI_FLEDGE_RULES)
        if(_pulse_version)
            add_test(NAME fledge_headless_pulse COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_pulse.py"
                --version "${_pulse_version}" $<$<BOOL:${NEMI_FLEDGE_INTERPRETER}>:--interpreter> $<TARGET_FILE:nemi_headless> COMMAND_EXPAND_LISTS)
        elseif(_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/libraries"
               AND EXISTS "${NEMI_TEMPLATES_DIR}/skirmish/game.json")
            add_test(NAME fledge_headless_libraries COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_libraries.py"
                $<TARGET_FILE:nemi_headless> "${NEMI_TEMPLATES_DIR}/skirmish" "${NEMI_NUMERIC_MODE}")
        elseif(_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/strategy"
               AND EXISTS "${NEMI_TEMPLATES_DIR}/skirmish/game.json")
            set(_strategy_args)
            if(NEMI_NUMERIC_MODE STREQUAL "float")
                list(APPEND _strategy_args --float)
            endif()
            add_test(NAME fledge_headless_strategy COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_strategy.py"
                $<TARGET_FILE:nemi_headless> "${NEMI_TEMPLATES_DIR}/skirmish" ${_strategy_args})
        elseif(_installer_dir STREQUAL "${PROJECT_SOURCE_DIR}/games/bunker-wars/native"
           AND EXISTS "${NEMI_TEMPLATES_DIR}/shroomwars/game.json")
            set(_bw_args)
            if(NEMI_NUMERIC_MODE STREQUAL "float")
                list(APPEND _bw_args --float)
            endif()
            add_test(NAME fledge_headless_bw_finish COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_bw_finish.py"
                $<TARGET_FILE:nemi_headless> "${NEMI_TEMPLATES_DIR}" ${_bw_args})
        elseif(_planet_copy OR _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/world_processes/planet-demo/native")
            add_test(NAME fledge_headless_planet_kit COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_kit.py" Kit.test_planet_distribution)
            add_test(NAME fledge_headless_planet COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_planet.py" $<TARGET_FILE:nemi_headless>
                --numeric-mode "${NEMI_NUMERIC_MODE}")
        endif()
    endif()
    if(NEMI_NUMERIC_MODE STREQUAL "deterministic")
        add_test(NAME fledge_headless_ai_staging COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_ai_staging.py")
        if(NOT NEMI_FLEDGE_RULES AND NOT _project_fledge)
            if(NEMI_TEMPLATES_DIR)
                add_test(NAME fledge_headless_openings COMMAND "${Python3_EXECUTABLE}" -B
                    "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_openings.py"
                    $<TARGET_FILE:nemi_headless> "${NEMI_TEMPLATES_DIR}" $<$<BOOL:${NEMI_FLEDGE_INTERPRETER}>:--interpreter> COMMAND_EXPAND_LISTS)
            endif()
            if(NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/universal_ai_gather")
                add_test(NAME fledge_headless_gather COMMAND "${Python3_EXECUTABLE}" -B
                    "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_gather.py" $<TARGET_FILE:nemi_headless>)
            endif()
            add_test(NAME fledge_headless_director COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_director.py" $<TARGET_FILE:nemi_headless>)
            add_test(NAME fledge_headless_waypoints COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_director.py" $<TARGET_FILE:nemi_headless>
                --waypoints complete)
            add_test(NAME fledge_headless_bench COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_bench.py" $<TARGET_FILE:nemi_headless>)
            add_test(NAME fledge_headless_direct_rules COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_direct_rules.py" $<TARGET_FILE:nemi_headless>)
            add_test(NAME fledge_headless_builtin_lab COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless> --builtin)
            add_test(NAME fledge_headless_composed_lab COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless> --builtin --composed)
            add_test(NAME fledge_headless_mapped_lab COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless> --builtin --mapped)
        elseif(NEMI_FLEDGE_RULES STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/rules/lab_rules.fdg"
           AND EXISTS "${NEMI_CONTENT_DIR}/scripts/fire.lua")
            if(_nemi_headless_kit)
                add_test(NAME fledge_headless_binding_kit COMMAND "${Python3_EXECUTABLE}" -B
                    "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_kit_auto.py" "${_nemi_headless_kit}" ${_kit_runtime_args}
                    --arch "${_headless_arch}" --mode "${NEMI_NUMERIC_MODE}" --lab)
            endif()
            add_test(NAME fledge_headless_binding COMMAND "${Python3_EXECUTABLE}"
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_binding.py" $<TARGET_FILE:nemi_headless>)
        endif()
        if(NEMI_FLEDGE_INTERPRETER AND NOT _typed_income)
            add_test(NAME fledge_headless_income COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_interpreted_twins.py" $<TARGET_FILE:nemi_headless>)
        elseif(NOT _typed_income)
            add_test(NAME fledge_headless_income COMMAND "${Python3_EXECUTABLE}" -B
                "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_income.py" $<TARGET_FILE:nemi_headless>)
        endif()
        add_test(NAME fledge_headless_modules COMMAND "${Python3_EXECUTABLE}"
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_modules.py" $<TARGET_FILE:nemi_headless>)
    endif()
    set(_actor_content_args)
    if(NEMI_NUMERIC_MODE STREQUAL "float")
        list(APPEND _actor_content_args --float)
    endif()
    if(EXISTS "${NEMI_TEMPLATES_DIR}/skirmish/game.json" AND NOT _project_fledge AND NOT NEMI_FLEDGE_RULES)
        add_test(NAME fledge_headless_world_processes COMMAND "${Python3_EXECUTABLE}" -B
            "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_world_processes.py"
            $<TARGET_FILE:nemi_headless> "${NEMI_TEMPLATES_DIR}/skirmish" ${_actor_content_args})
    endif()
    add_test(NAME fledge_headless_actor_content COMMAND "${Python3_EXECUTABLE}" -B
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_actor_content.py"
        $<TARGET_FILE:nemi_headless> ${_actor_content_args})
    add_test(NAME fledge_headless_cli COMMAND "${Python3_EXECUTABLE}"
        "${PROJECT_SOURCE_DIR}/tests/tools/fledge_headless_test.py" $<TARGET_FILE:nemi_headless>
        --numeric-mode "${NEMI_NUMERIC_MODE}" --target-arch "${_headless_arch}")
endif()
