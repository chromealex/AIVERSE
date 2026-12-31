# Exercise the real headless selector in a reused build directory. The native
# fixture stands in for a project that supplies its own C++ factories.
cmake_minimum_required(VERSION 3.22)
if(NOT SOURCE OR NOT BUILD OR NOT APPLE)
    message(FATAL_ERROR "Pass SOURCE and BUILD on a Mac")
endif()
unset(ENV{NEMI_FLEDGE_SOURCE})
unset(ENV{FLEDGE})
function(mixed expected)
    execute_process(COMMAND "${CMAKE_COMMAND}" -S "${CMAKE_CURRENT_LIST_DIR}/fledge_headless_targets"
        -B "${BUILD}/mixed" -DEXPECT=OFF "-DEXPECT_COMMUNITY=${expected}"
        -DNEMI_NATIVE_DIR=custom -DNEMI_FLEDGE_HEADLESS=AUTO
        -DNEMI_FLEDGE_RULES=missing-project-only.fdg -DNEMI_FLEDGE_RULES_MAP=maps/custom.json
        -UNEMI_FLEDGE_COMMUNITY_HOST -UNEMI_PROTECT_CONTENT -UNEMI_PROTECTED_KEY
        -UNEMI_PROTECT_SERVER_URL -UNEMI_NATIVE_HOT_RELOAD -UTEST_CLIENT_LOADER -DNEMI_FLEDGE_SOURCE:PATH=
        ${ARGN} RESULT_VARIABLE status OUTPUT_VARIABLE output ERROR_VARIABLE error)
    if(NOT status STREQUAL "0")
        message(FATAL_ERROR "Mixed host selection failed: ${output} ${error}")
    endif()
endfunction()
mixed(OFF)
set(ENV{FLEDGE} "${SOURCE}/target/release/fledge")
mixed(ON -DCMAKE_OSX_ARCHITECTURES=arm64 -DNEMI_NUMERIC_MODE=deterministic)
mixed(ON -DCMAKE_OSX_ARCHITECTURES=x86_64 -DNEMI_NUMERIC_MODE=float)
mixed(OFF -DNEMI_FLEDGE_COMMUNITY_HOST=OFF)
mixed(OFF -DNEMI_FLEDGE_HEADLESS:BOOL=OFF -DNEMI_FLEDGE_COMMUNITY_HOST=ON)
mixed(OFF -DNEMI_NATIVE_HOT_RELOAD=ON)
mixed(ON -DNEMI_NATIVE_HOT_RELOAD=ON -DTEST_CLIENT_LOADER=ON)
mixed(OFF -DNEMI_NATIVE_HOT_RELOAD=ON -DTEST_CLIENT_LOADER=ON -DNEMI_FLEDGE_COMMUNITY_HOST=OFF)
mixed(OFF -DNEMI_NATIVE_HOT_RELOAD=ON -DTEST_CLIENT_LOADER=ON -DNEMI_PROTECT_CONTENT=ON)
mixed(ON -DNEMI_NATIVE_HOT_RELOAD=ON -DTEST_CLIENT_LOADER=ON -DNEMI_NUMERIC_MODE=deterministic -DCMAKE_OSX_ARCHITECTURES=arm64)
foreach(flag NEMI_PROTECT_CONTENT NEMI_PROTECTED_KEY NEMI_PROTECT_SERVER_URL)
    mixed(OFF "-D${flag}=ON" -DNEMI_FLEDGE_COMMUNITY_HOST=ON)
endforeach()
# Supply all codec files but a program reporting a different version.
file(MAKE_DIRECTORY "${BUILD}/mismatch/target/release")
foreach(dir std vendor)
    file(CREATE_LINK "${SOURCE}/${dir}" "${BUILD}/mismatch/${dir}" SYMBOLIC)
endforeach()
file(CREATE_LINK "${CMAKE_COMMAND}" "${BUILD}/mismatch/target/release/fledge" SYMBOLIC)
mixed(OFF "-DNEMI_FLEDGE_SOURCE:PATH=${BUILD}/mismatch")
unset(ENV{FLEDGE})
mixed(ON "-DNEMI_FLEDGE_SOURCE:PATH=${SOURCE}")
mixed(OFF)
