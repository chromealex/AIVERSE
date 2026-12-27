cmake_minimum_required(VERSION 3.24)
project(NemiDeviceBench LANGUAGES C CXX OBJCXX)
if(NOT IOS)
    message(FATAL_ERROR "Configure with CMAKE_SYSTEM_NAME=iOS")
endif()
get_filename_component(engine_root "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
add_subdirectory("${engine_root}" engine)
add_executable(NemiDeviceBench MACOSX_BUNDLE main.mm $<TARGET_OBJECTS:nemi_runtime>)
target_compile_features(NemiDeviceBench PRIVATE cxx_std_20)
target_link_libraries(NemiDeviceBench PRIVATE nemi_runtime)
set_target_properties(NemiDeviceBench PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.aiverse.devicebench
    MACOSX_BUNDLE_BUNDLE_VERSION 1 MACOSX_BUNDLE_SHORT_VERSION_STRING 1.0)
execute_process(COMMAND git describe --always --dirty WORKING_DIRECTORY "${engine_root}"
    OUTPUT_VARIABLE revision OUTPUT_STRIP_TRAILING_WHITESPACE)
target_compile_definitions(NemiDeviceBench PRIVATE NEMI_BENCH_REVISION="${revision}" NEMI_BENCH_BUILD="${CMAKE_BUILD_TYPE}")
