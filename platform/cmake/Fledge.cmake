# The part of the engine written in Fledge (engine/fledge, docs/fledge-in-engine.md): nemi_fledge.
#
# The generated C is GNU C. GCC and Clang compile it as part of nemi_fledge.
# MSVC cannot, so there a GCC or Clang of MinGW-w64 makes nemi_fdg.dll from it; NEMI_FLEDGE_DLL asks for the same in
# a MinGW build, to test it.
option(NEMI_FLEDGE_DLL "Windows: the Fledge code is nemi_fdg.dll made by a MinGW-w64 compiler" ${MSVC})
get_filename_component(NEMI_FLEDGE_ROOT ${CMAKE_CURRENT_LIST_DIR}/../.. ABSOLUTE)   # tests/libraries includes this file too
file(GLOB NEMI_FLEDGE_C CONFIGURE_DEPENDS ${NEMI_FLEDGE_ROOT}/engine/fledge/generated/nemi_fdg*.c)   # one for each area, and the runtime
# What `fledge build --release` gives to the C compiler: numbers must not depend on it.
set(NEMI_FLEDGE_FLAGS -std=gnu11 -O3 -fwrapv -fno-math-errno -fno-trapping-math -ffp-contract=off -fno-strict-aliasing -w)
if(NEMI_NUMERIC_MODE STREQUAL "float")
    list(APPEND NEMI_FLEDGE_FLAGS -DNEMI_NUMERIC_FLOAT=1)   # the numbers of nemi_game_fdg
endif()

