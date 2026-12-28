# Called after platform/content/plugin configuration. Generate at configure time and on
# every build, so editing a license alone cannot leave an old notice in a signed app.
set(NEMI_PROJECT_NOTICES "" CACHE FILEPATH "Additional game/assets/native-code license notices")
if(NOT NEMI_PROJECT_NOTICES AND EXISTS "${NEMI_CONTENT_DIR}/THIRD_PARTY_NOTICES.txt")
    set(NEMI_PROJECT_NOTICES "${NEMI_CONTENT_DIR}/THIRD_PARTY_NOTICES.txt")
endif()
if(NOT NEMI_PROJECT_NOTICES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/project-notices.txt")
    set(NEMI_PROJECT_NOTICES "${CMAKE_CURRENT_SOURCE_DIR}/project-notices.txt")
endif()
set(NEMI_TOOLCHAIN_NOTICES "" CACHE STRING "Additional runtime/toolchain license files")
if(ANDROID AND NOT NEMI_TOOLCHAIN_NOTICES)
    foreach(name NOTICE NOTICE.toolchain)
        if(EXISTS "${CMAKE_ANDROID_NDK}/${name}")
            list(APPEND NEMI_TOOLCHAIN_NOTICES "${CMAKE_ANDROID_NDK}/${name}")
        endif()
    endforeach()
endif()
set(NEMI_NOTICE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
set(NEMI_NOTICE_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/notices/THIRD_PARTY_NOTICES.txt")
include("${CMAKE_CURRENT_LIST_DIR}/GenerateNotices.cmake")
add_custom_target(nemi_notices
    COMMAND "${CMAKE_COMMAND}" "-DNEMI_NOTICE_ROOT=${NEMI_NOTICE_ROOT}"
        "-DNEMI_NOTICE_OUTPUT=${NEMI_NOTICE_OUTPUT}"
        "-DNEMI_PROJECT_NOTICES=${NEMI_PROJECT_NOTICES}"
        "-DNEMI_PLUGIN_NOTICES=${NEMI_PLUGIN_NOTICES}"
        "-DNEMI_TOOLCHAIN_NOTICES=${NEMI_TOOLCHAIN_NOTICES}"
        -P "${CMAKE_CURRENT_LIST_DIR}/GenerateNotices.cmake"
    BYPRODUCTS "${NEMI_NOTICE_OUTPUT}" VERBATIM)

function(nemi_package_notices target)
    add_dependencies(${target} nemi_notices)
    # Resource sources are copied before signing by Xcode; no post-sign bundle mutation.
    if(NEMI_PLATFORM MATCHES "^(macos|ios)$")
        target_sources(${target} PRIVATE "${NEMI_NOTICE_OUTPUT}")
        set_source_files_properties("${NEMI_NOTICE_OUTPUT}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    elseif(NOT NEMI_PLATFORM STREQUAL "android")
        add_custom_target(${target}_notices ALL
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${NEMI_NOTICE_OUTPUT}"
                "$<TARGET_FILE_DIR:${target}>/THIRD_PARTY_NOTICES.txt"
            DEPENDS nemi_notices VERBATIM)
        add_dependencies(${target} ${target}_notices)
    endif()
endfunction()
