# The same project and executable as the desktop build. There is no C++
# compiler here, so fail configuration if the project needs the native host.
if(NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Windows|Linux)$"
   OR (CMAKE_CROSSCOMPILING AND NOT (MINGW AND WIN32 AND (NEMI_FLEDGE_HEADLESS_KIT OR NEMI_FLEDGE_SOURCE))))
    message(FATAL_ERROR "NEMI_HEADLESS_ONLY requires a native desktop build or a Windows x64 MinGW kit or checkout")
endif()
set(NEMI_DESKTOP ON)
set(NEMI_BUILD_HEADLESS ON)
# The C-only entry returns before the desktop module declarations. Keep
# the desktop defaults and reject the same packaged-client exclusions.
foreach(_module IN ITEMS ACTOR_SYSTEMS VOXEL_SYSTEMS USER_SCRIPTS COMPUTER_PLAYER
        ROADS MAPGEN 2D_VIEW RAID COMMERCE CAREERS DIRECT_CONTROL PROGRESSION
        ENCOUNTERS DRIVING ARSENAL TRAFFIC)
    if(DEFINED NEMI_GAME_WITH_${_module} AND NOT NEMI_GAME_WITH_${_module})
        message(FATAL_ERROR "NEMI_GAME_WITH_${_module}=OFF is for packaged clients only, incompatible with NEMI_HEADLESS_ONLY")
    endif()
endforeach()
# The explicit voxel factory checks this flag even without a C++ host.
set(NEMI_GAME_WITH_VOXEL_SYSTEMS ON)
option(NEMI_BUILD_TESTS "Build headless tests" ON)
set(NEMI_NUMERIC_MODE deterministic CACHE STRING "Simulation numeric mode")
set_property(CACHE NEMI_NUMERIC_MODE PROPERTY STRINGS deterministic float)
include(platform/cmake/TemplatePackages.cmake)
include(engine/game/native/Directory.cmake)
include("${CMAKE_CURRENT_LIST_DIR}/Default.cmake")
# Even explicit ON must validate the project here. Never silently omit a
# registered native factory, hot reload or a protected content reader.
string(TOUPPER "${NEMI_FLEDGE_HEADLESS}" _requested)
if(DEFINED NEMI_FLEDGE_HEADLESS AND NOT _requested MATCHES "^(AUTO|ON|1|YES|TRUE)$")
    message(FATAL_ERROR "NEMI_HEADLESS_ONLY needs NEMI_FLEDGE_HEADLESS=AUTO or ON")
endif()
set(NEMI_FLEDGE_HEADLESS AUTO)
nemi_select_headless(_use_fledge_headless)
if(NOT _use_fledge_headless)
    message(FATAL_ERROR "NEMI_HEADLESS_ONLY requires a supported Fledge project and a pinned compiler or matching source kit")
endif()
if(NEMI_BUILD_TESTS)
    enable_testing()
endif()
set(NEMI_FLEDGE_COMMUNITY_HOST OFF)
include("${CMAKE_CURRENT_LIST_DIR}/Program.cmake")
