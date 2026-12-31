include("${CMAKE_CURRENT_LIST_DIR}/Runtime.cmake")
set(NEMI_FLEDGE_HEADLESS_KIT "" CACHE PATH "Trusted headless source kit created by tools/fledge/headless_kit.py")

# native/Build.cmake loads the project registry after headless selection.
# Only the version 1 LivePatch factory maps to the built-in resource_goal
# owner. A different ENTRY (including createTypedIncomeModule) needs C++.
function(nemi_headless_income_factory result directory)
    set(${result} OFF PARENT_SCOPE)
    if(IS_SYMLINK "${directory}" OR EXISTS "${directory}/project_native.fdg"
       OR EXISTS "${directory}/project_ai.fdg")
        return()
    endif()
    foreach(input CMakeLists.txt Income.cpp)
        if(NOT EXISTS "${directory}/${input}" OR IS_DIRECTORY "${directory}/${input}"
           OR IS_SYMLINK "${directory}/${input}")
            return()
        endif()
    endforeach()
    file(READ "${directory}/CMakeLists.txt" declaration)
    string(STRIP "${declaration}" declaration)
    if(NOT declaration STREQUAL "nemi_native_module(ID income VERSION 1 ENTRY createIncomeModule SOURCES Income.cpp)")
        return()
    endif()
    file(READ "${directory}/Income.cpp" source)
    string(REPLACE "\r\n" "\n" source "${source}")
    string(SHA256 fingerprint "${source}")
    if(fingerprint STREQUAL "59d557a75b31aec5fb5e5e72d128bad660a04438bd925db744c6879aa1ec3572")
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

