# Native modules are project code: their objects, the generated registry and every library they use belong to
# NEMI::native_modules, never to an engine target (the engine does not depend on libraries; docs/architecture-layers.md).
# Executables that host projects link it (nemi_native_link_hosts at the end of configuration); a module registers
# itself through nemi::game::NativeRegistrar, so a binary without modules simply has none.
if(NOT TARGET nemi_native_modules)
    add_library(nemi_native_modules INTERFACE)
    add_library(NEMI::native_modules ALIAS nemi_native_modules)
endif()
# LivePatch Stage 35 (docs/livepatch.md): desktop Debug hot reload. Each project module is also built as a shared
# library <build>/livepatch-modules/<id>.<ext> with the C ABI export (engine/game/NativeAbi.h), and host executables
# export their symbols so the library resolves engine functions from the running host.
# Web (livepatch-web-code): the opt-in dynamic Debug flavour builds <id>.wasm side modules instead.
option(NEMI_NATIVE_HOT_RELOAD "Debug: also build project native modules as hot-loadable shared libraries" OFF)
function(nemi_native_hot_library)
    cmake_parse_arguments(H "" "TARGET;ID;OUTPUT_DIRECTORY" "SOURCES" ${ARGN})
    if(EMSCRIPTEN)
        # A WebAssembly side module: engine symbols come from the -sMAIN_MODULE=1 game at dlopen. No debug info, so a
        # module stays far below the 8 MiB browsers compile synchronously on the main thread.
        add_executable(${H_TARGET} ${H_SOURCES})
        target_include_directories(${H_TARGET} PRIVATE "${NEMI_NATIVE_ENGINE_ROOT}")
        target_compile_features(${H_TARGET} PRIVATE cxx_std_20)
        target_compile_definitions(${H_TARGET} PRIVATE NEMI_NATIVE_HOT=1)
        target_compile_options(${H_TARGET} PRIVATE -g0 -fvisibility=hidden)
        target_link_options(${H_TARGET} PRIVATE -sSIDE_MODULE=1 -g0)
        set_target_properties(${H_TARGET} PROPERTIES OUTPUT_NAME "${H_ID}" SUFFIX ".wasm"
            RUNTIME_OUTPUT_DIRECTORY "${H_OUTPUT_DIRECTORY}")
        return()
    endif()
    add_library(${H_TARGET} MODULE ${H_SOURCES})
    target_include_directories(${H_TARGET} PRIVATE "${NEMI_NATIVE_ENGINE_ROOT}")
    target_compile_features(${H_TARGET} PRIVATE cxx_std_20)
    target_compile_definitions(${H_TARGET} PRIVATE NEMI_NATIVE_HOT=1)
    set_target_properties(${H_TARGET} PROPERTIES OUTPUT_NAME "${H_ID}" PREFIX "" POSITION_INDEPENDENT_CODE ON
        CXX_VISIBILITY_PRESET hidden LIBRARY_OUTPUT_DIRECTORY "${H_OUTPUT_DIRECTORY}")
    if(APPLE)
        target_link_options(${H_TARGET} PRIVATE "LINKER:-undefined,dynamic_lookup")
    endif()
endfunction()
# Web dynamic flavour: link a -sMAIN_MODULE=1 executable with every static archive named once
# (platform/cmake/link_archives_once.py).
function(nemi_link_archives_once target)
    find_package(Python3 COMPONENTS Interpreter QUIET)
    set(py python3)
    if(Python3_EXECUTABLE)
        set(py "${Python3_EXECUTABLE}")
    endif()
    set_property(TARGET ${target} PROPERTY RULE_LAUNCH_LINK
        "${py} ${NEMI_NATIVE_ENGINE_ROOT}/platform/cmake/link_archives_once.py")
