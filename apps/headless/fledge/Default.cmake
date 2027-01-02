include("${CMAKE_CURRENT_LIST_DIR}/Runtime.cmake")
set(NEMI_FLEDGE_HEADLESS_KIT "" CACHE PATH "Trusted headless source kit created by tools/fledge/headless_kit.py")

set(NEMI_FLEDGE_INTERPRETER_RUNTIME "" CACHE PATH "Local Fledge headers and static library for an explicit interpreter kit")

# Income twins and project scripts share the same VM and rule readers.
function(nemi_headless_script_dependencies engine)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${engine}/rule_perks.fdg" "${engine}/game/rule_heroes.fdg"
        "${engine}/game/rule_fields.fdg" "${engine}/game/lua_tokens.fdg"
        "${engine}/game/twin_map.fdg" "${engine}/game/twin_tick.fdg"
        "${engine}/game/twin_format.fdg" "${engine}/game/twin_fields.fdg"
        "${engine}/game/twin_encounters.fdg" "${engine}/game/twin_raid.fdg"
        "${engine}/game/twin_progression.fdg" "${engine}/game/twin_syntax.fdg"
        "${engine}/game/twin_sandbox.fdg" "${engine}/game/twin_career.fdg"
        "${engine}/game/twin_commerce.fdg" "${engine}/game/twin_units.fdg"
        "${engine}/game/twin_prompts.fdg" "${engine}/game/twin_services.fdg"
        "${engine}/game/twin_grid.fdg" "${engine}/game/rule_grid.fdg"
        "${engine}/game/twin_spatial.fdg")
endfunction()

# Read a small regular factory input. An empty result fails admission.
function(nemi_headless_factory_input result path)
    set(${result} "" PARENT_SCOPE)
    if(IS_SYMLINK "${path}" OR IS_DIRECTORY "${path}" OR NOT EXISTS "${path}")
        return()
    endif()
    file(SIZE "${path}" bytes)
    if(bytes LESS 1 OR bytes GREATER 65536)
        return()
    endif()
    file(READ "${path}" text)
    string(REPLACE "\r\n" "\n" text "${text}")
    # Accept LF or CRLF checkouts. Reject unread bytes after an embedded NUL.
    file(SHA256 "${path}" raw)
    string(SHA256 digest "${text}")
    if(NOT raw STREQUAL digest)
        string(REPLACE "\n" "\r\n" windows "${text}")
        string(SHA256 alternate "${windows}")
        if(NOT raw STREQUAL alternate)
            return()
        endif()
    endif()
    set(${result} "${text}" PARENT_SCOPE)
endfunction()

# native/Build.cmake loads the project registry after headless selection.
# Only the version 1 LivePatch factory maps to the built-in resource_goal
# owner. A different ENTRY (including createTypedIncomeModule) needs C++.
function(nemi_headless_income_factory result directory)
    set(${result} OFF PARENT_SCOPE)
    if(IS_SYMLINK "${directory}" OR EXISTS "${directory}/project_native.fdg"
       OR EXISTS "${directory}/project_ai.fdg")
        return()
    endif()
    nemi_headless_factory_input(declaration "${directory}/CMakeLists.txt")
    string(STRIP "${declaration}" declaration)
    if(NOT declaration STREQUAL "nemi_native_module(ID income VERSION 1 ENTRY createIncomeModule SOURCES Income.cpp)")
        return()
    endif()
    nemi_headless_factory_input(source "${directory}/Income.cpp")
    string(SHA256 fingerprint "${source}")
    if(fingerprint STREQUAL "59d557a75b31aec5fb5e5e72d128bad660a04438bd925db744c6879aa1ec3572")
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

