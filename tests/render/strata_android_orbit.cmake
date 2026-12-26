# Opt-in via CMAKE_PROJECT_TOP_LEVEL_INCLUDES on an Android NDK build.
function(strata_android_orbit)
    if(NOT ANDROID OR NOT TARGET nemi_gfx_vulkan OR NOT TARGET nemi_strata_portable)
        message(FATAL_ERROR "The STRATA Android orbit requires NDK, STRATA and Vulkan")
    endif()
    add_executable(nemi_strata_android_orbit tests/render/strata_android_orbit.cpp)
    target_link_libraries(nemi_strata_android_orbit PRIVATE
        nemi_strata_portable nemi_gfx_vulkan nemi_zstd_dec android log)
    target_link_options(nemi_strata_android_orbit PRIVATE -s)
endfunction()
cmake_language(DEFER CALL strata_android_orbit)
