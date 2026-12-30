cmake_minimum_required(VERSION 3.22)
if(NOT SOURCE OR NOT BUILD)
    message(FATAL_ERROR "Supply the pinned SOURCE and a dedicated BUILD")
endif()
unset(ENV{NEMI_FLEDGE_SOURCE})
set(ENV{FLEDGE} "${SOURCE}/target/release/fledge")
function(configure expected)
    execute_process(COMMAND "${CMAKE_COMMAND}" -S "${CMAKE_CURRENT_LIST_DIR}/fledge_network_targets"
        -B "${BUILD}" "-DEXPECT_BATTLE=${expected}" ${ARGN} COMMAND_ERROR_IS_FATAL ANY)
endfunction()
configure(ON -UNEMI_FLEDGE_BATTLE -DNEMI_BUILD_SERVER=ON -DNEMI_FLEDGE_SOURCE:PATH=
    -DNEMI_NUMERIC_MODE=deterministic -DNEMI_NATIVE_DIR= -DNEMI_PROTECT_CONTENT=)
configure(ON -DNEMI_BUILD_SERVER=OFF)
configure(OFF -DNEMI_BUILD_SERVER=ON -DNEMI_NUMERIC_MODE=float)
configure(OFF -DNEMI_NUMERIC_MODE=deterministic -DNEMI_NATIVE_DIR=custom)
configure(OFF -DNEMI_NATIVE_DIR= -DNEMI_PROTECT_CONTENT=enabled)
configure(OFF -DNEMI_PROTECT_CONTENT= -DNEMI_FLEDGE_BATTLE=OFF)
configure(OFF -UNEMI_FLEDGE_BATTLE "-DNEMI_FLEDGE_SOURCE:PATH=${BUILD}/missing")
configure(ON "-DNEMI_FLEDGE_SOURCE:PATH=${SOURCE}")

# Reuse one cache so a stale decision cannot hide a change of project.
file(MAKE_DIRECTORY "${BUILD}/templates/skirmish")
file(WRITE "${BUILD}/templates/skirmish/game.json" "{}")
function(network expected)
    execute_process(COMMAND "${CMAKE_COMMAND}" -S "${CMAKE_CURRENT_LIST_DIR}/fledge_network_targets"
        -B "${BUILD}/network" "-DEXPECT_NETWORK=${expected}" "-DNEMI_TEMPLATES_DIR=${BUILD}/templates"
        "-DNEMI_CONTENT_DIR=${BUILD}/templates/skirmish" ${ARGN} COMMAND_ERROR_IS_FATAL ANY)
endfunction()
network(ON -DNEMI_FLEDGE_NETWORK=AUTO -DNEMI_NATIVE_DIR= -DNEMI_PROTECT_CONTENT=
    -DNEMI_NUMERIC_MODE=deterministic -DNEMI_FLEDGE_SERVER_EXTENSIONS= -UNEMI_FLEDGE_BATTLE)
network(OFF -DNEMI_FLEDGE_NETWORK:BOOL=OFF)
network(ON -DNEMI_FLEDGE_NETWORK:BOOL=ON "-DNEMI_FLEDGE_SOURCE:PATH=${SOURCE}")
network(OFF -DNEMI_FLEDGE_NETWORK:STRING=AUTO -DNEMI_NATIVE_DIR=custom)
network(OFF -DNEMI_NATIVE_DIR= -DNEMI_PROTECT_CONTENT=ON)
network(OFF -DNEMI_PROTECT_CONTENT= -DNEMI_NUMERIC_MODE=float)
network(OFF -DNEMI_NUMERIC_MODE=deterministic -DNEMI_FLEDGE_SERVER_EXTENSIONS=custom)
network(OFF -DNEMI_FLEDGE_SERVER_EXTENSIONS= -DNEMI_FLEDGE_BATTLE=OFF)
network(ON -UNEMI_FLEDGE_BATTLE)
