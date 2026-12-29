# The Fledge code of the demo: nemi_anatomy_fledge. For what links it, included as often as needed.
if(NOT TARGET nemi_anatomy_fledge)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/anatomy.cpp CONTENT "// a library needs a file of its own where the C is a DLL\n")
    add_library(nemi_anatomy_fledge STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/anatomy.cpp)
    target_link_libraries(nemi_anatomy_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_anatomy_fledge nemi_anatomy_fdg ${CMAKE_CURRENT_LIST_DIR}/generated/nemi_anatomy_fdg.c)
endif()