# Pin the entire native
# directory, including registration, source names and potential local headers.
# Refresh a pin only after comparing the C++ behavior with project_modules.
function(nemi_headless_sample_factory result directory)
    set(${result} OFF PARENT_SCOPE)
    get_filename_component(root "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../../.." ABSOLUTE)
    set(expected "")
    set(samples
        "games/bunker-wars:da3d0791c452a50588c74f1e857da6281dfda17a9e35b68e00b62506d33cbe67:14"
        "games/voxel-sandbox:1a366c0fd90103533809533b3870f845432624c618da1c86443cc36ce3f4b7fd:11"
        "demos/campaign-encounter:ca532e2380fc33d2101f2cada1548658da5caae1582919675ba1654c97a83f9b"
        "demos/fog-memory:527347b5d6537a4d3f135ce2f12ca681f519c61ce95f8d543fd8b6d79b7e701a"
        "demos/order-upgrade:80297e2f0649a2ae677dddc437698f128b1111ef7af9a53ac6f2d6f3c29de8ce"
        "demos/selection-targeting:2fed9774bca79073e77e5b27457d80137864e73081477d60938cd3db003b084c"
        "examples/genres/rts/action-rpg:ab71c1066bb91f1a0a9099ad6ce433c392428e6c4c0d028329b23865ca535a97"
        "examples/genres/rts/city-builder:d5c0949f9c8efeb6ba71803ca2619a2471309b1b5b08d9206b4575768f4abc79"
        "examples/genres/rts/colony:19c4ee9f490a965bb71aed53ff16b9f310cc23c785961dcac29971a1a0c6f3e1"
        "examples/genres/rts/idle:cd1f4b1bfa9b6a5458ce31f01e65ccfc42b9d61930c13824f8f9168ccfef3b19"
        "examples/genres/rts/moba:b1e97c077cca7fcc7bfd8648db2116e8d0a3eea4c8eae114083fd823c912cedb"
        "examples/genres/rts/survival:bec141efbdd940fc1c6d0fb18dd4839aad3eabaa4a18b51b4f1b2d8b5708fe1b"
        "examples/genres/rts/survivors:6f81484885138fd6822c75708ec756d5a3ba32352666e020b472b3d79dcfd958"
        "examples/genres/rts/tower-defense:3214380cd0e32810ac61318e14b6e61f8244d2d7e0565ca5a581cca3c985807d"
        "examples/native/world_processes/planet-demo:3c1c1a7a38b3d90b1bc9e8dd4f5a4920920b410030651d924e9ab8a6381b9fef:5"
        "examples/native/mechanics520:055e236dc9a97bd46692d94569b6226e97f7ab5dd40b82a47ac3bd6dbf1df1c9:2"
        "examples/native/universal_ai:818928b8c513657fb8edab4d36c1147474367807b5ebf602d164209efff0c0fd:7"
        "examples/native/universal_ai_director:81e09de17e9436890dbba3a99093b2de5868a0bb0174cea2a13c295657b85d68:3"
        "examples/native/universal_ai_gather:ab7fb88d712c4d176ba8e69c519c66377726cd0a02c3b3bb180c8b4206b05fc8:13"
    )
    set(expected_count 2)
    set(world_processes_pin "41c3ad6c3f900e00166655eaba4a26e2197206296ca3e1df3bcc7372ac7d0795")
    set(strategy_pin "20e4315b31b432f6910044c2a3ba3356b1f31096d020f9b49052bfb03394cd62")
    set(libraries_pin "ae1068ac7d2e55fcaefe8a31052214f5c6cefd35ac8d91032b1d90a07667332f")
    set(copy_counts 2 3 7 16) # world_processes, Income with optional twin, strategy and libraries
    foreach(entry IN LISTS samples)
        string(REPLACE ":" ";" pair "${entry}")
        list(GET pair 0 project)
        list(LENGTH pair fields)
        if(fields EQUAL 3)
            list(GET pair 2 size)
            list(APPEND copy_counts "${size}")
        endif()
        if(project STREQUAL "examples/native/world_processes/planet-demo")
            list(GET pair 1 planet_pin)
        endif()
        if(directory STREQUAL "${root}/${project}/native")
            list(GET pair 1 expected)
            if(fields EQUAL 3)
                set(expected_count "${size}")
            endif()
            break()
        endif()
    endforeach()
    if(directory STREQUAL "${root}/examples/native/world_processes")
        set(expected "${world_processes_pin}")
    elseif(directory STREQUAL "${root}/examples/native/strategy")
        set(expected_count 7)
        set(expected "${strategy_pin}")
    elseif(directory STREQUAL "${root}/examples/native/libraries")
        set(expected_count 16)
        set(expected "${libraries_pin}")
    endif()
    # A copied project can reuse only a complete factory with a unique
    # built-in ID. Never match by the directory basename or ID alone.
    if(expected)
        set(${result} changed PARENT_SCOPE)
    elseif(NOT EXISTS "${directory}/CMakeLists.txt"
           OR EXISTS "${directory}/project_ai.fdg" OR IS_SYMLINK "${directory}")
        return()
    endif()
    file(REAL_PATH "${directory}" real)
    if(NOT real STREQUAL directory)
        return()
    endif()
    file(GLOB files RELATIVE "${directory}" "${directory}/*")
    if(directory STREQUAL "${root}/games/bunker-wars/native")
        if(IS_SYMLINK "${directory}/bw-ai" OR NOT IS_DIRECTORY "${directory}/bw-ai")
            return()
        endif()
        file(GLOB controller RELATIVE "${directory}" "${directory}/bw-ai/*")
        list(REMOVE_ITEM files bw-ai)
        list(APPEND files ${controller})
        list(SORT files)
    elseif(files STREQUAL "CMakeLists.txt")
        # Documented project registration in bw-ai/CMakeLists.txt. Never
        # execute a project CMake file to discover the chosen controller.
        nemi_headless_factory_input(entry "${directory}/CMakeLists.txt")
        string(STRIP "${entry}" entry)
        if(entry STREQUAL [=[add_subdirectory("${NEMI_NATIVE_ENGINE_ROOT}/games/bunker-wars/native/bw-ai" bw-ai)]=])
            nemi_headless_sample_factory(bw "${root}/games/bunker-wars/native")
            if(bw STREQUAL "ON")
                set(${result} copy_bw_ai PARENT_SCOPE)
            endif()
        endif()
        return()
    elseif(directory STREQUAL "${root}/examples/native/world_processes")
        # A separate project lives under planet-demo. Neither its factory
        # nor the authoring examples are inputs to the flat module.
        list(REMOVE_ITEM files README.md authoring-examples.json evolve-forest-demo.json planet-demo)
    elseif(directory STREQUAL "${root}/games/voxel-sandbox/native")
        # This host has a nested view directory. Include it in the pin and
        # reject directory links instead of traversing outside the checkout.
        if(IS_SYMLINK "${directory}/view" OR NOT IS_DIRECTORY "${directory}/view")
            return()
        endif()
        file(GLOB views RELATIVE "${directory}" "${directory}/view/*")
        list(REMOVE_ITEM files view)
        list(APPEND files ${views})
    endif()
    # The compiled Income tick needs no interpreter. Pin both local layouts
    # so AUTO can offer the Fledge twin even when the legacy Lua file remains.
    set(fledge_income OFF)
    if(NOT expected
       AND (files STREQUAL "CMakeLists.txt;Income.cpp;income.twin.fdg"
            OR files STREQUAL "CMakeLists.txt;Income.cpp;income.twin.fdg;income.twin.lua"))
        set(fledge_income ON)
    endif()
    list(LENGTH files count)
    list(FIND copy_counts "${count}" copy_count_index)
    if((expected AND NOT count EQUAL expected_count) OR (NOT expected AND NOT fledge_income AND copy_count_index EQUAL -1))
        return()
    endif()
    set(inputs "")
    foreach(name IN LISTS files)
        if(NOT expected AND NOT name MATCHES "^[a-zA-Z0-9_.-]+$")
            return()
        endif()
        set(path "${directory}/${name}")
        nemi_headless_factory_input(text "${path}")
        if(text STREQUAL "")
            return()
        endif()
        if(name STREQUAL "CMakeLists.txt")
            set(declaration "${text}")
        endif()
        string(SHA256 digest "${text}")
        string(APPEND inputs "${name}:${digest}\n")
    endforeach()
    string(SHA256 actual "${inputs}")
    if(fledge_income)
        # Pin the complete source list, including the registration and
        # the optional original Lua twin. Keep the two guard IDs distinct.
        if(actual STREQUAL "6eec6176e556bacdfd4e439be76e92b892aa6000b2fb53efdb6b33a85e3a7555")
            set(${result} copy_income_fledge PARENT_SCOPE)
        elseif(actual STREQUAL "76d02bda34bca36737551a3eed8dff781bcfad28b4f13e7ffd002011177676f7")
            set(${result} copy_income_fledge_lua PARENT_SCOPE)
        endif()
        return()
    endif()
    if(expected)
        if(NOT actual STREQUAL expected)
            return()
        endif()
        # A detached registry needs the verified module ID for the data
        # check as well as a matching fingerprint.
        if(ARGC LESS 3 OR NOT ARGV2 STREQUAL "AS_COPY")
            set(${result} ON PARENT_SCOPE)
            return()
        endif()
    endif()
    # The complete native directory includes the project installer. For
    # these two exact copies only, use the matching built-in registration.
    if(EXISTS "${directory}/project_native.fdg")
        if(count EQUAL 5 AND actual STREQUAL planet_pin)
            # Same module ID as the flat factory, but a different installer.
            set(${result} copy_planet_demo PARENT_SCOPE)
        elseif(count EQUAL 7 AND actual STREQUAL strategy_pin)
            set(${result} copy_strategy_demo PARENT_SCOPE)
        elseif(count EQUAL 16 AND actual STREQUAL libraries_pin)
            set(${result} copy_library_demo PARENT_SCOPE)
        endif()
        return()
    endif()
    # The ordinary module documents a two-file copy. The planetary project
    # uses the same ID with a different factory and its own physics host.
    if(count EQUAL 2 AND actual STREQUAL world_processes_pin)
        set(${result} copy_world_processes PARENT_SCOPE)
        return()
    endif()
    # Typed v1 uses the same wire fields but owns a pinned ECS resource.
    # Pin the complete static factory with and without the shipped Lua file.
    if(actual STREQUAL "6c2543621e28b8ffb4b47144d4730d75c4aa29e56d32ba67aa025cfa5b91a612"
       OR actual STREQUAL "62fd8785b9c8367d58be0a449bd6f91a3fce30578e258a48d2df220f88bb7302")
        set(${result} copy_typed_income PARENT_SCOPE)
        return()
    endif()
    # Income lives outside a project's native/ directory in the engine.
    # Pin both complete project copies independently of the skirmish override.
    if(actual STREQUAL "a6fa31dc45ca4a39eabfdffef420bfef832e78f6b70bbaebddb1555413645139"
       OR actual STREQUAL "dff23784717ec1bf39e92263485f7bc0b7bd9a1d74cbb20815d7c0f029281635")
        set(${result} copy_income PARENT_SCOPE)
        return()
    endif()
    # A project may edit the Lua tick while keeping the exact C++ Income
    # registration. Validate only the Lua data, never execute a project file.
    if(files STREQUAL "CMakeLists.txt;Income.cpp;income.twin.lua")
        nemi_headless_income_factory(income "${directory}")
        if(NOT income)
            return()
        endif()
        set(twin "${directory}/income.twin.lua")
        file(SHA256 "${twin}" raw)
        if(CMAKE_SCRIPT_MODE_FILE)
            # The build compares this identity with the accepted one.
            set(${result} "copy_income_${raw}" PARENT_SCOPE)
            return()
        endif()
        set(engine "${root}/engine/fledge")
        if(_kit_candidate)
            # A catalog hint only selects a candidate. The existing kit
            # verifier checks its entire manifest before enabling this host.
            if(raw STREQUAL _kit_catalog_digest AND NOT NEMI_FLEDGE_RULES)
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                    "${twin}" "${engine}/tools/income_catalog.fdg")
                set(${result} "copy_income_${raw}" PARENT_SCOPE)
            endif()
            return()
        endif()
        if(NOT NEMI_FLEDGE_SOURCE OR NEMI_FLEDGE_RULES)
            return()
        endif()
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
            "${twin}" "${engine}/tools/income_catalog.fdg")
        nemi_headless_script_dependencies("${engine}")
        set(features)
        if(NEMI_NUMERIC_MODE STREQUAL "float")
            list(APPEND features --feature float)
        endif()
        execute_process(COMMAND "${NEMI_FLEDGE_SOURCE}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}"
            run --interpret ${features} tools/income_catalog.fdg "${twin}"
            WORKING_DIRECTORY "${engine}" RESULT_VARIABLE status TIMEOUT 60
            OUTPUT_VARIABLE accepted OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        if(status STREQUAL "0" AND accepted STREQUAL raw)
            set(${result} "copy_income_${raw}" PARENT_SCOPE)
        endif()
        return()
    endif()
    foreach(entry IN LISTS samples)
        string(REPLACE ":" ";" pair "${entry}")
        list(GET pair 1 pin)
        if(actual STREQUAL pin)
            if(declaration MATCHES "nemi_native_module[(]ID ([a-z0-9_]+) VERSION 1 ENTRY ")
                set(${result} "copy_${CMAKE_MATCH_1}" PARENT_SCOPE)
            endif()
            return()
        endif()
    endforeach()
endfunction()

# Pulse keeps its state version and factory name when the tick multiplier
# changes. Read the selected source without executing the registration.
function(nemi_headless_pulse_factory result root version)
    set(${result} OFF PARENT_SCOPE)
    set(dir "${root}/tests/fledge/pulse/native")
    set(golden "${root}/tests/livepatch/generated")
    if(version STREQUAL "pulse2")
        set(source "${golden}/v2/PulseModule.cpp")
        set(pin dc97c44171134f8f0a6a2d9bd230380c1e23df88cdb1df5c9bde32fa87f2e2da)
    elseif(version STREQUAL "pulse1")
        set(source "${golden}/PulseModule.cpp")
        set(pin 85f8957bd2592cca866e42c913ff0c9b6149ff930a31ea42d65cf4a8200efda1)
    else()
        return()
    endif()
    if(NOT CMAKE_SCRIPT_MODE_FILE)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
            "${dir}/CMakeLists.txt" "${dir}/project_native.fdg" "${source}")
        file(GLOB replacements CONFIGURE_DEPENDS "${dir}/project_ai.fdg")
    endif()
    if(EXISTS "${dir}/project_ai.fdg" OR IS_SYMLINK "${dir}/project_ai.fdg")
        return()
    endif()
    foreach(file IN ITEMS "${dir}/CMakeLists.txt" "${dir}/project_native.fdg" "${source}")
        file(REAL_PATH "${file}" actual)
        if(NOT actual STREQUAL file)
            return()
        endif()
        nemi_headless_factory_input(content "${file}")
        string(SHA256 hash "${content}")
        if(file STREQUAL source)
            if(NOT hash STREQUAL pin)
                return()
            endif()
        elseif(file STREQUAL "${dir}/CMakeLists.txt")
            if(NOT hash STREQUAL "4c7165ff29aa89ba502057906584d6337e6884608285b31e126bf702f9e8c423")
                return()
            endif()
        elseif(NOT hash STREQUAL "68599097fd556708d84861cdec18be96a51a49f38db13cca232610588de53d37")
            return()
        endif()
    endforeach()
    set(${result} ON PARENT_SCOPE)