endfunction()
# Native module authors call this from <project>/native/CMakeLists.txt.
function(nemi_native_module)
    cmake_parse_arguments(M "" "ID;VERSION;ENTRY" "SOURCES" ${ARGN})
    if(M_UNPARSED_ARGUMENTS OR NOT M_ID MATCHES "^[a-z][a-z0-9_]*$" OR
       NOT M_ENTRY MATCHES "^[A-Za-z_][A-Za-z0-9_]*$" OR NOT M_SOURCES OR
       NOT M_VERSION MATCHES "^[1-9][0-9]*$" OR M_VERSION GREATER 4294967295)
        message(FATAL_ERROR "nemi_native_module requires ID (lowercase identifier), VERSION (uint32), ENTRY (global factory), SOURCES")
    endif()
    get_property(ids GLOBAL PROPERTY NEMI_NATIVE_IDS)
    get_property(entries GLOBAL PROPERTY NEMI_NATIVE_ENTRIES)
    if(M_ID IN_LIST ids OR M_ENTRY IN_LIST entries)
        message(FATAL_ERROR "Duplicate native module ID or ENTRY: ${M_ID} / ${M_ENTRY}")
    endif()
    set_property(GLOBAL APPEND PROPERTY NEMI_NATIVE_IDS "${M_ID}")
    set_property(GLOBAL APPEND PROPERTY NEMI_NATIVE_ENTRIES "${M_ENTRY}")
    add_library(nemi_native_${M_ID} OBJECT ${M_SOURCES})
    target_include_directories(nemi_native_${M_ID} PRIVATE "${NEMI_NATIVE_ENGINE_ROOT}")
    target_compile_features(nemi_native_${M_ID} PRIVATE cxx_std_20)
    set_target_properties(nemi_native_${M_ID} PROPERTIES POSITION_INDEPENDENT_CODE ON)
    # Protected build: NEMI_OBF(...) in the module hides marked strings / constants (engine/core/Obfuscate.h).
    if(NEMI_PROTECT_OBF_SEED)
        target_compile_definitions(nemi_native_${M_ID} PRIVATE NEMI_OBFUSCATE=1 "NEMI_OBF_SEED=${NEMI_PROTECT_OBF_SEED}ull")
    endif()
    target_sources(nemi_native_modules INTERFACE $<TARGET_OBJECTS:nemi_native_${M_ID}>)
    if(NEMI_NATIVE_HOT_RELOAD AND NOT ANDROID AND NOT IOS)
        nemi_native_hot_library(TARGET nemi_native_${M_ID}_hot ID ${M_ID}
            OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/livepatch-modules" SOURCES ${M_SOURCES})
    endif()
    set_property(GLOBAL APPEND_STRING PROPERTY NEMI_NATIVE_DECLS
        "std::unique_ptr<nemi::game::NativeModule> ${M_ENTRY}();\n")
    set_property(GLOBAL APPEND_STRING PROPERTY NEMI_NATIVE_DEFS
        "    {\"${M_ID}\", ${M_VERSION}u, &::${M_ENTRY}},\n")
endfunction()
# Links libraries into a native module: its objects get their usage requirements (include dirs, defines) and
# NEMI::native_modules, which carries the module's objects into every host executable, links them for the final link.
#   nemi_native_link(ID <id> LIBRARIES nemi_net nemi_plugins ...)
function(nemi_native_link)
    cmake_parse_arguments(L "" "ID" "LIBRARIES" ${ARGN})
    if(NOT L_ID OR NOT TARGET nemi_native_${L_ID})
        message(FATAL_ERROR "nemi_native_link: ID of a module declared with nemi_native_module")
    endif()
    target_link_libraries(nemi_native_${L_ID} PRIVATE ${L_LIBRARIES})
    target_link_libraries(nemi_native_modules INTERFACE ${L_LIBRARIES})
endfunction()
# protobuf messages + gRPC client stubs of the module's own .proto files (docs/grpc.md), linked with nemi_grpc:
#   nemi_native_use_grpc(ID <id> IMPORT_ROOT <dir> PROTOS a.proto b.proto [NO_STUBS])
function(nemi_native_use_grpc)
    cmake_parse_arguments(G "NO_STUBS" "ID;IMPORT_ROOT" "PROTOS" ${ARGN})
    if(NOT G_ID OR NOT TARGET nemi_native_${G_ID})
        message(FATAL_ERROR "nemi_native_use_grpc: ID of a module declared with nemi_native_module")
    endif()
    if(NOT TARGET nemi_grpc OR NOT COMMAND nemi_protobuf_generate)
        message(FATAL_ERROR "nemi_native_use_grpc: this engine build has no gRPC client (engine/grpc)")
    endif()
    if(G_PROTOS)
        set(stubs GRPC)
        if(G_NO_STUBS)
            set(stubs)
        endif()
        nemi_protobuf_generate(TARGET nemi_native_${G_ID} ${stubs} IMPORT_ROOT "${G_IMPORT_ROOT}" PROTOS ${G_PROTOS})
    endif()
    nemi_native_link(ID ${G_ID} LIBRARIES nemi_grpc)
endfunction()
set(NEMI_NATIVE_ENGINE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}")
add_library(nemi_native_registry STATIC "${NEMI_NATIVE_ENGINE_ROOT}/engine/game/NativeRegistry.cpp")
target_include_directories(nemi_native_registry PUBLIC "${NEMI_NATIVE_ENGINE_ROOT}")
target_compile_features(nemi_native_registry PUBLIC cxx_std_20)
target_link_libraries(nemi_native_modules INTERFACE nemi_native_registry)
target_link_libraries(nemi_game PUBLIC nemi_native_registry)
set(NEMI_NATIVE_DIR "" CACHE PATH "Native module source directory; empty uses <content>/native")
set(_nemi_pending_native_dir "")
set(_native_dir "${NEMI_NATIVE_DIR}")
if(NOT _native_dir)
    set(_native_dir "${NEMI_CONTENT_DIR}/native")
    # Exported builds keep sources beside the engine; Android content is in assets/.
    if(NOT EXISTS "${_native_dir}/CMakeLists.txt" AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/native/CMakeLists.txt")
        set(_native_dir "${CMAKE_CURRENT_SOURCE_DIR}/native")
    endif()
elseif(NOT EXISTS "${_native_dir}/CMakeLists.txt")
    # Only an exact project binding can wait for headless AUTO to validate
    # every native input and map. Other explicit directories still fail here.
    if(NEMI_BUILD_HEADLESS AND _native_dir STREQUAL "${NEMI_CONTENT_DIR}/native"
       AND (EXISTS "${_native_dir}/project_native.fdg" OR EXISTS "${_native_dir}/project_ai.fdg"))
        set(_nemi_pending_native_dir "${_native_dir}")
    else()
        message(FATAL_ERROR "NEMI_NATIVE_DIR has no CMakeLists.txt: ${_native_dir}")
    endif()
endif()
# The project's native/CMakeLists.txt is loaded by nemi_native_configure(), which the engine's top-level
# CMakeLists calls at its end: every engine target (nemi_net, nemi_grpc, nemi_plugins, the meta client,
# server libraries ...) and nemi_protobuf_generate exist by then, so a module may use them directly.
macro(nemi_native_configure)
if(EXISTS "${_native_dir}/CMakeLists.txt")
    add_subdirectory("${_native_dir}" "${CMAKE_CURRENT_BINARY_DIR}/native")
endif()
get_property(_decls GLOBAL PROPERTY NEMI_NATIVE_DECLS)
get_property(_defs GLOBAL PROPERTY NEMI_NATIVE_DEFS)
if(_nemi_pending_native_dir)
    get_property(_verified_project DIRECTORY PROPERTY NEMI_HEADLESS_DATA_PROJECT)
    if(_defs OR NOT _native_dir STREQUAL _nemi_pending_native_dir OR EXISTS "${_native_dir}/CMakeLists.txt")
        message(FATAL_ERROR "The Fledge-only native directory conflicts with C++ modules or changed during configuration")
    elseif(NOT _verified_project OR NOT TARGET nemi_headless_data_check)
        message(FATAL_ERROR "NEMI_NATIVE_DIR has no CMakeLists.txt: ${_nemi_pending_native_dir}. A Fledge-only directory requires verified headless AUTO.")
    endif()
endif()
# The gameplay implementation owns the registrar regardless of project modules.
target_sources(nemi_game PRIVATE "${NEMI_NATIVE_ENGINE_ROOT}/engine/game/Native.cpp")
# An empty project needs no translation unit or static initializer. In particular,
# a render-only program must never acquire an empty registrar dependency.
if(_defs)
    # Multiple dependent executables compile this source. Create it at configure time
    # so Ninja does not attach its generation to any one of those executables.
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/gen/NativeRegistry.cpp" CONTENT
    "#include \"engine/game/Native.h\"\n${_decls}
    namespace {
    // Explicit references prevent dead stripping of the module objects.
    const nemi::game::NativeRegistrar nemiNativeRegistrar({
    ${_defs}});
    }
    " @ONLY)
    target_sources(nemi_native_modules INTERFACE "${CMAKE_CURRENT_BINARY_DIR}/gen/NativeRegistry.cpp")
    target_include_directories(nemi_native_modules INTERFACE "${NEMI_NATIVE_ENGINE_ROOT}")
else()
    # Reconfiguring a reused cache for an empty project must discard the old generated registry.
    file(REMOVE "${CMAKE_CURRENT_BINARY_DIR}/gen/NativeRegistry.cpp")
endif()
if(NEMI_BUILD_TESTS)
    add_executable(nemi_native_registry_link_test
        "${NEMI_NATIVE_ENGINE_ROOT}/tests/native_registry_link.cpp")
    target_link_libraries(nemi_native_registry_link_test PRIVATE nemi_native_registry)
    add_test(NAME native_registry_link COMMAND nemi_native_registry_link_test)
    set_tests_properties(native_registry_link PROPERTIES LABELS "Architecture")
endif()
# Every executable of this build that links a game host gets the project's modules (deferred to the end of the
# top-level CMakeLists, so executables declared later are included too).
cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL nemi_native_link_hosts "${CMAKE_SOURCE_DIR}")
endmacro()

# Only actual gameplay-host targets (all link nemi_game, directly or transitively).
# nemi_runtime / nemi_client_runtime are shared renderer/platform libraries:
# geometry previews, VIVID tools and scene-only clients must not register game modules.
set(NEMI_NATIVE_HOSTS nemi_game nemi_game_view nemi_net_game nemi_authority nemi_editor_core nemi_hosted_client
    CACHE INTERNAL "Targets whose direct users are project hosts (they receive NEMI::native_modules)")
function(nemi_native_link_hosts dir)
    get_property(targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(t IN LISTS targets)
        get_target_property(type ${t} TYPE)
        if(type STREQUAL "EXECUTABLE")
            get_target_property(links ${t} LINK_LIBRARIES)
            foreach(h IN LISTS NEMI_NATIVE_HOSTS)
                if(links AND h IN_LIST links)
                    target_link_libraries(${t} PRIVATE nemi_native_modules)
                    if(NEMI_NATIVE_HOT_RELOAD)
                        set_target_properties(${t} PROPERTIES ENABLE_EXPORTS ON)
                    endif()
                    break()
                endif()
            endforeach()
        endif()
    endforeach()
    get_property(subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
    foreach(d IN LISTS subdirs)
        nemi_native_link_hosts("${d}")
    endforeach()
endfunction()
