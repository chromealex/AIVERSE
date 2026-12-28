# The Fledge code of Bunker Wars: nemi_bunker_wars_fledge. For what links it, included as often as needed.
if(NOT TARGET nemi_bunker_wars_fledge)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/bunker_wars.cpp CONTENT "// a library needs a file of its own where the C is a DLL\n")
    add_library(nemi_bunker_wars_fledge STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/bunker_wars.cpp)
    target_link_libraries(nemi_bunker_wars_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_bunker_wars_fledge nemi_bunker_wars_fdg ${CMAKE_CURRENT_LIST_DIR}/generated/nemi_bunker_wars_fdg.c)
endif()
