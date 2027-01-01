# The Fledge code of the examples of breaking things: nemi_wreck_fledge. For what links it, included as often as needed.
if(NOT TARGET nemi_wreck_fledge)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/wreck.cpp CONTENT "// a library needs a file of its own where the C is a DLL\n")
    add_library(nemi_wreck_fledge STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/wreck.cpp)
    target_link_libraries(nemi_wreck_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_wreck_fledge nemi_wreck_fdg ${CMAKE_CURRENT_LIST_DIR}/generated/nemi_wreck_fdg.c)
endif()
