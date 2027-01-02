set(NEMI_NATIVE_DIR "" CACHE PATH "Native module source directory; empty uses <content>/native")
set(_nemi_pending_native_dir "")
set(_native_dir "${NEMI_NATIVE_DIR}")
if(NOT _native_dir)
    set(_native_dir "${NEMI_CONTENT_DIR}/native")
    # Exported builds keep sources beside the engine; Android content is in assets/.
    if(NOT EXISTS "${_native_dir}/CMakeLists.txt" AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/native/CMakeLists.txt")
        set(_native_dir "${CMAKE_CURRENT_SOURCE_DIR}/native")
    endif()
elseif(NOT EXISTS "${_native_dir}/CMakeLists.txt")
    # Only an exact project binding can wait for headless AUTO to validate
    # every native input and map. Other explicit directories still fail here.
    if(NEMI_BUILD_HEADLESS AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND (EXISTS "${_native_dir}/project_native.fdg" OR EXISTS "${_native_dir}/project_ai.fdg"
            OR EXISTS "${_native_dir}/income.twin.fdg" OR EXISTS "${_native_dir}/income/income.twin.fdg"))
        set(_nemi_pending_native_dir "${_native_dir}")
    else()
        message(FATAL_ERROR "NEMI_NATIVE_DIR has no CMakeLists.txt: ${_native_dir}")
    endif()
endif()
