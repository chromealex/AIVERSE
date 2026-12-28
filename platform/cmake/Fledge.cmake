# The part of the engine written in Fledge (engine/fledge, docs/fledge-in-engine.md): nemi_fledge.
#
# The generated C is GNU C. GCC and Clang compile it as part of nemi_fledge.
# MSVC cannot, so there a GCC or Clang of MinGW-w64 makes nemi_fdg.dll from it; NEMI_FLEDGE_DLL asks for the same in
# a MinGW build, to test it.
option(NEMI_FLEDGE_DLL "Windows: the Fledge code is nemi_fdg.dll made by a MinGW-w64 compiler" ${MSVC})
set(NEMI_FLEDGE_C ${PROJECT_SOURCE_DIR}/engine/fledge/generated/nemi_fdg.c)
# What `fledge build --release` gives to the C compiler: numbers must not depend on it.
set(NEMI_FLEDGE_FLAGS -std=gnu11 -O3 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w)

find_package(Threads REQUIRED)
add_library(nemi_fledge STATIC engine/fledge/MeshReduce.cpp engine/fledge/MeshUnwrap.cpp engine/fledge/Font.cpp
    engine/fledge/Solids.cpp engine/fledge/NavField.cpp engine/fledge/Bevel.cpp
    engine/fledge/MeshEdit.cpp engine/fledge/Curves.cpp engine/fledge/Outlines.cpp engine/fledge/Contours.cpp
    engine/fledge/Generators.cpp engine/fledge/Silhouettes.cpp engine/fledge/NavPath.cpp engine/fledge/NavRooms.cpp engine/fledge/Shapes.cpp engine/fledge/Delaunay.cpp)