endfunction()

# The build must also detect a replacement that preserved file timestamps.
if(CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
    if(DEFINED CHECK_NO_PROJECT_NATIVE)
        foreach(input IN ITEMS "${CHECK_NO_PROJECT_NATIVE}" "${CHECK_EXPORTED_FACTORY}")
            if(EXISTS "${input}" OR IS_SYMLINK "${input}")
                message(FATAL_ERROR "Native inputs appeared after headless selection. Reconfigure the project.")
            endif()
        endforeach()
    elseif(DEFINED CHECK_PULSE)
        nemi_headless_pulse_factory(valid "${PULSE_ROOT}" "${CHECK_PULSE}")
        if(NOT valid)
            message(FATAL_ERROR "Pulse factory changed since headless selection")
        endif()
    elseif(DEFINED SAMPLE_NATIVE)
        if(EXPECT_FACTORY MATCHES "^copy_")
            nemi_headless_sample_factory(valid "${SAMPLE_NATIVE}" AS_COPY)
        else()
            nemi_headless_sample_factory(valid "${SAMPLE_NATIVE}")
        endif()
        if(NOT DEFINED EXPECT_FACTORY)
            set(EXPECT_FACTORY ON)
        endif()
        if(NOT valid STREQUAL EXPECT_FACTORY)
            message(FATAL_ERROR "Sample factory changed since headless selection")
        endif()
    else()
        nemi_headless_income_factory(valid "${CMAKE_CURRENT_LIST_DIR}/../../../examples/native/income")
        if(NOT valid)
            message(FATAL_ERROR "Income factory changed since kit selection")
        endif()
    endif()
    return()
endif()

function(nemi_headless_factory_guard factory)
    set(options)
    if(factory STREQUAL "copy_typed_income")
        set_property(DIRECTORY PROPERTY NEMI_HEADLESS_TYPED_INCOME TRUE)
    endif()
    if(factory STREQUAL "copy_bw_ai")
        set_property(DIRECTORY PROPERTY NEMI_HEADLESS_BW_REGISTRATION TRUE)
    endif()
    if(factory STREQUAL "copy_planet_demo")
        set_property(DIRECTORY PROPERTY NEMI_HEADLESS_PLANET_COPY TRUE)
    endif()
    if(factory MATCHES "^copy_(library_demo|strategy_demo)$")
        set_property(DIRECTORY PROPERTY NEMI_HEADLESS_BUILTIN_COPY TRUE)
    endif()
    if(factory MATCHES "^copy_")
        set(options "-DSAMPLE_NATIVE=${_native_dir}" "-DEXPECT_FACTORY=${factory}")
    elseif(factory MATCHES "^pulse[12]$")
        set(options "-DCHECK_PULSE=${factory}" "-DPULSE_ROOT=${PROJECT_SOURCE_DIR}")
    elseif(factory STREQUAL "sample")
        set(options "-DSAMPLE_NATIVE=${_native_dir}")
    endif()
    add_custom_target(nemi_headless_factory_check
        COMMAND "${CMAKE_COMMAND}" ${options} -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}" VERBATIM)
    # Program.cmake creates these targets after selection.
    if(_kit_candidate)
        cmake_language(DEFER CALL add_dependencies nemi_headless_kit_check nemi_headless_factory_check)
    else()
        cmake_language(DEFER CALL add_dependencies nemi_headless nemi_headless_factory_check)
    endif()
endfunction()

# Only switch standard builds. A project can provide its own C++
# factories and Lua sources, neither of which the standalone compiler reads.
function(nemi_headless_default result)
    # Optional second result identifies the specific built-in factory.
    if(ARGC GREATER 1)
        set(${ARGV1} OFF PARENT_SCOPE)
    endif()
    set(${result} OFF PARENT_SCOPE)
    # Only the desktop client loads the shared module. Build.cmake still
    # builds it for the client. A standalone runner needs either a pinned
    # static equivalent or a build-time check that no registry appeared.
    set(factory OFF)
    if(NEMI_NATIVE_HOT_RELOAD)
        if(CMAKE_SCRIPT_MODE_FILE OR NEMI_HEADLESS_ONLY OR NOT TARGET nemi_native_hot
           OR NOT _native_dir OR NEMI_PLUGIN_SOURCES OR NEMI_PLUGIN_FRAMEWORKS)
            return()
        endif()
        # Directory.cmake also looks beside the engine for exported builds.
        # Watch creation and removal even when a template skips data checks.
        file(GLOB native_reload_inputs CONFIGURE_DEPENDS
            "${_native_dir}" "${PROJECT_SOURCE_DIR}/native/CMakeLists.txt")
        if(IS_SYMLINK "${_native_dir}" OR EXISTS "${PROJECT_SOURCE_DIR}/native/CMakeLists.txt"
           OR IS_SYMLINK "${PROJECT_SOURCE_DIR}/native/CMakeLists.txt")
            return()
        endif()
    endif()
    # TemplatesDir.h can fall back to a custom, compiled-in directory
    # without --project. Standalone binaries never embed local paths.
    # Both hosts probe ./templates before any compiled fallback. An empty
    # fallback cannot match, and probing the same relative folder twice
    # cannot select a different project. Do not resolve against the build
    # directory: the executable may run from a different working directory.
    # TemplatePackages.cmake omits that definition in a C-only build.
    if(NOT NEMI_HEADLESS_ONLY AND NOT NEMI_PORTABLE_PATHS AND DEFINED _nemi_templates_default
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
    set(data_projects)
    foreach(example genres/rts/turn-based projectiles world/picture-stones world/streamed meta/forwardtest)
        list(APPEND data_projects "${PROJECT_SOURCE_DIR}/examples/${example}")
    endforeach()
    set(supported OFF)
    set(sample OFF)
    set(verified_registry OFF)
    if(_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/games/voxel-sandbox/native")
        # The built-in host is an engine subdirectory, not a project installer.
        if(NEMI_GAME_WITH_VOXEL_SYSTEMS AND NEMI_NATIVE_DIR STREQUAL _native_dir
           AND NOT NEMI_TEMPLATES_DIR STREQUAL ""
           AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/voxel_sandbox"
           AND NOT NEMI_FLEDGE_RULES AND NOT NEMI_FLEDGE_RULES_MAP)
            nemi_headless_sample_factory(sample "${_native_dir}")
        endif()
    elseif(_native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
           AND (NOT NEMI_NATIVE_DIR OR NEMI_NATIVE_DIR STREQUAL _native_dir))
        nemi_headless_sample_factory(sample "${_native_dir}")
    elseif(NOT NEMI_TEMPLATES_DIR STREQUAL "" AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/skirmish"
           AND (_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/libraries"
                OR _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/strategy"
                OR _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/world_processes")
           AND NEMI_NATIVE_DIR STREQUAL _native_dir)
        nemi_headless_sample_factory(sample "${_native_dir}")
    endif()
    # Only a catalog-bound kit can contain these project owners. The
    # offline verifier checks the registration and installer bytes.
    if(sample MATCHES "^copy_(typed_income|bw_ai)$" AND (NEMI_FLEDGE_RULES OR (_kit_candidate AND NOT _kit_catalog_digest)))
        return()
    endif()
    if(sample STREQUAL "changed")
        message(WARNING "Sample factory inputs changed. AUTO requires native headless.")
        return()
    elseif(sample STREQUAL "ON")
        set(supported ON)
        set(factory sample)
    elseif(NEMI_CONTENT_DIR IN_LIST data_projects
           AND NOT NEMI_NATIVE_DIR
           AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native" AND NOT EXISTS "${_native_dir}")
        # These examples use only data. Reconsider if a native project appears.
        set(supported ON)
    elseif(NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/tests/fledge/pulse"
           AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native")
        set(factory pulse1)
        if(NEMI_TEST_PULSE_V2)
            set(factory pulse2)
        endif()
        nemi_headless_pulse_factory(supported "${PROJECT_SOURCE_DIR}" "${factory}")
        if(NOT supported)
            return()
        endif()
    # A template with scripts needs the same check as an arbitrary project
    # before it can run on the Fledge interpreter.
    elseif(NOT _auto_interpreter AND NOT (NEMI_FLEDGE_INTERPRETER AND EXISTS "${NEMI_CONTENT_DIR}/scripts")
           AND NOT NEMI_TEMPLATES_DIR STREQUAL "" AND name IN_LIST templates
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
                if(supported)
                    set(factory income)
                endif()
            endif()
        elseif(name STREQUAL "shroomwars"
               AND _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/games/bunker-wars/native"
               AND NEMI_NATIVE_DIR STREQUAL _native_dir
               AND EXISTS "${_native_dir}/project_native.fdg"
               AND EXISTS "${_native_dir}/project_ai.fdg")
            nemi_headless_sample_factory(supported "${_native_dir}")
            if(supported STREQUAL "ON")
                set(factory sample)
            else()
                set(supported OFF)
            endif()
        endif()
    endif()
    # Directory.cmake permits an explicit registry outside the project.
    # Treat a pinned registration like a copied module, never as authority
    # to skip validation of unrelated game data. Twin lookup stays local.
    set(detached OFF)
    if(NOT supported AND NOT CMAKE_SCRIPT_MODE_FILE AND IS_ABSOLUTE "${NEMI_NATIVE_DIR}"
       AND NEMI_NATIVE_DIR STREQUAL _native_dir AND NOT _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND NOT NEMI_FLEDGE_RULES AND NOT NEMI_FLEDGE_RULES_MAP
       AND NOT EXISTS "${NEMI_CONTENT_DIR}/native" AND NOT IS_SYMLINK "${NEMI_CONTENT_DIR}/native"
       AND EXISTS "${_native_dir}/CMakeLists.txt")
        nemi_headless_sample_factory(candidate "${_native_dir}" AS_COPY)
        # The data checker admits only generic registrations. A typed
        # installer, a controller or an edited twin needs its own binding.
        # Only the pinned Fledge-only Income copy can use the detached
        # registration. Leave catalog and mixed-language variants local.
        if(candidate STREQUAL "copy_income_fledge"
           OR (candidate MATCHES "^copy_[a-z0-9_]+$" AND NOT candidate MATCHES "^copy_(typed_income|income_.+|planet_demo|bw_ai)$"))
            set(sample "${candidate}")
            set(detached ON)
        endif()
    endif()
    # A script-only Income project uses the built-in registration. Its
    # explicit directory still has to appear in the validated inventory.
    set(explicit_income OFF)
    if(NEMI_NATIVE_DIR AND NEMI_NATIVE_DIR STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND NEMI_FLEDGE_INTERPRETER AND NOT sample
       AND NOT EXISTS "${_native_dir}/project_native.fdg" AND NOT EXISTS "${_native_dir}/project_ai.fdg"
       AND (EXISTS "${_native_dir}/income.twin.fdg" OR EXISTS "${_native_dir}/income/income.twin.fdg"))
        set(explicit_income ON)
    endif()
    # A user project can supply its own Fledge installer if all its simulation
    # documents are self-contained. Track every map, not only the first.
    if(NOT supported AND NOT CMAKE_SCRIPT_MODE_FILE AND Python3_EXECUTABLE
       AND (NEMI_FLEDGE_SOURCE OR _kit_candidate) AND (NOT NEMI_FLEDGE_RULES_MAP OR NEMI_FLEDGE_RULES)
       AND (detached OR _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native")
       AND (NOT NEMI_NATIVE_DIR OR sample MATCHES "^copy_" OR (NEMI_NATIVE_DIR STREQUAL _native_dir
            AND NOT EXISTS "${_native_dir}/CMakeLists.txt"
            AND (explicit_income OR EXISTS "${_native_dir}/project_native.fdg" OR EXISTS "${_native_dir}/project_ai.fdg")))
       AND IS_ABSOLUTE "${NEMI_CONTENT_DIR}" AND EXISTS "${NEMI_CONTENT_DIR}/game.json")
        file(GLOB native_inputs CONFIGURE_DEPENDS "${_native_dir}" "${_native_dir}/*")
        # A compiled installer may keep its checked twin as source even
        # when this executable deliberately omits the interpreter.
        set(check_twins "${NEMI_FLEDGE_INTERPRETER}")
        set(generated_twins OFF)
        if(NOT check_twins AND NOT sample AND NOT _kit_candidate
           AND EXISTS "${_native_dir}/project_native.fdg")
            if(NOT "${NEMI_FLEDGE_COMPILED_BINDINGS}" STREQUAL "")
                set(check_twins ON)
            else()
                # Only a compiler-backed project with extra native inputs
                # needs the generator's complete signed layout check.
                set(generated_twins "${native_inputs}")
                list(REMOVE_ITEM generated_twins "${_native_dir}" "${_native_dir}/project_native.fdg"
                    "${_native_dir}/project_ai.fdg")
            endif()
        endif()
        if((check_twins OR generated_twins) AND NOT sample AND NOT IS_SYMLINK "${_native_dir}")
            # A new or removed nested twin changes eligibility even when
            # its module directory and every top-level entry stay in place.
            foreach(entry IN LISTS native_inputs)
                if(NOT entry STREQUAL _native_dir AND IS_DIRECTORY "${entry}" AND NOT IS_SYMLINK "${entry}")
                    file(GLOB module_inputs CONFIGURE_DEPENDS "${entry}/*")
                endif()
            endforeach()
        endif()
        file(GLOB extensions CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts")
        file(GLOB actor_pack CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/content.rpak")
        set(binding)
        set(check_timeout 15)
        file(GLOB script_dirs CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/scripts/*")
        if(NOT NEMI_FLEDGE_RULES AND script_dirs STREQUAL "${NEMI_CONTENT_DIR}/scripts/view")
            # Validate every view and map again at build time.
            set(binding --view-only)
        elseif(extensions AND NOT NEMI_FLEDGE_RULES)
            set(binding --bound --catalog)
            # Only a verified project kit may supply a prevalidated binding.
            if(_kit_candidate AND _kit_catalog_digest)
                list(APPEND binding "--kit-catalog-digest=${_kit_catalog_digest}")
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                    "${PROJECT_SOURCE_DIR}/engine/fledge/tools/wizard_catalog.fdg")
            elseif(NOT _kit_candidate AND NEMI_FLEDGE_SOURCE)
                set(check_timeout 75)
                list(APPEND binding "--wizard-compiler=${NEMI_FLEDGE_SOURCE}/target/release/fledge${CMAKE_EXECUTABLE_SUFFIX}"
                    "--wizard-work=${CMAKE_CURRENT_BINARY_DIR}")
                if(NEMI_NUMERIC_MODE STREQUAL "float")
                    list(APPEND binding --wizard-float)
                endif()
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                    "${PROJECT_SOURCE_DIR}/engine/fledge/tools/wizard_catalog.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/required_files.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_hooks.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_calls.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_guards.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_inputs.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_events.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_log.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_tables.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/project_state.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/direct_rules.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/wizard_binding.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/wizard_data.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/wizard_bonus.fdg"
                    "${PROJECT_SOURCE_DIR}/engine/fledge/game/wizard_tutorial.fdg")
                nemi_headless_script_dependencies("${PROJECT_SOURCE_DIR}/engine/fledge")
            endif()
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
        if(sample STREQUAL "copy_typed_income" OR sample MATCHES "^copy_income_([a-f0-9]+|fledge(_lua)?)$")
            list(APPEND binding --sample=income)
        elseif(NOT NEMI_FLEDGE_RULES AND sample MATCHES "^copy_(.+)$")
            # Bind all rule fragments to this one registered module.
            list(APPEND binding "--sample=${CMAKE_MATCH_1}")
        endif()
        if(detached)
            file(GLOB local_registry CONFIGURE_DEPENDS "${NEMI_CONTENT_DIR}/native")
            list(APPEND binding --external-sample)
        endif()
        if(binding OR (NOT NEMI_FLEDGE_RULES AND NOT extensions))
            # Keep the same interpreter policy in the build-time --check.
            # It must never make an otherwise invalid rules binding eligible.
            if(check_twins)
                list(APPEND binding --interpreter)
            elseif(generated_twins)
                list(APPEND binding --generated-twins)
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
                    "${PROJECT_SOURCE_DIR}/tools/agent_bridge/native_module.py"
                    "${PROJECT_SOURCE_DIR}/tools/agent_bridge/fledge_module.py")
            endif()
            execute_process(COMMAND "${Python3_EXECUTABLE}" -B -m tools.fledge.headless_data "${NEMI_CONTENT_DIR}" ${binding}
                WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}" RESULT_VARIABLE status
                OUTPUT_VARIABLE inputs OUTPUT_STRIP_TRAILING_WHITESPACE TIMEOUT ${check_timeout} ERROR_QUIET)
            if(status STREQUAL "0" AND inputs)
                if(inputs MATCHES "^wizard:([a-f0-9]+);")
                    list(APPEND binding "--wizard-digest=${CMAKE_MATCH_1}")
                    list(REMOVE_AT inputs 0)
                endif()
                if(sample MATCHES "^copy_")
                    set(factory "${sample}")
                endif()
                if(explicit_income)
                    if(NOT "native/income.twin.fdg" IN_LIST inputs AND NOT "native/income/income.twin.fdg" IN_LIST inputs)
                        return()
                    endif()
                    list(APPEND binding --require-income-twin)
                endif()
                # Only a complete data check can authorize a local Fledge
                # registry. Twin paths come from the validated inventory.
                if(NEMI_NATIVE_HOT_RELOAD AND NOT sample AND NOT detached
                   AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
                   AND (NOT NEMI_NATIVE_DIR OR NEMI_NATIVE_DIR STREQUAL _native_dir)
                   AND NOT (name IN_LIST templates AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/${name}")
                   AND IS_DIRECTORY "${_native_dir}" AND NOT IS_SYMLINK "${NEMI_CONTENT_DIR}"
                   AND NOT EXISTS "${_native_dir}/CMakeLists.txt" AND NOT IS_SYMLINK "${_native_dir}/CMakeLists.txt"
                   AND (EXISTS "${_native_dir}/project_native.fdg" OR EXISTS "${_native_dir}/project_ai.fdg"
                        OR (NEMI_FLEDGE_INTERPRETER AND inputs MATCHES "(^|;)native/[^;]+[.]twin[.]fdg(;|$)")))
                    set(verified_registry ON)
                endif()
                set_property(DIRECTORY PROPERTY NEMI_HEADLESS_DATA_PROJECT TRUE)
                set_property(DIRECTORY PROPERTY NEMI_HEADLESS_BOUND "${binding}")
                if(_kit_candidate AND _kit_catalog_digest)
                    set_property(DIRECTORY PROPERTY NEMI_HEADLESS_CATALOG "${_kit_catalog_digest}")
                endif()
                list(TRANSFORM inputs PREPEND "${NEMI_CONTENT_DIR}/")
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${inputs}
                    "${PROJECT_SOURCE_DIR}/tools/fledge/headless_data.py"
                    "${PROJECT_SOURCE_DIR}/tools/fledge/build_battle.py"
                    "${PROJECT_SOURCE_DIR}/tools/pkg/asset_packs.py")
                set(supported ON)
            endif()
        endif()
    endif()
    nemi_fledge_arch_supported(arch_supported)
    if(NEMI_DESKTOP AND (NEMI_FLEDGE_SOURCE OR _kit_candidate) AND NOT MSVC
       AND (NOT CMAKE_CROSSCOMPILING OR _nemi_mingw_checkout OR (_kit_candidate AND MINGW AND WIN32 AND NEMI_FLEDGE_HEADLESS_KIT))
       AND CMAKE_C_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$" AND arch_supported
       AND supported)
        if(NEMI_NATIVE_HOT_RELOAD AND NOT factory)
            if(verified_registry)
                set_property(DIRECTORY PROPERTY NEMI_HEADLESS_CHECK_NO_FACTORY REGISTRY)
            elseif(NEMI_NATIVE_DIR OR native_reload_inputs OR EXISTS "${_native_dir}")
                return()
            else()
                set_property(DIRECTORY PROPERTY NEMI_HEADLESS_CHECK_NO_FACTORY TRUE)
            endif()
        endif()
        if(ARGC GREATER 1)
            set(${ARGV1} "${factory}" PARENT_SCOPE)
        endif()
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

# The planet and flat factories register the same ID with different gravity.
# The ordinary planet installer never grants singleAuthorityPhysics, even
# when the native build links physics. Never infer this variant from an ID.
function(nemi_planet_distribution suffix)
    set(${suffix} "" PARENT_SCOPE)
    if(NOT _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       OR (NEMI_NATIVE_DIR AND NOT NEMI_NATIVE_DIR STREQUAL _native_dir))
        return()
    endif()
    if(NEMI_CONTENT_DIR STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/world_processes/planet-demo")
        set(${suffix} "-planet" PARENT_SCOPE)
    elseif(EXISTS "${_native_dir}/project_native.fdg" AND EXISTS "${_native_dir}/PlanetDemoModule.h")
        nemi_headless_sample_factory(candidate "${_native_dir}")
        if(candidate STREQUAL "copy_planet_demo")
            set(${suffix} "-planet" PARENT_SCOPE)
        endif()
    endif()
endfunction()

# Only Shroom Wars with the explicit engine factory can use the BW
# distribution. A copied bw-ai declaration still needs a catalog-bound kit.
function(nemi_headless_distribution_suffix result)
    if(_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/games/bunker-wars/native"
       AND NEMI_NATIVE_DIR STREQUAL _native_dir AND NOT NEMI_TEMPLATES_DIR STREQUAL ""
       AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/shroomwars")
        set(${result} "-bw" PARENT_SCOPE)
    else()
        nemi_planet_distribution(selected)
        set(${result} "${selected}" PARENT_SCOPE)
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
    set(kit "${root}/${platform}-${arch}-${NEMI_NUMERIC_MODE}${ARGV2}")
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

# Only these Skirmish factories share their complete installer with generic
# headless. The sample check pins every source including the project installer.
function(nemi_generic_skirmish result factory installers)
    set(${result} OFF PARENT_SCOPE)
    if((factory MATCHES "^copy_(library_demo|strategy_demo)$"
        OR (factory STREQUAL "sample"
            AND (_native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/libraries"
                 OR _native_dir STREQUAL "${PROJECT_SOURCE_DIR}/examples/native/strategy")))
       AND installers STREQUAL "${_native_dir}/project_native.fdg" AND NOT NEMI_FLEDGE_RULES AND NOT NEMI_FLEDGE_RULES_MAP)
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()

# This hint selects the data checker. The kit verifier still checks the
# full manifest, compiler and source pins, project inputs and payload.
function(nemi_headless_catalog_pin result kit)
    set(${result} "" PARENT_SCOPE)
    set(path "${kit}/manifest.json")
    if(NOT EXISTS "${path}" OR IS_SYMLINK "${path}" OR IS_DIRECTORY "${path}")
        return()
    endif()
    file(READ "${path}" manifest)
    string(JSON digest ERROR_VARIABLE problem GET "${manifest}" catalog)
    string(LENGTH "${digest}" size)
    if(NOT problem AND size EQUAL 64 AND digest MATCHES "^[0-9a-f]+$")
        set(${result} "${digest}" PARENT_SCOPE)
    endif()
endfunction()

# Never pass a source kit as a compiler checkout to other targets.
function(nemi_headless_kit result)
    set(${result} "" PARENT_SCOPE)
    if(NOT Python3_EXECUTABLE OR CMAKE_SCRIPT_MODE_FILE
       OR (NEMI_FLEDGE_RULES_MAP AND NOT NEMI_FLEDGE_RULES)
       OR NEMI_PROTECTED_KEY OR NEMI_PROTECT_CONTENT OR NEMI_PROTECT_SERVER_URL)
        return()
    endif()
    list(LENGTH CMAKE_OSX_ARCHITECTURES count)
    if(NEMI_FLEDGE_INTERPRETER AND (NOT NEMI_FLEDGE_HEADLESS_KIT OR NOT NEMI_FLEDGE_INTERPRETER_RUNTIME
       OR NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux)$" OR CMAKE_CROSSCOMPILING OR count GREATER 1))
        return()
    endif()
    if(APPLE AND count GREATER 1)
        include("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/UniversalKit.cmake")
        nemi_universal_kit(pair)
        set(${result} "${pair}" PARENT_SCOPE)
        set(_nemi_kit_verify "${_nemi_kit_verify}" PARENT_SCOPE)
        return()
    endif()
    set(suffix "")
    set(kit "${NEMI_FLEDGE_HEADLESS_KIT}")
    set(pin "")
    if(NOT kit)
        nemi_headless_distribution_suffix(suffix)
        nemi_distribution_kit(kit pin "${suffix}")
        if(NOT kit)
            return()
        endif()
    endif()
    set(installers)
    if(_native_dir)
        file(GLOB installers CONFIGURE_DEPENDS "${_native_dir}/project_native.fdg" "${_native_dir}/project_ai.fdg")
    endif()
    get_filename_component(kit "${kit}" ABSOLUTE)
    nemi_headless_catalog_pin(_kit_catalog_digest "${kit}")
    if(suffix STREQUAL "-bw" AND _kit_catalog_digest)
        return()
    endif()
    set(_kit_candidate ON)
    nemi_headless_default(eligible factory)
    nemi_generic_skirmish(builtin "${factory}" "${installers}")
    get_property(checked_args DIRECTORY PROPERTY NEMI_HEADLESS_BOUND)
    if(NOT eligible OR (pin AND installers AND NOT builtin AND NOT suffix)
       OR (NEMI_NATIVE_DIR AND NOT installers AND NOT factory AND NOT "--require-income-twin" IN_LIST checked_args))
        return()
    endif()
    nemi_fledge_target_arch(arch)
    set(verify "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/fledge/headless_kit.py"
        verify "${kit}" --arch "${arch}" --mode "${NEMI_NUMERIC_MODE}")
    if(CMAKE_CROSSCOMPILING)
        # The host Python platform does not identify the target executable.
        # Only a verified generic Windows kit can cross this boundary.
        if(NOT MINGW OR NOT WIN32 OR NOT NEMI_FLEDGE_HEADLESS_KIT OR NOT arch STREQUAL "x86_64"
           OR NOT NEMI_NUMERIC_MODE STREQUAL "deterministic" OR _kit_catalog_digest
           OR (installers AND NOT (builtin AND factory STREQUAL "sample"))
           OR NEMI_FLEDGE_RULES OR NEMI_FLEDGE_INTERPRETER)
            return()
        endif()
        list(APPEND verify --target-platform win32)
    endif()
    if(_kit_catalog_digest)
        get_property(selected_catalog DIRECTORY PROPERTY NEMI_HEADLESS_CATALOG)
        if(NOT selected_catalog STREQUAL _kit_catalog_digest OR NEMI_FLEDGE_RULES)
            return()
        endif()
        list(APPEND verify --catalog-project "${NEMI_CONTENT_DIR}")
        # A rebuilt kit must not silently replace the configured one.
        if(NOT pin)
            file(SHA256 "${kit}/manifest.json" pin)
        endif()
    endif()
    if(NEMI_FLEDGE_INTERPRETER)
        if(_kit_catalog_digest OR NOT EXISTS "${kit}/manifest.json"
           OR IS_DIRECTORY "${kit}/manifest.json" OR IS_SYMLINK "${kit}/manifest.json")
            return()
        endif()
        # Pin the complete manifest, including both runtime hashes. Keep
        # explicit generic kits eligible for the builtin factory probe.
        file(SHA256 "${kit}/manifest.json" interpreter_pin)
        list(APPEND verify --interpreter-runtime "${NEMI_FLEDGE_INTERPRETER_RUNTIME}"
            --manifest-sha256 "${interpreter_pin}")
    elseif(pin)
        list(APPEND verify --manifest-sha256 "${pin}")
    endif()
    set(verified OFF)
    if(builtin AND NOT pin AND NOT factory MATCHES "^copy_")
        # Explicit kits may be bound to this installer. Only omit the
        # binding if the complete unbound inventory matches current sources.
        execute_process(COMMAND ${verify} RESULT_VARIABLE generic TIMEOUT 90 OUTPUT_QUIET ERROR_QUIET)
        if(generic STREQUAL "0")
            set(verified ON)
        elseif(CMAKE_CROSSCOMPILING)
            return()
        else()
            set(builtin OFF)
        endif()
    endif()
    if(installers AND NOT builtin)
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
    if(NOT verified)
        execute_process(COMMAND ${verify} RESULT_VARIABLE status TIMEOUT 90 OUTPUT_QUIET)
        if(NOT status STREQUAL "0")
            return()
        endif()
    endif()
    if(factory)
        nemi_headless_factory_guard("${factory}")
    endif()
    set(${result} "${kit}" PARENT_SCOPE)
    set(_nemi_kit_verify "${verify}" PARENT_SCOPE)
endfunction()

# A filename only requests the interpreter. A project with a C++ registry
# also needs a verified Income factory. Normal data and build-time checks
# still validate the module IDs and the complete native directory.
function(nemi_headless_local_twins result runtime)
    set(${result} OFF PARENT_SCOPE)
    if(CMAKE_SCRIPT_MODE_FILE OR CMAKE_CROSSCOMPILING OR NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux)$"
       OR NOT runtime OR NOT IS_ABSOLUTE "${NEMI_CONTENT_DIR}"
       OR NOT _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native" OR IS_SYMLINK "${_native_dir}"
       OR NOT "${NEMI_FLEDGE_SCRIPT_BINDINGS}" STREQUAL "")
        return()
    endif()
    list(LENGTH CMAKE_OSX_ARCHITECTURES slices)
    if(slices GREATER 1)
        return()
    endif()
    nemi_fledge_target_arch(arch)
    if(NOT arch MATCHES "^(arm64|x86_64)$")
        return()
    endif()
    file(GLOB registry CONFIGURE_DEPENDS "${_native_dir}/CMakeLists.txt")
    if(IS_SYMLINK "${_native_dir}/CMakeLists.txt")
        return()
    endif()
    file(GLOB entries CONFIGURE_DEPENDS "${_native_dir}/*")
    if(registry)
        if((NEMI_NATIVE_DIR AND NOT NEMI_NATIVE_DIR STREQUAL _native_dir)
           OR NOT "${_native_dir}/income.twin.fdg" IN_LIST entries)
            return()
        endif()
        nemi_headless_sample_factory(candidate "${_native_dir}")
        if(NOT candidate MATCHES "^copy_income_fledge(_lua)?$")
            return()
        endif()
    endif()
    foreach(entry IN LISTS entries)
        if(IS_SYMLINK "${entry}")
            continue()
        endif()
        if(IS_DIRECTORY "${entry}")
            file(GLOB twins LIST_DIRECTORIES false CONFIGURE_DEPENDS "${entry}/*.twin.fdg")
            if(NOT twins)
                continue()
            endif()
        elseif(NOT entry MATCHES "[.]twin[.]fdg$")
            continue()
        endif()
        file(GLOB inputs LIST_DIRECTORIES false CONFIGURE_DEPENDS
            "${runtime}/include/fledge.h" "${runtime}/target/release/libfledge.a")
        list(LENGTH inputs count)
        if(count EQUAL 2)
            if(APPLE)
                # A translated CMake can target a different architecture
                # from the pinned compiler and its static runtime.
                execute_process(COMMAND lipo -verify_arch "${arch}" "${runtime}/target/release/libfledge.a"
                    RESULT_VARIABLE matches TIMEOUT 10 OUTPUT_QUIET ERROR_QUIET)
                if(NOT matches STREQUAL "0")
                    return()
                endif()
            endif()
            set(${result} ON PARENT_SCOPE)
        endif()
        return()
    endforeach()
endfunction()

# Cache the user's choice, never the project-dependent result. Existing
# boolean caches remain explicit overrides, including older OFF builds.
# Optional second output is a verified checkout for the independent
# Gather host when only the game requires a native runner.
function(nemi_select_headless result)
    set(_nemi_headless_kit "" PARENT_SCOPE)
    set(_nemi_mingw_checkout OFF)
    set(_nemi_mingw_checkout OFF PARENT_SCOPE)
    if(ARGC GREATER 1)
        set(${ARGV1} "" PARENT_SCOPE)
    endif()
    if(NOT DEFINED NEMI_FLEDGE_HEADLESS)
        set(NEMI_FLEDGE_HEADLESS AUTO CACHE STRING "Standalone Fledge headless (AUTO, ON or OFF)")
        set_property(CACHE NEMI_FLEDGE_HEADLESS PROPERTY STRINGS AUTO ON OFF)
    endif()
    set(${result} OFF PARENT_SCOPE)
    string(TOUPPER "${NEMI_FLEDGE_HEADLESS}" mode)
    if(NOT "${NEMI_FLEDGE_COMPILED_BINDINGS}" STREQUAL "" AND
       (NOT "${NEMI_FLEDGE_HEADLESS_KIT}" STREQUAL "" OR NEMI_FLEDGE_INTERPRETER_RUNTIME))
        message(FATAL_ERROR "NEMI_FLEDGE_COMPILED_BINDINGS requires compilation from source, not a kit")
    endif()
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
    if(NEMI_FLEDGE_INTERPRETER_RUNTIME)
        # An explicit offline runtime must never pick up an ambient compiler.
        if(NOT NEMI_FLEDGE_HEADLESS_KIT
           OR NOT IS_ABSOLUTE "${NEMI_FLEDGE_INTERPRETER_RUNTIME}"
           OR "${NEMI_FLEDGE_INTERPRETER_RUNTIME}" MATCHES "[;\r\n]|[$]<"
           OR "${NEMI_FLEDGE_HEADLESS_KIT}" MATCHES "[;\r\n]|[$]<")
            return()
        endif()
        set(checkout "")
    elseif(CMAKE_CROSSCOMPILING)
        # An explicit kit owns its target even when a host compiler is available.
        # Do not let an ambient host installation change a cross build.
        set(checkout "")
        if(MINGW AND WIN32 AND NOT NEMI_FLEDGE_HEADLESS_KIT AND IS_ABSOLUTE "${NEMI_FLEDGE_SOURCE}"
           AND NEMI_NUMERIC_MODE STREQUAL "deterministic" AND NOT NEMI_FLEDGE_INTERPRETER
           AND NOT NEMI_FLEDGE_RULES AND NOT NEMI_FLEDGE_RULES_MAP AND NOT NEMI_NATIVE_DIR
           AND NOT EXISTS "${_native_dir}" AND NOT IS_SYMLINK "${_native_dir}"
           AND EXISTS "${NEMI_CONTENT_DIR}/game.json")
            nemi_fledge_target_arch(arch)
            if(arch STREQUAL "x86_64")
                nemi_pinned_checkout(checkout)
                if(checkout)
                    set(_nemi_mingw_checkout ON)
                endif()
            endif()
        endif()
    else()
        nemi_pinned_checkout(checkout)
    endif()
    set(_auto_interpreter OFF)
    if(NOT DEFINED NEMI_FLEDGE_INTERPRETER)
        if(checkout)
            nemi_headless_local_twins(_auto_interpreter "${checkout}")
        elseif(NEMI_FLEDGE_INTERPRETER_RUNTIME)
            nemi_headless_local_twins(_auto_interpreter "${NEMI_FLEDGE_INTERPRETER_RUNTIME}")
        endif()
        if(_auto_interpreter)
            # Function-local until the project and any kit pass admission.
            set(NEMI_FLEDGE_INTERPRETER ON)
        endif()
    endif()
    if(NEMI_FLEDGE_INTERPRETER_RUNTIME AND NOT NEMI_FLEDGE_INTERPRETER)
        return()
    endif()
    if(NOT checkout)
        if(NOT "${NEMI_FLEDGE_COMPILED_BINDINGS}" STREQUAL "")
            message(FATAL_ERROR "NEMI_FLEDGE_COMPILED_BINDINGS requires the pinned Fledge compiler")
        endif()
        nemi_headless_kit(kit)
        if(kit)
            if(_auto_interpreter)
                set(NEMI_FLEDGE_INTERPRETER ON PARENT_SCOPE)
            endif()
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
    if(mode STREQUAL "AUTO" OR _auto_interpreter OR _nemi_mingw_checkout)
        nemi_headless_default(eligible factory)
        if(eligible AND factory AND NOT CMAKE_SCRIPT_MODE_FILE)
            nemi_headless_factory_guard("${factory}")
        endif()
        if(NOT eligible)
            if(ARGC GREATER 1 AND APPLE AND NEMI_DESKTOP AND NOT CMAKE_CROSSCOMPILING
               AND NOT MSVC AND CMAKE_C_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$"
               # Gather installs its own factory even when the game needs C++.
               AND (NOT NEMI_NATIVE_HOT_RELOAD OR TARGET nemi_native_hot)
               AND NEMI_NUMERIC_MODE MATCHES "^(deterministic|float)$")
                nemi_fledge_arch_supported(arch_supported)
                if(arch_supported)
                    set(${ARGV1} "${checkout}" PARENT_SCOPE)
                endif()
            endif()
            return()
        endif()
    endif()
    if(NOT mode STREQUAL "AUTO" AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND EXISTS "${_native_dir}/CMakeLists.txt" AND NOT CMAKE_SCRIPT_MODE_FILE)
        nemi_headless_sample_factory(explicit_factory "${_native_dir}")
        if(explicit_factory MATCHES "^copy_(typed_income|bw_ai)$")
            nemi_headless_factory_guard("${explicit_factory}")
        endif()
    endif()
    if(_auto_interpreter)
        set(NEMI_FLEDGE_INTERPRETER ON PARENT_SCOPE)
    endif()
    set(NEMI_FLEDGE_SOURCE "${checkout}" PARENT_SCOPE)
    set(_nemi_mingw_checkout "${_nemi_mingw_checkout}" PARENT_SCOPE)
    set(${result} ON PARENT_SCOPE)
endfunction()

function(nemi_host_fledge_compiler result checkout)
    set(suffix "")
    if(CMAKE_HOST_WIN32)
        set(suffix ".exe")
    endif()
    set(${result} "${checkout}/target/release/fledge${suffix}" PARENT_SCOPE)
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
    nemi_host_fledge_compiler(compiler "${NEMI_FLEDGE_SOURCE}")
    file(STRINGS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../../../engine/fledge/generated/VERSION" pin LIMIT_COUNT 1)
    if(NEMI_FLEDGE_SOURCE AND EXISTS "${compiler}" AND IS_DIRECTORY "${NEMI_FLEDGE_SOURCE}/vendor")
        execute_process(COMMAND "${compiler}" --version TIMEOUT 10 RESULT_VARIABLE status
            OUTPUT_VARIABLE version OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        if(status STREQUAL "0" AND version STREQUAL pin)
            set(ready ON)
            set(codecs jpeg png stb deflate)
            if(WIN32)
                list(APPEND codecs pngsmall deflate_compress)
            endif()
            foreach(lib IN LISTS codecs)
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
