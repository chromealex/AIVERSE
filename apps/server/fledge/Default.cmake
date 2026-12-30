include("${PROJECT_SOURCE_DIR}/apps/battle/fledge/Default.cmake")

function(nemi_select_network result)
    set(${result} OFF PARENT_SCOPE)
    string(TOUPPER "${NEMI_FLEDGE_NETWORK}" mode)
    if(mode MATCHES "^(ON|TRUE|YES|1)$")
        set(${result} ON PARENT_SCOPE)
        return()
    elseif(mode MATCHES "^(OFF|FALSE|NO|0)$")
        return()
    elseif(NOT mode STREQUAL "AUTO")
        message(FATAL_ERROR "NEMI_FLEDGE_NETWORK must be AUTO, ON or OFF")
    endif()

    # The default client bot opens Skirmish. Do not silently drop a custom
    # template directory, project installer or game-specific server registry.
    if(NOT NEMI_CONTENT_DIR STREQUAL "${NEMI_TEMPLATES_DIR}/skirmish"
       OR NOT EXISTS "${NEMI_CONTENT_DIR}/game.json"
       OR EXISTS "${NEMI_CONTENT_DIR}/native" OR EXISTS "${NEMI_CONTENT_DIR}/content.rpak"
       OR NEMI_FLEDGE_RULES OR NEMI_FLEDGE_RULES_MAP OR NEMI_FLEDGE_SERVER_EXTENSIONS
       OR (NOT NEMI_PORTABLE_PATHS AND DEFINED _nemi_templates_default
           AND NOT NEMI_TEMPLATES_DIR STREQUAL _nemi_templates_default))
        return()
    endif()
    nemi_select_battle(eligible)
    if(eligible)
        set(NEMI_FLEDGE_SOURCE "${NEMI_FLEDGE_SOURCE}" PARENT_SCOPE)
        set(${result} ON PARENT_SCOPE)
    endif()
endfunction()