target_include_directories(nemi_fledge PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(nemi_fledge PUBLIC Threads::Threads)

if(NEMI_FLEDGE_DLL)
    find_program(NEMI_FLEDGE_CC NAMES x86_64-w64-mingw32-gcc x86_64-w64-mingw32-clang gcc
        DOC "GCC or Clang of MinGW-w64 for the Fledge code")
    if(NOT NEMI_FLEDGE_CC)
        message(FATAL_ERROR "The engine's Fledge code needs GCC or Clang of MinGW-w64 next to MSVC: install it "
            "(winget install BrechtSanders.WinLibs.POSIX.UCRT) and put it on PATH, or set NEMI_FLEDGE_CC to its gcc.exe.")
    endif()
    set(_dir ${CMAKE_BINARY_DIR}/fledge)
    file(MAKE_DIRECTORY ${_dir})
    set(NEMI_FLEDGE_DLL_FILE ${_dir}/nemi_fdg.dll)
    set(_import ${_dir}/nemi_fdg.lib)
    if(MSVC)
        # The import library in the form of the linker that reads it.
        set(_makeImport COMMAND ${CMAKE_AR} /nologo /machine:x64 /def:${_dir}/nemi_fdg.def /out:${_import})
    else()
        set(_makeImport COMMAND ${CMAKE_COMMAND} -E copy ${_dir}/libnemi_fdg.dll.a ${_import})
    endif()
    add_custom_command(OUTPUT ${NEMI_FLEDGE_DLL_FILE} ${_import}
        COMMAND ${NEMI_FLEDGE_CC} ${NEMI_FLEDGE_FLAGS} -shared -static -s -o ${NEMI_FLEDGE_DLL_FILE} ${NEMI_FLEDGE_C}
            -Wl,--exclude-libs,ALL -Wl,--output-def,${_dir}/nemi_fdg.def -Wl,--out-implib,${_dir}/libnemi_fdg.dll.a
        ${_makeImport}
        DEPENDS ${NEMI_FLEDGE_C}
        COMMENT "Building nemi_fdg.dll from the engine's Fledge code"
        VERBATIM)
    add_custom_target(nemi_fledge_dll DEPENDS ${NEMI_FLEDGE_DLL_FILE} ${_import})
    add_dependencies(nemi_fledge nemi_fledge_dll)
    target_link_libraries(nemi_fledge PUBLIC ${_import})
else()
    target_sources(nemi_fledge PRIVATE ${NEMI_FLEDGE_C})
    set(_flags ${NEMI_FLEDGE_FLAGS})
    if(EMSCRIPTEN)
        # The runtime's form for WebAssembly. Without SIMD and LTO, as Clang else gives functions vector parameters, and
        # setjmp calls such functions through JavaScript, which cannot pass them on.
        list(APPEND _flags -D__wasi__ -mno-simd128 -fno-lto)
    endif()
    set_source_files_properties(${NEMI_FLEDGE_C} PROPERTIES COMPILE_OPTIONS "${_flags}")
    target_link_libraries(nemi_fledge PUBLIC ${CMAKE_DL_LIBS})
    if(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
        target_link_libraries(nemi_fledge PUBLIC m)
    endif()
endif()

if(NEMI_BUILD_TESTS)
    add_executable(nemi_mesh_reduce_tests tests/fledge/mesh_reduce.cpp)
    target_link_libraries(nemi_mesh_reduce_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_mesh_reduce COMMAND nemi_mesh_reduce_tests)
    add_executable(nemi_mesh_unwrap_tests tests/fledge/mesh_unwrap.cpp)
    target_link_libraries(nemi_mesh_unwrap_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_mesh_unwrap COMMAND nemi_mesh_unwrap_tests)
    add_executable(nemi_font_tests tests/fledge/font.cpp)
    target_link_libraries(nemi_font_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_font COMMAND nemi_font_tests ${PROJECT_SOURCE_DIR})
    add_executable(nemi_solids_tests tests/fledge/solids.cpp)
    target_link_libraries(nemi_solids_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_solids COMMAND nemi_solids_tests)
    add_executable(nemi_bevel_tests tests/fledge/bevel.cpp)
    target_link_libraries(nemi_bevel_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_bevel COMMAND nemi_bevel_tests)
    add_executable(nemi_mesh_edit_tests tests/fledge/mesh_edit.cpp)
    target_link_libraries(nemi_mesh_edit_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_mesh_edit COMMAND nemi_mesh_edit_tests)
    add_executable(nemi_fledge_curves_tests tests/fledge/curves.cpp)
    target_link_libraries(nemi_fledge_curves_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_curves COMMAND nemi_fledge_curves_tests)
    add_executable(nemi_fledge_outlines_tests tests/fledge/outlines.cpp)
    target_link_libraries(nemi_fledge_outlines_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_outlines COMMAND nemi_fledge_outlines_tests)
    add_executable(nemi_fledge_contours_tests tests/fledge/contours.cpp)
    target_link_libraries(nemi_fledge_contours_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_contours COMMAND nemi_fledge_contours_tests ${PROJECT_SOURCE_DIR})
    add_executable(nemi_fledge_generators_tests tests/fledge/generators.cpp)
    target_link_libraries(nemi_fledge_generators_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_generators COMMAND nemi_fledge_generators_tests)
    add_executable(nemi_fledge_silhouettes_tests tests/fledge/silhouettes.cpp)
    target_link_libraries(nemi_fledge_silhouettes_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_silhouettes COMMAND nemi_fledge_silhouettes_tests)
    add_executable(nemi_fledge_nav_path_tests tests/fledge/nav_path.cpp engine/core/Fixed.cpp)
    target_link_libraries(nemi_fledge_nav_path_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_nav_path COMMAND nemi_fledge_nav_path_tests)
    add_executable(nemi_fledge_nav_rooms_tests tests/fledge/nav_rooms.cpp engine/core/Fixed.cpp)
    target_link_libraries(nemi_fledge_nav_rooms_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_nav_rooms COMMAND nemi_fledge_nav_rooms_tests)
    add_executable(nemi_fledge_shapes_tests tests/fledge/shapes.cpp)
    target_link_libraries(nemi_fledge_shapes_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_shapes COMMAND nemi_fledge_shapes_tests)
    add_executable(nemi_fledge_delaunay_tests tests/fledge/delaunay.cpp)
    target_link_libraries(nemi_fledge_delaunay_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_delaunay COMMAND nemi_fledge_delaunay_tests)
endif()

# Puts nemi_fdg.dll next to every program of the build. Call it after the last target.
function(nemi_fledge_deploy)
    if(NOT NEMI_FLEDGE_DLL)
        return()
    endif()
    set(_folders)
    set(_pending ${PROJECT_SOURCE_DIR})
    while(_pending)
        list(POP_FRONT _pending _folder)
        get_property(_sub DIRECTORY "${_folder}" PROPERTY SUBDIRECTORIES)
        list(APPEND _pending ${_sub})
        get_property(_targets DIRECTORY "${_folder}" PROPERTY BUILDSYSTEM_TARGETS)
        foreach(_target IN LISTS _targets)
            get_target_property(_type ${_target} TYPE)
            if(_type STREQUAL "EXECUTABLE")
                list(APPEND _folders $<TARGET_FILE_DIR:${_target}>)
            endif()
        endforeach()
    endwhile()
    if(_folders)
        file(GENERATE OUTPUT ${CMAKE_BINARY_DIR}/fledge/deploy-$<CONFIG>.cmake CONTENT
"foreach(folder IN ITEMS $<JOIN:$<REMOVE_DUPLICATES:${_folders}>, >)
    file(MAKE_DIRECTORY \"\${folder}\")
    file(COPY_FILE \"${NEMI_FLEDGE_DLL_FILE}\" \"\${folder}/nemi_fdg.dll\" ONLY_IF_DIFFERENT)
endforeach()
")
        add_custom_command(TARGET nemi_fledge_dll POST_BUILD
            COMMAND ${CMAKE_COMMAND} -P ${CMAKE_BINARY_DIR}/fledge/deploy-$<CONFIG>.cmake VERBATIM)
    endif()
endfunction()
