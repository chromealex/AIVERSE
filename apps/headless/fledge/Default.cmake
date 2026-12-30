# Only switch fresh standard builds. A project can provide its own C++
# factories and Lua sources, neither of which the standalone compiler reads.
function(nemi_headless_default result)
    set(${result} OFF PARENT_SCOPE)
    # Same-architecture save and resume checks cover actors in both modes.
    set(templates)
    if(NEMI_NUMERIC_MODE STREQUAL "deterministic" OR NEMI_NUMERIC_MODE STREQUAL "float")
        list(APPEND templates skirmish fps_training fps_arena fps_tactical fps_survival racing)
    endif()
    if(NEMI_NUMERIC_MODE STREQUAL "deterministic")
        list(APPEND templates
            ambersands borderrush boss_arena clanlands extraction flagsectors fourages
            frostcrown hearthhaul holdtheline ironfront km2d laneclash lastcolony
            metaltide mushrooms perk_arena planets road_race scripted showcase
            shroomwars spellbunkers sporelanes starfall tiles2d topdown_arena
            underlord wildfire
            voxel_sandbox)
    endif()
    get_filename_component(name "${NEMI_CONTENT_DIR}" NAME)
    list(LENGTH CMAKE_OSX_ARCHITECTURES arch_count)
    if(NEMI_DESKTOP AND NEMI_FLEDGE_SOURCE AND NOT CMAKE_CROSSCOMPILING AND NOT MSVC
       AND CMAKE_C_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$" AND arch_count LESS 2
       AND NOT NEMI_NATIVE_DIR AND NOT NEMI_NATIVE_HOT_RELOAD
       AND NOT EXISTS "${_native_dir}/CMakeLists.txt"
       AND name IN_LIST templates AND NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/${name}")
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()
