# Sample games: the official template packages of the package catalog (AIVERSE-PACKAGES), installed into one
# folder by tools/pkg/fetch_templates.py and named by engine id (skirmish, mushrooms, ...). Tests, the default
# client content and CI read them from here; the engine repository itself carries no games.
if(DEFINED ENV{NEMI_TEMPLATES_DIR})
    set(_nemi_templates_default "$ENV{NEMI_TEMPLATES_DIR}")
elseif(DEFINED ENV{NEMI_PACKAGES_HOME})
    set(_nemi_templates_default "$ENV{NEMI_PACKAGES_HOME}/templates")
elseif(WIN32 AND DEFINED ENV{USERPROFILE})
    set(_nemi_templates_default "$ENV{USERPROFILE}/.nemi/packages/templates")
else()
    set(_nemi_templates_default "$ENV{HOME}/.nemi/packages/templates")
endif()
file(TO_CMAKE_PATH "${_nemi_templates_default}" _nemi_templates_default)
set(NEMI_TEMPLATES_DIR "${_nemi_templates_default}" CACHE PATH "Installed template packages (sample games)")
file(TO_CMAKE_PATH "${NEMI_TEMPLATES_DIR}" NEMI_TEMPLATES_DIR)
option(NEMI_FETCH_TEMPLATES "Install the template packages at configure time when they are missing" ON)
find_package(Python3 COMPONENTS Interpreter REQUIRED)
if(NEMI_BUILD_TESTS)
    file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/test-python.txt" CONTENT "$<$<BOOL:${Python3_Interpreter_FOUND}>:${Python3_EXECUTABLE}\n>")
endif()
if(NEMI_FETCH_TEMPLATES AND NOT EXISTS "${NEMI_TEMPLATES_DIR}/skirmish/game.json")
    if(Python3_Interpreter_FOUND)
        message(STATUS "Installing the template packages into ${NEMI_TEMPLATES_DIR}")
        execute_process(COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/pkg/fetch_templates.py"
                                --out "${NEMI_TEMPLATES_DIR}" RESULT_VARIABLE _nemi_fetch OUTPUT_QUIET)
        if(NOT _nemi_fetch EQUAL 0)
            message(WARNING "Could not install the template packages (offline?): tests that play the sample games will fail. "
                            "Run python3 tools/pkg/fetch_templates.py later.")
        endif()
    endif()
endif()
if(NOT NEMI_PORTABLE_PATHS AND NOT NEMI_HEADLESS_ONLY)   # packages resolve it at run time (engine/platform/TemplatesDir.h)
    add_compile_definitions(NEMI_TEMPLATES_DIR="${NEMI_TEMPLATES_DIR}")
endif()
add_custom_target(nemi_fetch_templates
    COMMAND "$<IF:$<BOOL:${Python3_EXECUTABLE}>,${Python3_EXECUTABLE},python3>" "${CMAKE_CURRENT_SOURCE_DIR}/tools/pkg/fetch_templates.py" --out "${NEMI_TEMPLATES_DIR}"
    COMMENT "Installing / updating the template packages" VERBATIM)

# Game being built (nemibuild overrides these).
set(NEMI_CONTENT_DIR "${NEMI_TEMPLATES_DIR}/skirmish" CACHE PATH "Game content folder (contains game.json)")
# build folders configured when the sample games lived in the engine (games/, then templates/) keep working
if(NOT EXISTS "${NEMI_CONTENT_DIR}/game.json" AND NEMI_CONTENT_DIR MATCHES "/(games|templates)/([^/]+)/?$")
    if(EXISTS "${NEMI_TEMPLATES_DIR}/${CMAKE_MATCH_2}/game.json")
        set(NEMI_CONTENT_DIR "${NEMI_TEMPLATES_DIR}/${CMAKE_MATCH_2}" CACHE PATH "Game content folder (contains game.json)" FORCE)
    endif()
endif()