# The build must also detect a replacement that preserved file timestamps.
if(CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
    nemi_headless_income_factory(valid "${CMAKE_CURRENT_LIST_DIR}/../../../examples/native/income")
    if(NOT valid)
        message(FATAL_ERROR "Income factory changed since kit selection")
    endif()
    return()
endif()

# Only switch standard builds. A project can provide its own C++
# factories and Lua sources, neither of which the standalone compiler reads.
function(nemi_headless_default result)
    # Optional second result identifies the specific built-in factory.
    if(ARGC GREATER 1)
        set(${ARGV1} OFF PARENT_SCOPE)
    endif()
    set(${result} OFF PARENT_SCOPE)
    # TemplatesDir.h can fall back to a custom, compiled-in directory
    # without --project. Standalone binaries never embed local paths.
    # Both hosts probe ./templates before any compiled fallback. An empty
    # fallback cannot match, and probing the same relative folder twice
    # cannot select a different project. Do not resolve against the build
    # directory: the executable may run from a different working directory.
    if(NOT NEMI_PORTABLE_PATHS AND DEFINED _nemi_templates_default
       AND NOT NEMI_TEMPLATES_DIR STREQUAL _nemi_templates_default
       AND NOT NEMI_TEMPLATES_DIR STREQUAL ""
       AND NOT NEMI_TEMPLATES_DIR MATCHES "^([.]/)?templates/?$")
        return()
    endif()
    # Same-architecture save and resume checks cover both numeric modes.
    if(NOT (NEMI_NUMERIC_MODE STREQUAL "deterministic" OR NEMI_NUMERIC_MODE STREQUAL "float"))
        return()
    endif()
    set(templates skirmish fps_training fps_arena fps_tactical fps_survival racing voxel_sandbox
        ambersands borderrush boss_arena clanlands extraction flagsectors fourages
        frostcrown hearthhaul holdtheline ironfront km2d laneclash lastcolony
        metaltide mushrooms perk_arena planets road_race scripted showcase
        shroomwars spellbunkers sporelanes starfall tiles2d topdown_arena
        underlord wildfire)
    get_filename_component(name "${NEMI_CONTENT_DIR}" NAME)
    # Match the exact checked-in source and content pairs. A same-named
    # project elsewhere may supply unrelated native factories.
    set(genres action-rpg city-builder colony idle moba survival survivors tower-defense)
    set(labs universal_ai universal_ai_director universal_ai_gather mechanics520)
    set(demos campaign-encounter fog-memory order-upgrade selection-targeting)
    set(data_projects)
    foreach(example genres/rts/turn-based projectiles world/picture-stones world/streamed meta/forwardtest)
        list(APPEND data_projects "${PROJECT_SOURCE_DIR}/examples/${example}")
    endforeach()
    set(supported OFF)
    if(((name IN_LIST genres AND NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/examples/genres/rts/${name}")
        OR (name IN_LIST demos AND NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/demos/${name}")
        OR (name IN_LIST labs AND NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/${name}"))
       AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND EXISTS "${_native_dir}/CMakeLists.txt"
       AND NOT EXISTS "${_native_dir}/project_ai.fdg"
       AND NOT EXISTS "${_native_dir}/project_native.fdg")
        set(supported ON)
    elseif(NEMI_CONTENT_DIR IN_LIST data_projects
           AND NOT NEMI_NATIVE_DIR
           AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native" AND NOT EXISTS "${_native_dir}")
        # These examples use only data. Reconsider if a native project appears.
        set(supported ON)
    elseif(EXISTS "${_native_dir}/CMakeLists.txt"
           AND EXISTS "${_native_dir}/project_native.fdg"
           AND NOT EXISTS "${_native_dir}/project_ai.fdg"
           AND ((NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/pulse"
                 AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native")
                # main.cpp leaves SimConfig.singleAuthorityPhysics false in every mode.
                # A linked physics library does not grant that permission. Keep the
                # ordinary project_native installer and its rejection of forest physics.
                OR (NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/world_processes/planet-demo"
                    AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native")
                OR (NOT NEMI_TEMPLATES_DIR STREQUAL "" AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/skirmish"
                    AND _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/strategy"
                    AND NEMI_NATIVE_DIR STREQUAL _native_dir)))
        set(supported ON)
    elseif(NOT NEMI_TEMPLATES_DIR STREQUAL "" AND name IN_LIST templates
           AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/${name}")
        if(NOT NEMI_NATIVE_DIR AND NOT EXISTS "${_native_dir}/CMakeLists.txt")
            set(supported ON)
        elseif(name STREQUAL "skirmish" AND NEMI_NATIVE_DIR STREQUAL _native_dir
               AND _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/income"
               AND NOT IS_SYMLINK "${_native_dir}")
            file(GLOB replacements CONFIGURE_DEPENDS "${_native_dir}/project_native.fdg" "${_native_dir}/project_ai.fdg")
            if(NOT replacements)
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                    "${_native_dir}/CMakeLists.txt" "${_native_dir}/Income.cpp")
                nemi_headless_income_factory(supported "${_native_dir}")
                if(ARGC GREATER 1 AND supported)
                    set(${ARGV1} ON PARENT_SCOPE)
                endif()
            endif()
        elseif(name STREQUAL "shroomwars"
               AND _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/games/bunker-wars/native"
               AND NEMI_NATIVE_DIR STREQUAL _native_dir
               AND EXISTS "${_native_dir}/project_native.fdg"
               AND EXISTS "${_native_dir}/project_ai.fdg")
            set(supported ON)
        endif()
    endif()
    # A user project can supply its own Fledge installer if all its simulation
    # documents are self-contained. Track every map, not only the first.
    if(NOT supported AND NOT CMAKE_SCRIPT_MODE_FILE AND Python3_EXECUTABLE
       AND (NEMI_FLEDGE_SOURCE OR _kit_candidate) AND (NOT NEMI_FLEDGE_RULES_MAP OR NEMI_FLEDGE_RULES)
       AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND (NOT NEMI_NATIVE_DIR OR (NEMI_NATIVE_DIR STREQUAL _native_dir
            AND NOT EXISTS "${_native_dir}/CMakeLists.txt"
            AND (EXISTS "${_native_dir}/project_native.fdg" OR EXISTS "${_native_dir}/project_ai.fdg")))
       AND IS_ABSOLUTE "${NEMI_CONTENT_DIR}" AND EXISTS "${NEMI_CONTENT_DIR}/game.json")
        file(GLOB native_inputs CONFIGURE_DEPENDS "${_native_dir}" "${_native_dir}/*")
        file(GLOB extensions CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts")
        file(GLOB actor_pack CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/content.rpak")
        set(binding)
        file(GLOB script_dirs CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts/*")
        if(NOT NEMI_FLEDGE_RULES AND script_dirs STREQUAL "${NEMI_CONTENT_DIR}/scripts/view")
            # Validate every view and map again at build time.
            set(binding --view-only)
        elseif(extensions AND NOT NEMI_FLEDGE_RULES)
            set(binding --bound --catalog)
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                "${PROJECT_SOURCE_DIR}/tools/fledge/headless_lab.py"
                "${PROJECT_SOURCE_DIR}/engine/fledge/game/headless_rules.fdg")
        elseif(NEMI_FLEDGE_RULES AND IS_ABSOLUTE "${NEMI_FLEDGE_RULES}"
           AND EXISTS "${NEMI_FLEDGE_RULES}" AND "${NEMI_FLEDGE_RULES}" MATCHES "[.](fdg|json)$"
           AND NOT IS_DIRECTORY "${NEMI_FLEDGE_RULES}")
            set(binding --bound)
            if("${NEMI_FLEDGE_RULES}" MATCHES "[.]json$")
                file(SHA256 "${NEMI_FLEDGE_RULES}" index_hash)
                list(APPEND binding "--index=${NEMI_FLEDGE_RULES}" "--index-hash=${index_hash}")
            endif()
            if(NEMI_FLEDGE_RULES_MAP)
                list(APPEND binding "--rules-map=${NEMI_FLEDGE_RULES_MAP}")
            endif()
        endif()
        if(binding OR (NOT NEMI_FLEDGE_RULES AND NOT extensions))
            execute_process(COMMAND "${Python3_EXECUTABLE}" -B -m tools.fledge.headless_data "${NEMI_CONTENT_DIR}" ${binding}
                WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" RESULT_VARIABLE status
                OUTPUT_VARIABLE inputs OUTPUT_STRIP_TRAILING_WHITESPACE TIMEOUT 15 ERROR_QUIET)
            if(status STREQUAL "0" AND inputs)
                set_property(DIRECTORY PROPERTY NEMI_HEADLESS_DATA_PROJECT TRUE)
                set_property(DIRECTORY PROPERTY NEMI_HEADLESS_BOUND "${binding}")
                list(TRANSFORM inputs PREPEND "${NEMI_CONTENT_DIR}/")
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${inputs}
                    "${PROJECT_SOURCE_DIR}/tools/fledge/headless_data.py"
                    "${PROJECT_SOURCE_DIR}/tools/fledge/build_battle.py"
                    "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py")
                set(supported ON)
            endif()
        endif()
    endif()
    list(LENGTH CMAKE_OSX_ARCHITECTURES arch_count)
    if(NEMI_DESKTOP AND (NEMI_FLEDGE_SOURCE OR _kit_candidate) AND NOT CMAKE_CROSSCOMPILING AND NOT MSVC
       AND CMAKE_C_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$" AND arch_count LESS 2
       AND NOT NEMI_NATIVE_HOT_RELOAD AND supported)
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

# Source distributions may ship a generic kit with the engine. Trust the
# same source tree as this CMake file, never the game or a user cache.
# The separate pin binds the manifest during subsequent incremental builds.
function(nemi_distribution_kit result pin)
    if(NEMI_FLEDGE_SOURCE OR NOT "$ENV{NEMI_FLEDGE_SOURCE}" STREQUAL "" OR NOT "$ENV{FLEDGE}" STREQUAL ""
       OR NEMI_FLEDGE_RULES OR NEMI_FLEDGE_RULES_MAP
       OR NOT NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$" OR CMAKE_CROSSCOMPILING OR MSVC)
        return()
    endif()
    if(APPLE)
        list(LENGTH CMAKE_OSX_ARCHITECTURES count)
        if(count GREATER 1)
            return()
        endif()
        set(platform darwin)
    elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        set(platform linux)
    elseif(WIN32)
        set(platform win32)
    else()
        return()
    endif()
    nemi_fledge_target_arch(arch)
    if(NOT arch MATCHES "^(arm64|x86_64)$")
        return()
    endif()
    set(root "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/distribution")
    set(kit "${root}/${platform}-${arch}-${NEMI_NUMERIC_MODE}")
    if(IS_SYMLINK "${root}" OR IS_SYMLINK "${kit}" OR IS_SYMLINK "${kit}.sha256"
       OR NOT IS_DIRECTORY "${kit}" OR NOT EXISTS "${kit}.sha256" OR IS_DIRECTORY "${kit}.sha256")
        return()
    endif()
    file(SIZE "${kit}.sha256" bytes)
    if(bytes LESS 64 OR bytes GREATER 66)
        return()
    endif()
    file(READ "${kit}.sha256" sha)
    string(STRIP "${sha}" sha)
    string(LENGTH "${sha}" length)
    if(length EQUAL 64 AND sha MATCHES "^[0-9a-f]+$")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${kit}.sha256")
        set(${result} "${kit}" PARENT_SCOPE)
        set(${pin} "${sha}" PARENT_SCOPE)
    endif()
endfunction()

# Never pass a source kit as a compiler checkout to other targets.
function(nemi_headless_kit result)
    set(${result} "" PARENT_SCOPE)
    if(NOT Python3_EXECUTABLE OR CMAKE_SCRIPT_MODE_FILE
       OR (NEMI_FLEDGE_RULES_MAP AND NOT NEMI_FLEDGE_RULES) OR NEMI_NATIVE_HOT_RELOAD
       OR NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL)
        return()
    endif()
    set(kit "${NEMI_FLEDGE_HEADLESS_KIT}")
    set(pin "")
    if(NOT kit)
        nemi_distribution_kit(kit pin)
        if(NOT kit)
            return()
        endif()
    endif()
    set(installers)
    if(_native_dir)
        file(GLOB installers CONFIGURE_DEPENDS "${_native_dir}/project_native.fdg" "${_native_dir}/project_ai.fdg")
    endif()
    if(pin AND installers)
        return()
    endif()
    set(_kit_candidate ON)
    nemi_headless_default(eligible income)
    if(NOT eligible OR (NEMI_NATIVE_DIR AND NOT installers AND NOT income))
        return()
    endif()
    nemi_fledge_target_arch(arch)
    get_filename_component(kit "${kit}" ABSOLUTE)
    set(verify "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/fledge/headless_kit.py"
        verify "${kit}" --arch "${arch}" --mode "${NEMI_NUMERIC_MODE}")
    if(pin)
        list(APPEND verify --manifest-sha256 "${pin}")
    endif()
    if(installers)
        list(APPEND verify --native-dir "${_native_dir}")
        if(_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/pulse/native" AND NEMI_TEST_PULSE_V2)
            list(APPEND verify --pulse-v2)
        endif()
    endif()
    if(NEMI_FLEDGE_RULES)
        if(NOT IS_ABSOLUTE "${NEMI_FLEDGE_RULES}" OR NOT IS_ABSOLUTE "${NEMI_CONTENT_DIR}")
            return()
        endif()
        list(APPEND verify --rules "${NEMI_FLEDGE_RULES}" --rules-project "${NEMI_CONTENT_DIR}")
        if(NEMI_FLEDGE_RULES_MAP)
            list(APPEND verify "--rules-map=${NEMI_FLEDGE_RULES_MAP}")
        endif()
    endif()
    execute_process(COMMAND ${verify} RESULT_VARIABLE status TIMEOUT 90 OUTPUT_QUIET)
    if(status STREQUAL "0")
        if(income)
            add_custom_target(nemi_headless_income_check
                COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}" VERBATIM)
            # Program.cmake creates this target after selection.
            cmake_language(DEFER CALL add_dependencies nemi_headless_kit_check nemi_headless_income_check)
        endif()
        set(${result} "${kit}" PARENT_SCOPE)
        set(_nemi_kit_verify "${verify}" PARENT_SCOPE)
    endif()
endfunction()

# Cache the user's choice, never the project-dependent result. Existing
# boolean caches remain explicit overrides, including older OFF builds.
# Optional second output is a verified checkout for the independent
# Gather host when only the game requires a native runner.
function(nemi_select_headless result)
    set(_nemi_headless_kit "" PARENT_SCOPE)
    if(ARGC GREATER 1)
        set(${ARGV1} "" PARENT_SCOPE)
    endif()
    if(NOT DEFINED NEMI_FLEDGE_HEADLESS)
        set(NEMI_FLEDGE_HEADLESS AUTO CACHE STRING "Standalone Fledge headless (AUTO, ON or OFF)")
        set_property(CACHE NEMI_FLEDGE_HEADLESS PROPERTY STRINGS AUTO ON OFF)
    endif()
    set(${result} OFF PARENT_SCOPE)
    string(TOUPPER "${NEMI_FLEDGE_HEADLESS}" mode)
    if(mode MATCHES "^(OFF|FALSE|NO|0)$")
        return()
    elseif(NOT mode MATCHES "^(AUTO|ON|TRUE|YES|1)$")
        message(FATAL_ERROR "NEMI_FLEDGE_HEADLESS must be AUTO, ON or OFF")
    endif()
    # Only the native content reader enforces the protected-build policy.
    if(NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL)
        if(mode STREQUAL "AUTO")
            return()
        endif()
        message(FATAL_ERROR "Protected content requires native headless")
    endif()
    nemi_pinned_checkout(checkout)
    if(NOT checkout)
        nemi_headless_kit(kit)
        if(kit)
            set(_nemi_headless_kit "${kit}" PARENT_SCOPE)
            set(_nemi_kit_verify "${_nemi_kit_verify}" PARENT_SCOPE)
            set(${result} ON PARENT_SCOPE)
            return()
        endif()
        if(mode STREQUAL "AUTO")
            message(STATUS "Incomplete or mismatched Fledge checkout, using native headless")
            return()
        endif()
        file(STRINGS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../../../engine/fledge/generated/VERSION" pin LIMIT_COUNT 1)
        message(FATAL_ERROR "Set NEMI_FLEDGE_SOURCE to the complete source checkout with release compiler ${pin}")
    endif()
    set(NEMI_FLEDGE_SOURCE "${checkout}")
    if(mode STREQUAL "AUTO")
        nemi_headless_default(eligible)
        if(NOT eligible)
            if(ARGC GREATER 1 AND APPLE AND NEMI_DESKTOP AND NOT CMAKE_CROSSCOMPILING
               AND NOT MSVC AND CMAKE_C_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$"
               AND NOT NEMI_NATIVE_HOT_RELOAD AND NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$")
                list(LENGTH CMAKE_OSX_ARCHITECTURES arch_count)
                if(arch_count LESS 2)
                    set(${ARGV1} "${checkout}" PARENT_SCOPE)
                endif()
            endif()
            return()
        endif()
    endif()
    set(NEMI_FLEDGE_SOURCE "${checkout}" PARENT_SCOPE)
    set(${result} ON PARENT_SCOPE)
endfunction()

# All standalone tools use the same release compiler and native codecs.
function(nemi_pinned_checkout result)
    set(${result} "" PARENT_SCOPE)
    if(NOT NEMI_FLEDGE_SOURCE AND DEFINED ENV{NEMI_FLEDGE_SOURCE})
        set(NEMI_FLEDGE_SOURCE "$ENV{NEMI_FLEDGE_SOURCE}")
    endif()
    # The port setup exports the release executable, not the checkout.
    # Only use an explicit absolute path, never a program found on PATH.
    if(NOT NEMI_FLEDGE_SOURCE AND IS_ABSOLUTE "$ENV{FLEDGE}" AND EXISTS "$ENV{FLEDGE}")
        file(REAL_PATH "$ENV{FLEDGE}" executable)
        get_filename_component(release_dir "${executable}" DIRECTORY)
        get_filename_component(checkout "${release_dir}/../.." ABSOLUTE)
        if(executable STREQUAL "${checkout}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}")
            set(NEMI_FLEDGE_SOURCE "${checkout}")
        endif()
    endif()
    set(compiler "${NEMI_FLEDGE_SOURCE}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}")
    file(STRINGS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../../../engine/fledge/generated/VERSION" pin LIMIT_COUNT 1)
    if(NEMI_FLEDGE_SOURCE AND EXISTS "${compiler}" AND IS_DIRECTORY "${NEMI_FLEDGE_SOURCE}/vendor")
        execute_process(COMMAND "${compiler}" --version TIMEOUT 10 RESULT_VARIABLE status
            OUTPUT_VARIABLE version OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        if(status STREQUAL "0" AND version STREQUAL pin)
            set(ready ON)
            foreach(lib jpeg png stb deflate)
                if(NOT EXISTS "${NEMI_FLEDGE_SOURCE}/std/lib/${lib}.c")
                    set(ready OFF)
                endif()
            endforeach()
            if(ready)
                set(${result} "${NEMI_FLEDGE_SOURCE}" PARENT_SCOPE)
                return()
            endif()
        endif()
    endif()
endfunction()

# ActorRunner.h installs the project's content reader. Only main.cpp uses it.
function(nemi_link_headless_actor standalone)
    if(NOT standalone)
        target_link_libraries(nemi_headless PRIVATE nemi_actor nemi_content_reader)
    endif()
endfunction()
