# The Fledge code of the small web demos: nemi_demos_fledge. For what links it, included as often as needed.
if(NOT TARGET nemi_demos_fledge)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/demos.cpp CONTENT "// a library needs a file of its own where the C is a DLL\n")
    add_library(nemi_demos_fledge STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/demos.cpp)
    target_link_libraries(nemi_demos_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_demos_fledge nemi_demos_fdg ${CMAKE_CURRENT_LIST_DIR}/generated/nemi_demos_fdg.c)
endif()