enable_language(C)   # engine/meta and other parts also build in projects of C++ alone
find_package(Threads REQUIRED)
# The C++ side of a part lies in the folder of the headers it carries out: `engine/fledge` for the lowest tier,
# `engine/<folder>/fledge` for the others (docs/architecture-layers.md#tiers-inside-the-engine).
file(GLOB _parts CONFIGURE_DEPENDS ${NEMI_FLEDGE_ROOT}/engine/fledge/*.cpp ${NEMI_FLEDGE_ROOT}/engine/*/fledge/*.cpp)
list(REMOVE_ITEM _parts ${NEMI_FLEDGE_ROOT}/engine/gfx/fledge/VulkanDevice.cpp)   # of nemi_gfx_vulkan
list(REMOVE_ITEM _parts ${NEMI_FLEDGE_ROOT}/engine/game/fledge/MatchCrossing.cpp ${NEMI_FLEDGE_ROOT}/engine/game/fledge/MatchSession.cpp)   # of nemi_game
list(REMOVE_ITEM _parts ${NEMI_FLEDGE_ROOT}/engine/ui/fledge/Tree.cpp ${NEMI_FLEDGE_ROOT}/engine/ui/fledge/Renderer.cpp ${NEMI_FLEDGE_ROOT}/engine/ui/fledge/Letters.cpp
    ${NEMI_FLEDGE_ROOT}/engine/ui/fledge/Linear.cpp)   # of nemi_ui
list(REMOVE_ITEM _parts ${NEMI_FLEDGE_ROOT}/engine/animation/fledge/Sections.cpp)   # of nemi_models
add_library(nemi_fledge STATIC EXCLUDE_FROM_ALL ${_parts})   # built for what links it
target_include_directories(nemi_fledge PUBLIC ${NEMI_FLEDGE_ROOT})
# Walls of caves are bodies of the physics; its headers are enough.
set_source_files_properties(${NEMI_FLEDGE_ROOT}/engine/world/fledge/CaveBodies.cpp PROPERTIES
    INCLUDE_DIRECTORIES ${NEMI_FLEDGE_ROOT}/third_party/box3d/include)
target_compile_features(nemi_fledge PUBLIC cxx_std_20)
target_link_libraries(nemi_fledge PUBLIC Threads::Threads)

# Adds the generated C of a Fledge library to the target of its C++ headers: as a source, or as `name`.dll, which needs the libraries
# of Windows that follow.
function(nemi_fledge_add_c target name file)
    if(WIN32)
        list(APPEND file ${NEMI_FLEDGE_ROOT}/engine/fledge/ThreadLocals.c)   # quick variables of a thread for the GCC of MinGW
    endif()
    if(NEMI_FLEDGE_DLL)
        find_program(NEMI_FLEDGE_CC NAMES x86_64-w64-mingw32-gcc x86_64-w64-mingw32-clang gcc
            DOC "GCC or Clang of MinGW-w64 for the Fledge code")
        if(NOT NEMI_FLEDGE_CC)
            message(FATAL_ERROR "The engine's Fledge code needs GCC or Clang of MinGW-w64 next to MSVC: install it "
                "(winget install BrechtSanders.WinLibs.POSIX.UCRT) and put it on PATH, or set NEMI_FLEDGE_CC to its gcc.exe.")
        endif()
        set(_dir ${CMAKE_BINARY_DIR}/fledge)
        file(MAKE_DIRECTORY ${_dir})
        set(_dll ${_dir}/${name}.dll)
        set(_import ${_dir}/${name}.lib)
        if(MSVC)
            # The import library in the form of the linker that reads it.
            set(_makeImport COMMAND ${CMAKE_AR} /nologo /machine:x64 /def:${_dir}/${name}.def /out:${_import})
        else()
            set(_makeImport COMMAND ${CMAKE_COMMAND} -E copy ${_dir}/lib${name}.dll.a ${_import})
        endif()
        add_custom_command(OUTPUT ${_dll} ${_import}
            COMMAND ${NEMI_FLEDGE_CC} ${NEMI_FLEDGE_FLAGS} -shared -static -s -o ${_dll} ${file}
                -Wl,--exclude-libs,ALL -Wl,--output-def,${_dir}/${name}.def -Wl,--out-implib,${_dir}/lib${name}.dll.a ${ARGN}
            ${_makeImport}
            DEPENDS ${file}
            COMMENT "Building ${name}.dll from Fledge code"
            VERBATIM)
        # nemi_fledge_deploy() writes the script with the copies.
        file(CONFIGURE OUTPUT ${_dir}/deploy.cmake CONTENT "if(EXISTS \"\${COPIES}\")\n    include(\"\${COPIES}\")\nendif()\n" @ONLY)
        add_custom_target(${target}_dll
            COMMAND ${CMAKE_COMMAND} -DCOPIES=${_dir}/deploy-${name}-$<CONFIG>.cmake -P ${_dir}/deploy.cmake
            DEPENDS ${_dll} ${_import} VERBATIM)
        add_dependencies(${target} ${target}_dll)
        set_property(GLOBAL APPEND PROPERTY NEMI_FLEDGE_DLLS ${target}_dll:${name})
        target_link_libraries(${target} PUBLIC ${_import})
        return()
    endif()
    # Static MinGW archives defer their system libraries to the executable.
    # The DLL branch already links those dependencies above.
    if(WIN32 AND ARGC GREATER 3)
        target_link_libraries(${target} PUBLIC ${ARGN})
    endif()
    target_sources(${target} PRIVATE ${file})
    set(_flags ${NEMI_FLEDGE_FLAGS})
    if(EMSCRIPTEN)
        # The runtime's form for WebAssembly. Without SIMD and LTO, as Clang else gives functions vector parameters, and
        # setjmp calls such functions through JavaScript, which cannot pass them on.
        list(APPEND _flags -D__wasi__ -mno-simd128 -fno-lto)
    elseif(ANDROID)
        # The runtime can start programs (posix_spawn, from Android 9), which a game never asks for: weak where it is missing.
        list(APPEND _flags -D__ANDROID_UNAVAILABLE_SYMBOLS_ARE_WEAK__)
    endif()
    set_source_files_properties(${file} PROPERTIES COMPILE_OPTIONS "${_flags}")
    target_link_libraries(${target} PUBLIC ${CMAKE_DL_LIBS})
    if(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
        target_link_libraries(${target} PUBLIC m)
    endif()
endfunction()
nemi_fledge_add_c(nemi_fledge nemi_fdg "${NEMI_FLEDGE_C}")

# What the engine asks of the operating system itself: sockets, TLS, cameras, windows, pads. A page in a browser has none of it.
if(NOT EMSCRIPTEN)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/system/fledge)
    add_library(nemi_system STATIC EXCLUDE_FROM_ALL ${_dir}/System.cpp)
    target_include_directories(nemi_system PUBLIC ${NEMI_FLEDGE_ROOT})
    target_compile_features(nemi_system PUBLIC cxx_std_20)
    nemi_fledge_add_c(nemi_system nemi_system_fdg "${_dir}/generated/nemi_system_fdg.c;${_dir}/SocketHost.c;${_dir}/NativeCall.c;${_dir}/AppleCalls.c" -lws2_32)
endif()

# The window, input, small services and web requests of macOS and iOS (engine/platform/apple/fledge). It finds the classes of the frameworks at run
# time; the program links them.
if(APPLE)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/platform/apple/fledge)
    add_library(nemi_apple STATIC EXCLUDE_FROM_ALL ${_dir}/apple/api.c)
    target_include_directories(nemi_apple PUBLIC ${NEMI_FLEDGE_ROOT})
    nemi_fledge_add_c(nemi_apple nemi_apple_fdg "${_dir}/generated/nemi_apple_fdg.c")
    # Resolve this on the final consumer. A plain release headless process
    # has no Objective-C calls after dead stripping. Other tools still need
    # Foundation, including those sharing this archive in the same build.
    target_link_libraries(nemi_apple PUBLIC
        "$<$<NOT:$<AND:$<CONFIG:Release>,$<BOOL:$<TARGET_PROPERTY:NEMI_HEADLESS_NO_APPLE_SERVICES>>>>:-framework Foundation>")
endif()

# An engine that is exported with a game has no tools (tools/nemibuild/fledge/game_sources.fdg).
if(EXISTS ${NEMI_FLEDGE_ROOT}/tools/nemibuild/fledge)
    # The Fledge code of Studio and the editor tools (apps/editor/fledge): nemi_editor_fledge. A game never links it.
    file(GLOB _editor_parts CONFIGURE_DEPENDS ${NEMI_FLEDGE_ROOT}/apps/editor/fledge/*.cpp)
    add_library(nemi_editor_fledge STATIC EXCLUDE_FROM_ALL ${_editor_parts})
    target_include_directories(nemi_editor_fledge PUBLIC ${NEMI_FLEDGE_ROOT})
    target_compile_features(nemi_editor_fledge PUBLIC cxx_std_20)
    target_link_libraries(nemi_editor_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_editor_fledge nemi_editor_fdg ${NEMI_FLEDGE_ROOT}/apps/editor/fledge/generated/nemi_editor_fdg.c)

    # The part of it that runs programs (tools/nemibuild/fledge), only for computers: nemi_build_fledge.
    set(_build_parts ${NEMI_FLEDGE_ROOT}/tools/nemibuild/fledge)
    add_library(nemi_build_fledge STATIC EXCLUDE_FROM_ALL ${_build_parts}/BuildTools.cpp ${_build_parts}/BuildModules.cpp
        ${_build_parts}/Platforms.cpp ${_build_parts}/PluginFiles.cpp ${_build_parts}/BrandFiles.cpp ${_build_parts}/AssetCommand.cpp)
    target_include_directories(nemi_build_fledge PUBLIC ${NEMI_FLEDGE_ROOT})
    target_compile_features(nemi_build_fledge PUBLIC cxx_std_20)
    target_link_libraries(nemi_build_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_build_fledge nemi_build_fdg ${NEMI_FLEDGE_ROOT}/tools/nemibuild/fledge/generated/nemi_build_fdg.c)

    # The small programs of tools/ (tools/programs/fledge/nemi_tools_fdg.fdg); `tool` is the name there.
    add_library(nemi_tools_fledge STATIC EXCLUDE_FROM_ALL ${NEMI_FLEDGE_ROOT}/tools/programs/fledge/run.c)
    target_include_directories(nemi_tools_fledge PUBLIC ${NEMI_FLEDGE_ROOT})
    target_link_libraries(nemi_tools_fledge PUBLIC Threads::Threads)
    nemi_fledge_add_c(nemi_tools_fledge nemi_tools_fdg ${NEMI_FLEDGE_ROOT}/tools/programs/fledge/generated/nemi_tools_fdg.c)
    function(nemi_fledge_program target tool)
        add_executable(${target} ${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../../tools/programs/fledge/main.c)
        target_compile_definitions(${target} PRIVATE NEMI_TOOL="${tool}")
        target_link_libraries(${target} PRIVATE nemi_tools_fledge)
    endfunction()
endif()

# Graphics backends (engine/gfx/fledge): only for programs with that backend, which add its C++ side themselves. The Vulkan of
# Fledge has no 32-bit form.
function(nemi_fledge_add_gfx target)
    target_include_directories(${target} PUBLIC ${NEMI_FLEDGE_ROOT})
    target_link_libraries(${target} PUBLIC Threads::Threads)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        nemi_fledge_add_glslang(${target} nemi_gfx_fdg ${NEMI_FLEDGE_ROOT}/engine/gfx/fledge/generated/nemi_gfx_fdg.c)
    endif()
endfunction()
# A library that calls glslang.
function(nemi_fledge_add_glslang target name file)
    set(_files ${file})
    if(NEMI_FLEDGE_DLL)   # a DLL cannot see glslang in the program
        list(APPEND _files ${NEMI_FLEDGE_ROOT}/engine/gfx/fledge/GlslangHost.c)
        target_compile_definitions(${target} PRIVATE NEMI_FLEDGE_DLL=1)
        # Its functions named glslang_* are for the DLL alone: the program has the real ones.
        file(READ ${file} _text)
        string(REGEX MATCHALL "\"glslang_[A-Za-z_]+\"" _hidden "${_text}")
        list(REMOVE_DUPLICATES _hidden)
        string(REPLACE "\"" "" _hidden "${_hidden}")
        list(JOIN _hidden ":" _hidden)
        set(_hidden "-Wl,--exclude-symbols,${_hidden}")
    endif()
    nemi_fledge_add_c(${target} ${name} "${_files}" ${_hidden})
endfunction()

# The device without a GPU (engine/gfx/cpu/fledge) and Direct3D (engine/gfx/d3d/fledge), whose C++ side the target has too.
function(nemi_fledge_add_cpu target)
    target_include_directories(${target} PUBLIC ${NEMI_FLEDGE_ROOT})
    target_link_libraries(${target} PUBLIC Threads::Threads)
    nemi_fledge_add_c(${target} nemi_cpu_fdg ${NEMI_FLEDGE_ROOT}/engine/gfx/cpu/fledge/generated/nemi_cpu_fdg.c)
endfunction()
function(nemi_fledge_add_direct3d target)
    target_include_directories(${target} PUBLIC ${NEMI_FLEDGE_ROOT})
    target_link_libraries(${target} PUBLIC Threads::Threads)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/gfx/d3d/fledge)
    nemi_fledge_add_c(${target} nemi_d3d_fdg "${_dir}/generated/nemi_d3d_fdg.c;${_dir}/direct3d/windows.c")
endfunction()

# OpenGL (engine/gfx/gl/fledge): GLES 3, WebGL 2 and desktop OpenGL 3.3, for programs with that backend.
set(_dir ${NEMI_FLEDGE_ROOT}/engine/gfx/gl/fledge)
if(EXISTS ${_dir} AND NOT NEMI_PLATFORM STREQUAL "ios")
    add_library(nemi_gfx_gl STATIC EXCLUDE_FROM_ALL ${_dir}/OpenGLDevice.cpp)
    target_include_directories(nemi_gfx_gl PUBLIC ${NEMI_FLEDGE_ROOT})
    target_compile_features(nemi_gfx_gl PUBLIC cxx_std_20)
    target_link_libraries(nemi_gfx_gl PUBLIC nemi_fledge Threads::Threads)
    nemi_fledge_add_c(nemi_gfx_gl nemi_gl_fdg ${_dir}/generated/nemi_gl_fdg.c)
    if(WIN32)
        target_link_libraries(nemi_gfx_gl PUBLIC opengl32)
    elseif(ANDROID)
        target_link_libraries(nemi_gfx_gl PUBLIC EGL GLESv3)
    elseif(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
        target_link_libraries(nemi_gfx_gl PUBLIC EGL GLESv2)
    endif()
endif()

# The page of a browser (engine/platform/web/fledge): requests, sockets, input, saved files, plugins, pads, vibration and voice.
if(EMSCRIPTEN)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/platform/web/fledge)
    add_library(nemi_web STATIC EXCLUDE_FROM_ALL ${_dir}/Web.cpp)
    target_include_directories(nemi_web PUBLIC ${NEMI_FLEDGE_ROOT})
    target_compile_features(nemi_web PUBLIC cxx_std_20)
    nemi_fledge_add_c(nemi_web nemi_web_fdg ${_dir}/generated/nemi_web_fdg.c)
    target_link_options(nemi_web PUBLIC "SHELL:--js-library ${_dir}/generated/nemi_web_fdg.js")
endif()

# WebGPU of the browser (engine/gfx/webgpu/fledge), without its C++ side, which the runtime and the test page have themselves.
if(EMSCRIPTEN)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/gfx/webgpu/fledge/generated)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/webgpu.cpp CONTENT "// a library needs a file of its own\n")
    add_library(nemi_gfx_webgpu STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/webgpu.cpp)
    nemi_fledge_add_c(nemi_gfx_webgpu nemi_webgpu_fdg ${_dir}/nemi_webgpu_fdg.c)
    target_link_options(nemi_gfx_webgpu PUBLIC "SHELL:--js-library ${_dir}/nemi_webgpu_fdg.js")
endif()

# Metal (engine/gfx/metal/fledge), whose C++ side the target gets too. The runtime takes it this way: an object library does not
# pass on the objects of another one.
function(nemi_fledge_add_metal target)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/gfx/metal/fledge)
    target_sources(${target} PRIVATE ${_dir}/MetalDevice.mm)
    set_source_files_properties(${_dir}/MetalDevice.mm PROPERTIES COMPILE_FLAGS "-fobjc-arc")
    target_include_directories(${target} PRIVATE ${NEMI_FLEDGE_ROOT})
    target_compile_features(${target} PRIVATE cxx_std_20)
    nemi_fledge_add_c(${target} nemi_metal_fdg "${_dir}/generated/nemi_metal_fdg.c;${_dir}/metal/api.c")
endfunction()
# The same as objects: programs without the runtime take $<TARGET_OBJECTS:nemi_metal> as a source and link the frameworks.
if(APPLE)
    add_library(nemi_metal OBJECT EXCLUDE_FROM_ALL)
    nemi_fledge_add_metal(nemi_metal)
endif()
# The codecs of Windows (engine/video/windows/fledge), whose C++ side the target has too.
function(nemi_fledge_add_codecs target)
    set(_dir ${NEMI_FLEDGE_ROOT}/engine/video/windows/fledge)
    nemi_fledge_add_c(${target} nemi_codecs_fdg "${_dir}/generated/nemi_codecs_fdg.c;${_dir}/media_foundation/windows.c")
endfunction()

# The view scripts of games in Fledge (docs/fledge/clients.md): nemi_scripts, for engine/view/game/GameViewScript.cpp.
set(NEMI_SCRIPTS_DIR ${NEMI_FLEDGE_ROOT}/engine/fledge/scripts/generated CACHE PATH
    "What tools/fledge/scripts.py made: the view scripts that this build has")
file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/scripts.cpp CONTENT "// a library needs a file of its own where the C is a DLL\n")
add_library(nemi_scripts STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/scripts.cpp)
# Not the folder itself: where names of files have no case, its VERSION would be taken for the header <version> of C++.
foreach(_file nemi_scripts.h scripts.inc)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/scripts/${_file} CONTENT "#include \"${NEMI_SCRIPTS_DIR}/${_file}\"\n")
endforeach()
target_include_directories(nemi_scripts PUBLIC ${CMAKE_BINARY_DIR}/fledge/scripts ${NEMI_FLEDGE_ROOT})
target_link_libraries(nemi_scripts PUBLIC Threads::Threads)
nemi_fledge_add_c(nemi_scripts nemi_scripts "${NEMI_SCRIPTS_DIR}/nemi_scripts.c;${NEMI_FLEDGE_ROOT}/engine/fledge/scripts/Host.c")

# The menus of a game around its matches (engine/ui/fledge): nemi_menus, for engine/ui/GameMenus.cpp.
file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/fledge/menus.cpp CONTENT "// a library needs a file of its own where the C is a DLL\n")
add_library(nemi_menus STATIC EXCLUDE_FROM_ALL ${CMAKE_BINARY_DIR}/fledge/menus.cpp)
target_include_directories(nemi_menus PUBLIC ${NEMI_FLEDGE_ROOT})
target_link_libraries(nemi_menus PUBLIC Threads::Threads)
nemi_fledge_add_c(nemi_menus nemi_menus_fdg "${NEMI_FLEDGE_ROOT}/engine/ui/fledge/generated/nemi_menus_fdg.c;${NEMI_FLEDGE_ROOT}/engine/ui/fledge/MenuHost.c")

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
    add_executable(nemi_fledge_geodesic_tests tests/fledge/geodesic.cpp)
    target_link_libraries(nemi_fledge_geodesic_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_geodesic COMMAND nemi_fledge_geodesic_tests)
    add_executable(nemi_fledge_grid_tests tests/fledge/grid.cpp)
    target_link_libraries(nemi_fledge_grid_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_grid COMMAND nemi_fledge_grid_tests)
    add_executable(nemi_fledge_noise_tests tests/fledge/noise.cpp)
    target_link_libraries(nemi_fledge_noise_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_noise COMMAND nemi_fledge_noise_tests)
    add_executable(nemi_fledge_big_number_tests tests/fledge/big_number.cpp)
    target_link_libraries(nemi_fledge_big_number_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_big_number COMMAND nemi_fledge_big_number_tests)
    add_executable(nemi_fledge_graphs_tests tests/fledge/graphs.cpp)
    target_link_libraries(nemi_fledge_graphs_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_graphs COMMAND nemi_fledge_graphs_tests)
    add_executable(nemi_fledge_zstd_tests tests/fledge/zstd.cpp)
    target_link_libraries(nemi_fledge_zstd_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_zstd COMMAND nemi_fledge_zstd_tests)
    add_executable(nemi_fledge_convex_tests tests/fledge/convex.cpp)
    target_link_libraries(nemi_fledge_convex_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_convex COMMAND nemi_fledge_convex_tests)
    add_executable(nemi_fledge_redact_tests tests/fledge/redact.cpp)
    target_link_libraries(nemi_fledge_redact_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_redact COMMAND nemi_fledge_redact_tests)
    add_executable(nemi_fledge_game_data_tests tests/fledge/game_data.cpp engine/data/JsonCompose.cpp engine/data/Json.cpp
        engine/core/Fixed.cpp)
    target_link_libraries(nemi_fledge_game_data_tests PRIVATE nemi_fledge)
    add_test(NAME fledge_game_data COMMAND nemi_fledge_game_data_tests)
    # nemi_fledge_test(name [sources...]): the CTest fledge_<name> from tests/fledge/<name>.cpp and the sources.
    function(nemi_fledge_test name)
        add_executable(nemi_fledge_${name}_tests tests/fledge/${name}.cpp ${ARGN})
        target_link_libraries(nemi_fledge_${name}_tests PRIVATE nemi_fledge)
        # The sums are of x86-64. Clang makes one operation of a*b+c on ARM, which rounds otherwise.
        if(NOT MSVC)
            target_compile_options(nemi_fledge_${name}_tests PRIVATE -ffp-contract=off)
        endif()
        add_test(NAME fledge_${name} COMMAND nemi_fledge_${name}_tests)
    endfunction()
    # Each area has its own file of tests, so that work on one does not meet work on another.
    file(GLOB _areas CONFIGURE_DEPENDS ${NEMI_FLEDGE_ROOT}/platform/cmake/fledge/*.cmake)
    foreach(_area IN LISTS _areas)
        include(${_area})
    endforeach()
endif()

# Puts the DLLs of Fledge code next to every program of the build that may need them. Call it after the last target.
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
    get_property(_dlls GLOBAL PROPERTY NEMI_FLEDGE_DLLS)
    if(NOT _folders)
        return()
    endif()
    foreach(_dll IN LISTS _dlls)
        string(REPLACE ":" ";" _dll ${_dll})
        list(GET _dll 1 _name)
        file(GENERATE OUTPUT ${CMAKE_BINARY_DIR}/fledge/deploy-${_name}-$<CONFIG>.cmake CONTENT
"foreach(folder IN ITEMS $<JOIN:$<REMOVE_DUPLICATES:${_folders}>, >)
    file(MAKE_DIRECTORY \"\${folder}\")
    file(COPY_FILE \"${CMAKE_BINARY_DIR}/fledge/${_name}.dll\" \"\${folder}/${_name}.dll\" ONLY_IF_DIFFERENT)
endforeach()
")
    endforeach()
endfunction()
