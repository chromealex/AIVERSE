cmake_minimum_required(VERSION 3.24)
project(AiverseDeviceBench LANGUAGES C CXX OBJCXX)
if(NOT IOS)
    message(FATAL_ERROR "Configure with CMAKE_SYSTEM_NAME=iOS")
endif()
get_filename_component(engine_root "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
add_subdirectory("${engine_root}" engine)
add_executable(AiverseDeviceBench MACOSX_BUNDLE main.mm $<TARGET_OBJECTS:aiverse_runtime>)
target_compile_features(AiverseDeviceBench PRIVATE cxx_std_20)
target_link_libraries(AiverseDeviceBench PRIVATE aiverse_runtime)
set_target_properties(AiverseDeviceBench PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.aiverse.devicebench
    MACOSX_BUNDLE_BUNDLE_VERSION 1 MACOSX_BUNDLE_SHORT_VERSION_STRING 1.0)
execute_process(COMMAND git describe --always --dirty WORKING_DIRECTORY "${engine_root}"
    OUTPUT_VARIABLE revision OUTPUT_STRIP_TRAILING_WHITESPACE)
target_compile_definitions(AiverseDeviceBench PRIVATE AIVERSE_BENCH_REVISION="${revision}" AIVERSE_BENCH_BUILD="${CMAKE_BUILD_TYPE}")
