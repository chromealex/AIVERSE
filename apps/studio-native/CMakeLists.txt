# Completely separate, opt-in executable, no ImGui editor source files.
# OBJCXX was enabled by the root CMakeLists before creating targets.
# The sidecar metadata files are authoritative. This SQLite database is a
# regenerable local GUID index; no data is migrated into the game runtime.
# Shared host (StudioHost) + one thin shell per OS: mac/ (Cocoa, WKWebView, Metal), win/ (Win32, WebView2, Vulkan).
# Shared terrain preview headers expose Caverns collision value types.
include_directories("${PROJECT_SOURCE_DIR}/third_party/box3d/include")
set(NEMI_STUDIO_SOURCES StudioHost.cpp StudioScene.cpp StudioGameSurface.cpp StudioFacialGpuPreview.cpp
    StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp StudioPreviewRenderer.cpp
    StudioTelemetry.cpp)   # Device Telemetry window: collection server reader
# GCC's Release optimizer can exceed the memory available for a single
# translation unit in the project Studio build. Keep these large dispatch
# and preview files buildable on an 8 GiB Linux host.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set_property(SOURCE StudioHost.cpp StudioScene.cpp StudioSession.cpp APPEND PROPERTY
        COMPILE_OPTIONS "$<$<CONFIG:Release>:-O1;--param=ggc-min-expand=20;--param=ggc-min-heapsize=32768>")
endif()
# The HTML5 bundle is rebuilt by the Studio build whenever apps/studio-web changes (needs npm); without this the staged
# UI silently stays at the last manual `npm run build`. -DNEMI_STUDIO_WEB_BUILD=OFF stages a prebuilt bundle as is.
# Windows: npm.cmd first. The extensionless `npm` next to it is a POSIX shell script that execute_process cannot run
# ("Abnormal exit", release.yml engine-windows on v4.1.0).
if(WIN32)
    find_program(NEMI_NPM NAMES npm.cmd npm)
else()
    find_program(NEMI_NPM NAMES npm npm.cmd)
endif()
if(NEMI_NPM)
    set(_nemi_web_build_default ON)
else()
    set(_nemi_web_build_default OFF)
endif()
option(NEMI_STUDIO_WEB_BUILD "Rebuild apps/studio-web into NEMI_STUDIO_WEB_DIST when its sources change" ${_nemi_web_build_default})
if(NEMI_STUDIO_WEB_BUILD)
    if(NOT NEMI_NPM)
        message(FATAL_ERROR "NEMI_STUDIO_WEB_BUILD needs npm (Node.js); install it or pass -DNEMI_STUDIO_WEB_BUILD=OFF")
    endif()
    set(_nemi_web "${PROJECT_SOURCE_DIR}/apps/studio-web")
    file(GLOB_RECURSE _nemi_web_sources CONFIGURE_DEPENDS "${_nemi_web}/src/*")
    set(_nemi_web_stamp "${CMAKE_CURRENT_BINARY_DIR}/studio-web-bundle.stamp")
    add_custom_command(OUTPUT "${_nemi_web_stamp}"
        COMMAND "${CMAKE_COMMAND}" "-Dweb=${_nemi_web}" "-Dnpm=${NEMI_NPM}" "-Dout=${NEMI_STUDIO_WEB_DIST}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/BuildWebAssets.cmake"
        COMMAND "${CMAKE_COMMAND}" -E touch "${_nemi_web_stamp}"
        DEPENDS ${_nemi_web_sources} "${_nemi_web}/index.html" "${_nemi_web}/package.json"
                "${_nemi_web}/vite.config.ts" "${_nemi_web}/tsconfig.json" "${CMAKE_CURRENT_SOURCE_DIR}/BuildWebAssets.cmake"
        COMMENT "Building the Studio HTML5 bundle (apps/studio-web)"
        VERBATIM)
    add_custom_target(nemi_studio_web_bundle DEPENDS "${_nemi_web_stamp}")
elseif(NOT EXISTS "${NEMI_STUDIO_WEB_DIST}/index.html")
    message(FATAL_ERROR "HTML5 bundle missing: build apps/studio-web (npm run build) or set NEMI_STUDIO_WEB_DIST")
endif()
# Python the packaged Studio runs for Plugin Manager (tools/pkg next to tools/studio-plugins). Every module
# nemi_pkg.py or manager.py imports must be listed: tests/studio_plugins/bundle_tools.py stages exactly these lists
# (read from this file) and imports them in isolation.
set(NEMI_STUDIO_PKG_TOOLS nemi_pkg.py nemi_signing.py asset_packs.py)
set(NEMI_STUDIO_PLUGIN_TOOLS manager.py catalog.json verified-authors.json)
list(TRANSFORM NEMI_STUDIO_PKG_TOOLS PREPEND "${PROJECT_SOURCE_DIR}/tools/pkg/" OUTPUT_VARIABLE STUDIO_PKG_TOOL_FILES)
list(TRANSFORM NEMI_STUDIO_PLUGIN_TOOLS PREPEND "${PROJECT_SOURCE_DIR}/tools/studio-plugins/" OUTPUT_VARIABLE STUDIO_PLUGIN_TOOL_FILES)
set(STUDIO_CAPTION_FONT "${PROJECT_SOURCE_DIR}/engine/assets/fonts/ui.ttf" "${PROJECT_SOURCE_DIR}/engine/assets/fonts/LICENSE-ui.txt")
set(STUDIO_NATURE_TEXTURES
    "${PROJECT_SOURCE_DIR}/engine/assets/fx/physis/flame_16x4.png"
    "${PROJECT_SOURCE_DIR}/engine/assets/fx/physis/smoke_8x8.png"
    "${PROJECT_SOURCE_DIR}/engine/assets/fx/physis/LICENSE-fx.txt")
if(WIN32)
    list(APPEND NEMI_STUDIO_SOURCES ../editor/EditorSpeech.cpp)
    include(win/StudioWindows.cmake)
elseif(NEMI_PLATFORM STREQUAL "linux")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK_STUDIO REQUIRED IMPORTED_TARGET webkit2gtk-4.1>=2.40)
    find_package(SQLite3 REQUIRED)
    if(NOT TARGET nemi_gfx_vulkan)
        message(FATAL_ERROR "Linux Studio requires NEMI_VULKAN=ON")
    endif()
    add_executable(nemi_studio linux/Main.cpp ../editor/EditorSpeech.cpp ${NEMI_STUDIO_SOURCES})
    target_include_directories(nemi_studio PRIVATE "${PROJECT_SOURCE_DIR}")
    target_compile_definitions(nemi_studio PRIVATE NEMI_STUDIO_SOURCE_DIR="${NEMI_BAKED_SOURCE_DIR}")
    target_link_libraries(nemi_studio PRIVATE PkgConfig::GTK_STUDIO nemi_hosted_client SQLite::SQLite3
        nemi_lua nemi_editor_core nemi_runtime nemi_fx nemi_game_view nemi_gfx_vulkan
        NEMI::vivid_human NEMI::libraries)
    target_sources(nemi_studio PRIVATE $<TARGET_OBJECTS:nemi_runtime>)
    set_target_properties(nemi_studio PROPERTIES OUTPUT_NAME NemiStudio)
    add_custom_target(nemi_studio_web_assets
        COMMAND "${CMAKE_COMMAND}" "-Dsource=${NEMI_STUDIO_WEB_DIST}" "-Ddestination=$<TARGET_FILE_DIR:nemi_studio>/studio-web" -P "${CMAKE_CURRENT_SOURCE_DIR}/StageWebAssets.cmake"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:nemimcp>" "$<TARGET_FILE_DIR:nemi_studio>/$<TARGET_FILE_NAME:nemimcp>"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:nemi_studio>/tools/studio-plugins" "$<TARGET_FILE_DIR:nemi_studio>/tools/pkg"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_PKG_TOOL_FILES} "$<TARGET_FILE_DIR:nemi_studio>/tools/pkg"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_PLUGIN_TOOL_FILES} "$<TARGET_FILE_DIR:nemi_studio>/tools/studio-plugins"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:nemi_studio>/engine/fx/physis" "$<TARGET_FILE_DIR:nemi_studio>/engine/fonts"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_NATURE_TEXTURES} "$<TARGET_FILE_DIR:nemi_studio>/engine/fx/physis"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_CAPTION_FONT} "$<TARGET_FILE_DIR:nemi_studio>/engine/fonts"
        DEPENDS nemimcp
        VERBATIM)
    add_dependencies(nemi_studio nemi_studio_web_assets)
else()
    find_package(SQLite3 REQUIRED)
    add_executable(nemi_studio MACOSX_BUNDLE mac/Main.mm mac/StudioAssetSchemeHandler.mm ../editor/EditorSpeech_mac.mm ${NEMI_STUDIO_SOURCES})
    target_include_directories(nemi_studio PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio PRIVATE nemi_hosted_client SQLite::SQLite3 nemi_lua nemi_editor_core nemi_runtime nemi_fx nemi_game_view NEMI::vivid_human NEMI::libraries "-framework Cocoa" "-weak_framework ScreenCaptureKit" "-framework WebKit" "-framework AVFoundation" "-framework Speech")
    target_sources(nemi_studio PRIVATE $<TARGET_OBJECTS:nemi_runtime>)
    target_compile_definitions(nemi_studio PRIVATE NEMI_STUDIO_SOURCE_DIR="${NEMI_BAKED_SOURCE_DIR}")
    set_source_files_properties(mac/Main.mm mac/StudioAssetSchemeHandler.mm ../editor/EditorSpeech_mac.mm PROPERTIES COMPILE_FLAGS "-fobjc-arc")
    set(NEMI_STUDIO_BUNDLE_ID "software.nemi.studio.html5" CACHE STRING "Studio application bundle identifier")
    set_target_properties(nemi_studio PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/mac/StudioInfo.plist.in"
        OUTPUT_NAME NemiStudioHTML5
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "${NEMI_STUDIO_BUNDLE_ID}")
    if(EXISTS "${NEMI_STUDIO_WEB_DIST}/index.html" OR NEMI_STUDIO_WEB_BUILD)
        # Run even when only frontend assets changed. CMake 3.22 uses CMP0112
        # NEW, so TARGET_BUNDLE_CONTENT_DIR does not introduce a reverse dependency.
        add_custom_target(nemi_studio_web_assets
            COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/MacOS"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:nemimcp>" "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/MacOS/$<TARGET_FILE_NAME:nemimcp>"
            COMMAND "${CMAKE_COMMAND}" "-Dsource=${NEMI_STUDIO_WEB_DIST}" "-Ddestination=$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/studio-web" -P "${CMAKE_CURRENT_SOURCE_DIR}/StageWebAssets.cmake"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/tools/studio-plugins" "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/tools/pkg"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_PKG_TOOL_FILES} "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/tools/pkg"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_PLUGIN_TOOL_FILES} "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/tools/studio-plugins"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/engine/fx/physis"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_NATURE_TEXTURES} "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/engine/fx/physis"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/engine/fonts"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${STUDIO_CAPTION_FONT} "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Resources/engine/fonts"
            VERBATIM)
        add_dependencies(nemi_studio nemi_studio_web_assets)
    else()
        message(FATAL_ERROR "HTML5 bundle missing: build on BUILD_VOLUME and set NEMI_STUDIO_WEB_DIST")
    endif()
endif()
if(TARGET nemi_studio_web_bundle)
    add_dependencies(nemi_studio_web_assets nemi_studio_web_bundle)
endif()
if(TARGET nemi_studio)
    if(TARGET nemi_authority_worker)
        add_custom_target(nemi_studio_authority_worker
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:nemi_studio>"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:nemi_actor_server>" "$<TARGET_FILE_DIR:nemi_studio>/$<TARGET_FILE_NAME:nemi_actor_server>"
            DEPENDS nemi_actor_server VERBATIM)
        add_dependencies(nemi_studio nemi_studio_authority_worker)
    endif()
    option(NEMI_STUDIO_MARKUP_LOCAL_OBJECT "Native-confirmed local MARKUP Object transaction (Debug only)" ON)
    if(NEMI_STUDIO_MARKUP_LOCAL_OBJECT)
        target_compile_definitions(nemi_studio PRIVATE NEMI_STUDIO_MARKUP_LOCAL_OBJECT=1)
    endif()
    find_package(Git QUIET)
    set(markup_identity_header "${CMAKE_CURRENT_BINARY_DIR}/StudioMarkupBuildIdentity.generated.h")
    add_custom_target(nemi_studio_markup_identity
        COMMAND "${CMAKE_COMMAND}" "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}"
            "-DSOURCE_ROOT=${PROJECT_SOURCE_DIR}" "-DOUTPUT_HEADER=${markup_identity_header}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/StudioMarkupBuildIdentity.cmake"
        BYPRODUCTS "${markup_identity_header}"
        VERBATIM)
    add_dependencies(nemi_studio nemi_studio_markup_identity)
    target_include_directories(nemi_studio PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
    if(TARGET nemibuild)
        add_custom_target(nemi_studio_build_tool
            COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:nemi_studio>"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:nemibuild>"
                "$<TARGET_FILE_DIR:nemi_studio>/$<TARGET_FILE_NAME:nemibuild>"
            DEPENDS nemibuild
            VERBATIM)
        add_dependencies(nemi_studio nemi_studio_build_tool)
    endif()
    if(TARGET nemi_client)
        # Dev fallback to the build tree's client; release packages (NEMI_PORTABLE_PATHS) use only the bundled
        # Helpers/NemiGame.app, so no build path is compiled in.
        if(NOT NEMI_PORTABLE_PATHS)
            target_compile_definitions(nemi_studio PRIVATE NEMI_STUDIO_GAME_CLIENT="$<TARGET_FILE:nemi_client>")
        endif()
        add_dependencies(nemi_studio nemi_client)
        if(APPLE)
            add_custom_target(nemi_studio_game_player
                COMMAND "${CMAKE_COMMAND}" -E copy_directory "$<TARGET_BUNDLE_DIR:nemi_client>"
                    "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Helpers/NemiGame.app"
                COMMAND "${CMAKE_COMMAND}" -E copy_directory "${NEMI_ENGINE_ASSETS}"
                    "$<TARGET_BUNDLE_CONTENT_DIR:nemi_studio>/Helpers/NemiGame.app/Contents/Resources/content/engine"
                DEPENDS nemi_client
                VERBATIM)
            add_dependencies(nemi_studio nemi_studio_game_player)
        elseif(NEMI_PLATFORM MATCHES "^(linux|windows)$")
            if(WIN32)
                set(studio_player_name NemiGame.exe)
            else()
                set(studio_player_name nemi_client)
            endif()
            add_custom_target(nemi_studio_game_player
                COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:nemi_studio>"
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:nemi_client>"
                    "$<TARGET_FILE_DIR:nemi_studio>/${studio_player_name}"
                COMMAND "${CMAKE_COMMAND}" -E copy_directory "${NEMI_ENGINE_ASSETS}"
                    "$<TARGET_FILE_DIR:nemi_studio>/content/engine"
                DEPENDS nemi_client
                VERBATIM)
            add_dependencies(nemi_studio nemi_studio_game_player)
        endif()
    endif()
    target_sources(nemi_studio PRIVATE ../actor/client.cpp)
    target_compile_definitions(nemi_studio PRIVATE NEMI_SOURCE_DIR="${NEMI_BAKED_SOURCE_DIR}")
    target_link_libraries(nemi_studio PRIVATE nemi_ui nemi_authority nemi_render2d nemi_roads_view nemi_pack NEMI::MotionWeave NEMI::View)
endif()
# Portable Studio image codec contract: compile the actual private stb
# implementation using diagnostics as errors, not a globally disabled -W
# category. Exercise real lossless PNG and lossy JPEG memory roundtrips.
if(NEMI_BUILD_TESTS)
    add_executable(nemi_studio_image_codecs_tests
        tests/StudioImageCodecsWarningTests.cpp)
    target_include_directories(nemi_studio_image_codecs_tests
        PRIVATE "${PROJECT_SOURCE_DIR}")
    target_compile_options(nemi_studio_image_codecs_tests PRIVATE
        $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Werror=unused-function>
        $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Werror=missing-field-initializers>
        $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Werror=deprecated-declarations>)
    add_test(NAME studio_image_codecs COMMAND nemi_studio_image_codecs_tests)
    set_tests_properties(studio_image_codecs PROPERTIES LABELS "EDITOR;TOOLS"
        PASS_REGULAR_EXPRESSION "Studio image codecs PASS"
        FAIL_REGULAR_EXPRESSION "Studio image codecs FAIL")
endif()

# Files, journals and links of a project, without a window.
if(NEMI_BUILD_TESTS AND NOT WIN32)
    add_executable(nemi_studio_asset_transfer_tests tests/StudioAssetTransferTests.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_asset_transfer_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_asset_transfer_tests PRIVATE SQLite::SQLite3 nemi_editor_core)
    add_test(NAME studio_asset_transfers COMMAND nemi_studio_asset_transfer_tests)
    set_tests_properties(studio_asset_transfers PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_move_journal_tests tests/StudioMoveJournalTests.cpp)
    target_include_directories(nemi_studio_move_journal_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_move_journal_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_move_journal COMMAND nemi_studio_move_journal_tests)
    set_tests_properties(studio_move_journal PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_asset_catalog_tests tests/StudioAssetCatalogTests.cpp StudioAssetCatalog.cpp)
    target_include_directories(nemi_studio_asset_catalog_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_asset_catalog_tests PRIVATE SQLite::SQLite3 nemi_editor_core)
    add_test(NAME studio_asset_catalog COMMAND nemi_studio_asset_catalog_tests)
    set_tests_properties(studio_asset_catalog PROPERTIES LABELS "EDITOR")
endif()

# Linked native preview acceptance on the same production Scene and RHI.
if(NEMI_BUILD_TESTS AND (APPLE OR (NEMI_PLATFORM STREQUAL "linux" AND TARGET nemi_gfx_vulkan)))
    add_executable(nemi_studio_preview_gpu_tests
        tests/StudioPreviewSessionsGpuTests.cpp StudioPreviewRenderer.cpp StudioScene.cpp
        StudioFacialGpuPreview.cpp StudioAssetCatalog.cpp)
    target_include_directories(nemi_studio_preview_gpu_tests PRIVATE
        "${PROJECT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/third_party/box3d/include")
    target_link_libraries(nemi_studio_preview_gpu_tests PRIVATE nemi_ui nemi_audio
        SQLite::SQLite3 nemi_editor_core nemi_runtime nemi_fx nemi_game_view
        NEMI::vivid_human NEMI::libraries)
    target_sources(nemi_studio_preview_gpu_tests PRIVATE $<TARGET_OBJECTS:nemi_runtime>)
    if(APPLE)
        target_link_libraries(nemi_studio_preview_gpu_tests PRIVATE "-framework Cocoa")
        set(_studio_preview_gpu_backend Metal)
    else()
        target_link_libraries(nemi_studio_preview_gpu_tests PRIVATE nemi_gfx_vulkan)
        set(_studio_preview_gpu_backend Vulkan)
    endif()
    add_test(NAME studio_preview_gpu COMMAND nemi_studio_preview_gpu_tests
        "${CMAKE_CURRENT_BINARY_DIR}/preview-gpu-captures")
    set_tests_properties(studio_preview_gpu PROPERTIES
        LABELS "EDITOR;GPU;${_studio_preview_gpu_backend}" RUN_SERIAL TRUE TIMEOUT 360
        PASS_REGULAR_EXPRESSION "Studio independent native GPU preview PASS"
        FAIL_REGULAR_EXPRESSION "Studio independent native GPU preview FAIL")
endif()

# Tests of the code that all desktop systems share; they need no window.
if(NEMI_BUILD_TESTS AND NOT WIN32)
    add_executable(nemi_studio_building_topology_tests tests/StudioBuildingTopologyTests.cpp)
    target_include_directories(nemi_studio_building_topology_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_building_topology_tests PRIVATE nemi_editor_core NEMI::libraries)
    add_test(NAME studio_building_topology COMMAND nemi_studio_building_topology_tests "${PROJECT_SOURCE_DIR}")
    set_tests_properties(studio_building_topology PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_render_lighting_tests tests/StudioRenderLightingTests.cpp StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_render_lighting_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_render_lighting_tests PRIVATE nemi_lua nemi_editor_core SQLite::SQLite3)
    add_test(NAME studio_render_lighting COMMAND nemi_studio_render_lighting_tests "${CMAKE_CURRENT_BINARY_DIR}/render-lighting-fixture")
    set_tests_properties(studio_render_lighting PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_inspector_tests tests/StudioInspectorTests.cpp StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_inspector_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_inspector_tests PRIVATE nemi_lua nemi_editor_core SQLite::SQLite3)
    add_test(NAME studio_inspector COMMAND nemi_studio_inspector_tests "${CMAKE_CURRENT_BINARY_DIR}/inspector-fixture")
    set_tests_properties(studio_inspector PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_map_properties_tests tests/StudioMapPropertiesTests.cpp StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_map_properties_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_map_properties_tests PRIVATE nemi_lua nemi_editor_core SQLite::SQLite3)
    add_test(NAME studio_map_properties COMMAND nemi_studio_map_properties_tests "${CMAKE_CURRENT_BINARY_DIR}/map-properties-fixture")
    set_tests_properties(studio_map_properties PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_human_appearance_session_tests tests/StudioHumanLookSessionTests.cpp StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_human_appearance_session_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_human_appearance_session_tests PRIVATE nemi_lua nemi_editor_core SQLite::SQLite3)
    add_test(NAME studio_human_appearance_session COMMAND nemi_studio_human_appearance_session_tests)
    set_tests_properties(studio_human_appearance_session PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_liqua_session_tests tests/StudioLiquaTests.cpp StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_liqua_session_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_liqua_session_tests PRIVATE nemi_lua nemi_editor_core SQLite::SQLite3 nemi_vivid_human nemi_modeling)
    add_test(NAME studio_liqua_session COMMAND nemi_studio_liqua_session_tests)
    set_tests_properties(studio_liqua_session PROPERTIES LABELS "EDITOR;LIQUA" TIMEOUT 90)
    add_executable(nemi_studio_human_creator_tests tests/StudioHumanCreatorTests.cpp)
    target_include_directories(nemi_studio_human_creator_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_human_creator COMMAND nemi_studio_human_creator_tests)
    set_tests_properties(studio_human_creator PROPERTIES LABELS "EDITOR" PASS_REGULAR_EXPRESSION "studio human creator PASS")
    add_executable(nemi_studio_content_tests tests/StudioContentDirectoryTests.cpp)
    target_include_directories(nemi_studio_content_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_content_directory COMMAND nemi_studio_content_tests)
    set_tests_properties(studio_content_directory PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_session_tests tests/StudioSessionTests.cpp StudioSession.cpp StudioHumanCreator.cpp StudioAssetCatalog.cpp StudioAssetTransfers.cpp)
    target_include_directories(nemi_studio_session_tests PRIVATE "${PROJECT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/third_party/box3d/include")
    target_link_libraries(nemi_studio_session_tests PRIVATE nemi_lua nemi_editor_core SQLite::SQLite3)
    add_executable(nemi_studio_fps_lighting_contract_tests tests/StudioActorLightingContractTests.cpp)
    target_include_directories(nemi_studio_fps_lighting_contract_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_fps_lighting_contract_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_fps_lighting_contract COMMAND nemi_studio_fps_lighting_contract_tests)
    set_tests_properties(studio_fps_lighting_contract PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_fps_lighting_document_tests tests/StudioActorLightingDocumentTests.cpp)
    target_include_directories(nemi_studio_fps_lighting_document_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_fps_lighting_document_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_fps_lighting_document COMMAND nemi_studio_fps_lighting_document_tests)
    set_tests_properties(studio_fps_lighting_document PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_light_preview_math_tests tests/StudioLightPreviewMathTests.cpp)
    target_include_directories(nemi_studio_light_preview_math_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_light_preview_math_tests PRIVATE nemi_editor_core nemi_game_view)
    add_test(NAME studio_light_preview_math COMMAND nemi_studio_light_preview_math_tests)
    set_tests_properties(studio_light_preview_math PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_authored_lights_tests tests/StudioAuthoredLightsTests.cpp)
    target_include_directories(nemi_studio_authored_lights_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_authored_lights_tests PRIVATE nemi_editor_core nemi_game_view)
    add_test(NAME studio_authored_lights COMMAND nemi_studio_authored_lights_tests)
    set_tests_properties(studio_authored_lights PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_pbr_adapter_tests tests/StudioPbrMaterialPreviewTests.cpp)
    target_include_directories(nemi_studio_pbr_adapter_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_pbr_adapter_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_pbr_adapter COMMAND nemi_studio_pbr_adapter_tests)
    set_tests_properties(studio_pbr_adapter PROPERTIES LABELS "EDITOR")
    # Project Asset GUID + typed facial input bridge; GPU acceptance is
    # tested separately from this portable binding contract.
    add_executable(nemi_studio_facial_preview_binding_tests
        tests/StudioFacialPreviewBindingTests.cpp StudioAssetCatalog.cpp)
    target_include_directories(nemi_studio_facial_preview_binding_tests
        PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_facial_preview_binding_tests
        PRIVATE SQLite::SQLite3 nemi_editor_core NEMI::vivid_human)
    add_test(NAME studio_facial_preview_binding
        COMMAND nemi_studio_facial_preview_binding_tests)
    set_tests_properties(studio_facial_preview_binding PROPERTIES LABELS "EDITOR")

    # Stage 185: compiler/CPU proof of the real imported-model semantic
    # MotionWeave facial layer, including 52 channels and existing eye IK.
    add_executable(nemi_studio_facial_runtime_tests
        tests/StudioFacialRuntimeTests.cpp)
    target_include_directories(nemi_studio_facial_runtime_tests
        PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_facial_runtime_tests
        PRIVATE nemi_models NEMI::libraries)
    add_test(NAME studio_facial_runtime
        COMMAND nemi_studio_facial_runtime_tests)
    set_tests_properties(studio_facial_runtime PROPERTIES LABELS "EDITOR")

    add_executable(nemi_studio_facial_rig_tests tests/StudioFacialRigDocumentTests.cpp)
    target_include_directories(nemi_studio_facial_rig_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_facial_rig_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_facial_rig_document COMMAND nemi_studio_facial_rig_tests)
    set_tests_properties(studio_facial_rig_document PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_shader_graph_draft_tests tests/StudioShaderGraphDraftTests.cpp)
    target_include_directories(nemi_studio_shader_graph_draft_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_shader_graph_draft_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_shader_graph_draft COMMAND nemi_studio_shader_graph_draft_tests)
    set_tests_properties(studio_shader_graph_draft PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_shader_graph_name_tests tests/StudioShaderGraphValidationTests.cpp)
    target_include_directories(nemi_studio_shader_graph_name_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_shader_graph_name COMMAND nemi_studio_shader_graph_name_tests)
    set_tests_properties(studio_shader_graph_name PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_material_validation_tests tests/StudioMaterialValidationTests.cpp)
    target_include_directories(nemi_studio_material_validation_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_material_validation_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_material_validation COMMAND nemi_studio_material_validation_tests)
    add_executable(nemi_studio_macro_material_patch_tests tests/StudioMacroMaterialPatchTests.cpp)
    target_include_directories(nemi_studio_macro_material_patch_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_macro_material_patch_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_macro_material_patch COMMAND nemi_studio_macro_material_patch_tests)
    set_tests_properties(studio_macro_material_patch PROPERTIES LABELS "EDITOR;MACRO")
    find_program(NEMI_STUDIO_NODE node)
    if(NEMI_STUDIO_NODE)
        add_test(NAME studio_bridge COMMAND "${NEMI_STUDIO_NODE}" --experimental-strip-types --test
            "${PROJECT_SOURCE_DIR}/apps/studio-web/tests/bridge.test.mjs")
        add_test(NAME studio_material_schema
            COMMAND "${NEMI_STUDIO_NODE}" --experimental-strip-types --test
            "${PROJECT_SOURCE_DIR}/apps/studio-web/tests/materialSchema.test.mjs")
    endif()
    set_tests_properties(studio_material_validation PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_lighting_validation_tests tests/StudioLightingValidationTests.cpp)
    target_include_directories(nemi_studio_lighting_validation_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_lighting_validation_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_lighting_validation COMMAND nemi_studio_lighting_validation_tests)
    set_tests_properties(studio_lighting_validation PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_model_picking_tests tests/StudioModelPickingTests.cpp)
    target_include_directories(nemi_studio_model_picking_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_model_picking_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_model_picking COMMAND nemi_studio_model_picking_tests)
    set_tests_properties(studio_model_picking PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_visual_picking_tests tests/StudioVisualPickingTests.cpp)
    target_include_directories(nemi_studio_visual_picking_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_visual_picking_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_visual_picking COMMAND nemi_studio_visual_picking_tests)
    set_tests_properties(studio_visual_picking PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_document_visuals_tests tests/StudioDocumentVisualsTests.cpp)
    target_include_directories(nemi_studio_document_visuals_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_document_visuals_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_document_visuals COMMAND nemi_studio_document_visuals_tests)
    set_tests_properties(studio_document_visuals PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_scene_nodes_tests tests/StudioSceneNodesTests.cpp)
    target_include_directories(nemi_studio_scene_nodes_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_scene_nodes_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_scene_nodes COMMAND nemi_studio_scene_nodes_tests)
    set_tests_properties(studio_scene_nodes PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_terrain_tests tests/StudioTerrainGeometryTests.cpp)
    target_include_directories(nemi_studio_terrain_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_terrain_tests PRIVATE nemi_editor_core nemi_editor_fledge)
    add_test(NAME studio_terrain_geometry COMMAND nemi_studio_terrain_tests)
    set_tests_properties(studio_terrain_geometry PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_spectra_transfer_tests tests/StudioSpectraTransferLeaseTests.cpp)
    target_include_directories(nemi_studio_spectra_transfer_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_spectra_transfer COMMAND nemi_studio_spectra_transfer_tests)
    set_tests_properties(studio_spectra_transfer PROPERTIES LABELS "EDITOR;SpectraFX")
    add_executable(nemi_studio_spectra_error_report_tests tests/StudioSpectraErrorReportTests.cpp)
    target_include_directories(nemi_studio_spectra_error_report_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_spectra_error_report_tests PRIVATE nemi_editor_core)
    add_test(NAME studio_spectra_error_report COMMAND nemi_studio_spectra_error_report_tests)
    set_tests_properties(studio_spectra_error_report PROPERTIES LABELS "EDITOR;SpectraFX"
        PASS_REGULAR_EXPRESSION "Studio SpectraFX error report PASS")
    add_executable(nemi_studio_viewport_layout_tests tests/StudioViewportLayoutTests.cpp)
    target_include_directories(nemi_studio_viewport_layout_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_viewport_layout COMMAND nemi_studio_viewport_layout_tests)
    set_tests_properties(studio_viewport_layout PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_asset_versions_tests tests/StudioPreviewAssetVersionsTests.cpp)
    target_include_directories(nemi_studio_preview_asset_versions_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_preview_asset_versions COMMAND nemi_studio_preview_asset_versions_tests)
    set_tests_properties(studio_preview_asset_versions PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_asset_audit_tests tests/StudioPreviewAssetAuditTests.cpp)
    target_include_directories(nemi_studio_preview_asset_audit_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_preview_asset_audit COMMAND nemi_studio_preview_asset_audit_tests)
    set_tests_properties(studio_preview_asset_audit PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_map_scope_tests tests/StudioPreviewMapReadScopeTests.cpp)
    target_include_directories(nemi_studio_preview_map_scope_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_preview_map_scope COMMAND nemi_studio_preview_map_scope_tests)
    set_tests_properties(studio_preview_map_scope PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_installed_package_tests tests/StudioInstalledPreviewPackageTests.cpp)
    target_include_directories(nemi_studio_preview_installed_package_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_preview_installed_package_tests PRIVATE nemi_engine nemi_pack)
    add_test(NAME studio_preview_installed_package COMMAND nemi_studio_preview_installed_package_tests)
    set_tests_properties(studio_preview_installed_package PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_package_scopes_tests tests/StudioPreviewPackageScopesTests.cpp)
    target_include_directories(nemi_studio_preview_package_scopes_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_preview_package_scopes COMMAND nemi_studio_preview_package_scopes_tests)
    set_tests_properties(studio_preview_package_scopes PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_web_owners_tests tests/StudioPreviewWebOwnersTests.cpp)
    target_include_directories(nemi_studio_preview_web_owners_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_preview_web_owners COMMAND nemi_studio_preview_web_owners_tests)
    set_tests_properties(studio_preview_web_owners PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_scene_shortcut_input_tests tests/StudioSceneShortcutInputTests.cpp)
    target_link_libraries(nemi_studio_scene_shortcut_input_tests PRIVATE nemi_engine)
    target_include_directories(nemi_studio_scene_shortcut_input_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_scene_shortcut_input COMMAND nemi_studio_scene_shortcut_input_tests)
    set_tests_properties(studio_scene_shortcut_input PROPERTIES LABELS "EDITOR;INPUT")
    add_executable(nemi_studio_scene_edit_input_tests tests/StudioSceneEditInputTests.cpp)
    target_link_libraries(nemi_studio_scene_edit_input_tests PRIVATE nemi_engine)
    target_include_directories(nemi_studio_scene_edit_input_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_scene_edit_input COMMAND nemi_studio_scene_edit_input_tests)
    set_tests_properties(studio_scene_edit_input PROPERTIES LABELS "EDITOR;INPUT")
    add_executable(nemi_studio_scene_navigation_input_tests tests/StudioSceneNavigationInputTests.cpp)
    target_link_libraries(nemi_studio_scene_navigation_input_tests PRIVATE nemi_engine)
    target_include_directories(nemi_studio_scene_navigation_input_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_scene_navigation_input COMMAND nemi_studio_scene_navigation_input_tests)
    set_tests_properties(studio_scene_navigation_input PROPERTIES LABELS "EDITOR;INPUT")
    add_executable(nemi_studio_preview_input_tests tests/StudioPreviewInputTests.cpp)
    target_link_libraries(nemi_studio_preview_input_tests PRIVATE nemi_engine)
    target_include_directories(nemi_studio_preview_input_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_preview_input_tests PRIVATE nemi_editor_fledge)
    add_test(NAME studio_preview_input COMMAND nemi_studio_preview_input_tests)
    set_tests_properties(studio_preview_input PROPERTIES LABELS "EDITOR;INPUT")
    add_executable(nemi_studio_background_pointer_tests tests/StudioBackgroundPointerTests.cpp)
    target_include_directories(nemi_studio_background_pointer_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_background_pointer COMMAND nemi_studio_background_pointer_tests)
    set_tests_properties(studio_background_pointer PROPERTIES LABELS "EDITOR;INPUT")
    add_executable(nemi_studio_preview_sessions_tests tests/StudioPreviewSessionsTests.cpp)
    target_include_directories(nemi_studio_preview_sessions_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_preview_sessions COMMAND nemi_studio_preview_sessions_tests)
    set_tests_properties(studio_preview_sessions PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_preview_readback_tests tests/StudioPreviewReadbackTests.cpp)
    target_include_directories(nemi_studio_preview_readback_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    find_package(Threads REQUIRED)
    target_link_libraries(nemi_studio_preview_readback_tests PRIVATE Threads::Threads)
    add_test(NAME studio_preview_readback COMMAND nemi_studio_preview_readback_tests)
    set_tests_properties(studio_preview_readback PROPERTIES LABELS "EDITOR")
    add_executable(nemi_studio_render_thread_tests tests/StudioRenderThreadTests.cpp)
    target_include_directories(nemi_studio_render_thread_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    find_package(Threads REQUIRED)
    target_link_libraries(nemi_studio_render_thread_tests PRIVATE Threads::Threads)
    add_test(NAME studio_render_thread COMMAND nemi_studio_render_thread_tests)
    set_tests_properties(studio_render_thread PROPERTIES LABELS "EDITOR")
    add_test(NAME splat_studio COMMAND nemi_studio_session_tests --splats "${PROJECT_SOURCE_DIR}")
    set_tests_properties(splat_studio PROPERTIES LABELS "EDITOR;SPLAT")
    add_test(NAME pulse_studio COMMAND nemi_studio_session_tests --pulse "${PROJECT_SOURCE_DIR}")
    set_tests_properties(pulse_studio PROPERTIES LABELS "EDITOR")
    add_test(NAME studio_session COMMAND nemi_studio_session_tests)
    if(Python3_EXECUTABLE AND TARGET nemimcp)
        add_test(NAME terraweave_photo_studio COMMAND ${Python3_EXECUTABLE} ${PROJECT_SOURCE_DIR}/tests/terraweave_photo_mcp.py
            $<TARGET_FILE:nemimcp> ${PROJECT_SOURCE_DIR} $<TARGET_FILE:nemi_studio_session_tests>)
    endif()
    # The recovery test opens "fixture" by ID from its temporary engine root.
    # An inherited package catalog would redirect that lookup outside the fixture.
    set_tests_properties(studio_session PROPERTIES
        LABELS "EDITOR"
        ENVIRONMENT "NEMI_AGENT_LINK_DIR=${CMAKE_CURRENT_BINARY_DIR}/session-test-agent-link"
        ENVIRONMENT_MODIFICATION "NEMI_TEMPLATES_DIR=unset:")
endif()

if(NEMI_BUILD_TESTS AND APPLE)
    add_executable(nemi_studio_building_preview_tests tests/StudioBuildingPreviewTests.cpp)
    target_include_directories(nemi_studio_building_preview_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_building_preview_tests PRIVATE nemi_editor_core nemi_runtime nemi_game_view NEMI::libraries "-framework Cocoa")
    target_sources(nemi_studio_building_preview_tests PRIVATE $<TARGET_OBJECTS:nemi_runtime>)
    add_test(NAME studio_building_preview COMMAND nemi_studio_building_preview_tests "${PROJECT_SOURCE_DIR}")
    set_tests_properties(studio_building_preview PROPERTIES LABELS "EDITOR;GPU;Metal" TIMEOUT 90)
    add_executable(nemi_studio_metal_lighting_tests tests/StudioMetalLightingTests.mm StudioScene.cpp StudioFacialGpuPreview.cpp StudioAssetCatalog.cpp)
    target_include_directories(nemi_studio_metal_lighting_tests PRIVATE "${PROJECT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/third_party/box3d/include")
    target_link_libraries(nemi_studio_metal_lighting_tests PRIVATE nemi_ui nemi_audio SQLite::SQLite3 nemi_editor_core nemi_runtime nemi_fx nemi_game_view NEMI::libraries "-framework Cocoa")
    target_sources(nemi_studio_metal_lighting_tests PRIVATE $<TARGET_OBJECTS:nemi_runtime>)
    add_test(NAME studio_metal_lighting COMMAND nemi_studio_metal_lighting_tests "${CMAKE_CURRENT_BINARY_DIR}/metal-lighting-captures")
    add_test(NAME studio_scene_utf8_labels COMMAND nemi_studio_metal_lighting_tests
        "${CMAKE_CURRENT_BINARY_DIR}/scene-label-captures" "${PROJECT_SOURCE_DIR}/engine/assets")
    set_tests_properties(studio_metal_lighting PROPERTIES LABELS "EDITOR;LIGHTING" TIMEOUT 180 PASS_REGULAR_EXPRESSION "Studio Metal lighting PASS" FAIL_REGULAR_EXPRESSION "Studio Metal lighting FAIL")
    # Real GPU SpectraFX preview: the Scene owns all device work and renders
    # into its normal depth-tested HDR pass; no browser/ImGui fake frames.
    add_executable(nemi_studio_spectrafx_preview_tests
        tests/StudioSpectraPreviewTests.mm StudioScene.cpp
        StudioFacialGpuPreview.cpp StudioAssetCatalog.cpp)
    target_include_directories(nemi_studio_spectrafx_preview_tests
        PRIVATE "${PROJECT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/third_party/box3d/include")
    target_link_libraries(nemi_studio_spectrafx_preview_tests PRIVATE nemi_ui nemi_audio
        SQLite::SQLite3 nemi_editor_core nemi_runtime nemi_fx
        nemi_game_view NEMI::vivid_human NEMI::libraries "-framework Cocoa")
    target_sources(nemi_studio_spectrafx_preview_tests
        PRIVATE $<TARGET_OBJECTS:nemi_runtime>)
    set_source_files_properties(tests/StudioSpectraPreviewTests.mm
        PROPERTIES COMPILE_FLAGS "-fobjc-arc")
    add_test(NAME studio_spectrafx_preview
        COMMAND nemi_studio_spectrafx_preview_tests)
    add_test(NAME studio_spectrafx_fire_smoke
        COMMAND nemi_studio_spectrafx_preview_tests)
    set_tests_properties(studio_spectrafx_fire_smoke PROPERTIES
        ENVIRONMENT "NEMI_SPECTRA_FIRE_GRAPH_PATH=${PROJECT_SOURCE_DIR}/examples/spectrafx/fire_smoke_v2.vfx.json;NEMI_SPECTRA_ENGINE_ASSETS=${PROJECT_SOURCE_DIR}/engine/assets/"
        LABELS "EDITOR;SpectraFX;GPU;Volumetrics" TIMEOUT 120
        PASS_REGULAR_EXPRESSION "Studio SpectraFX Metal preview PASS"
        FAIL_REGULAR_EXPRESSION "Studio SpectraFX Metal preview FAIL")
    set_tests_properties(studio_spectrafx_preview PROPERTIES
        LABELS "EDITOR;SpectraFX;GPU" TIMEOUT 90
        PASS_REGULAR_EXPRESSION "Studio SpectraFX Metal preview PASS"
        FAIL_REGULAR_EXPRESSION "Studio SpectraFX Metal preview FAIL")
    add_executable(nemi_studio_facial_gpu_tests
        tests/StudioFacialGpuTests.mm StudioFacialGpuPreview.cpp StudioAssetCatalog.cpp)
    target_include_directories(nemi_studio_facial_gpu_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_facial_gpu_tests PRIVATE
        SQLite::SQLite3 nemi_editor_core nemi_runtime NEMI::vivid_human NEMI::libraries
        "-framework Cocoa" "-framework QuartzCore" "-framework Metal")
    set_source_files_properties(tests/StudioFacialGpuTests.mm PROPERTIES COMPILE_FLAGS "-fobjc-arc")
    add_test(NAME studio_facial_gpu COMMAND nemi_studio_facial_gpu_tests)
    set_tests_properties(studio_facial_gpu PROPERTIES LABELS "EDITOR;GPU" TIMEOUT 60)

    # Facial Control Rig authoring is project-local and native validated.
    add_executable(nemi_studio_panel_input_tests tests/StudioPanelInputTests.cpp)
    target_link_libraries(nemi_studio_panel_input_tests PRIVATE nemi_engine nemi_editor_fledge)
    target_include_directories(nemi_studio_panel_input_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    # StudioPanelInputOwners::closeSender/cancelAll call the speech backend.
    # Link the same implementation as Studio; this fixture does not start
    # microphone recognition or require a permission prompt.
    if(APPLE)
        target_sources(nemi_studio_panel_input_tests PRIVATE ../editor/EditorSpeech_mac.mm)
        target_link_libraries(nemi_studio_panel_input_tests PRIVATE
            "-framework Foundation" "-framework AVFoundation" "-framework Speech")
    else()
        target_sources(nemi_studio_panel_input_tests PRIVATE ../editor/EditorSpeech.cpp)
    endif()
    add_test(NAME studio_panel_input COMMAND nemi_studio_panel_input_tests)
    set_tests_properties(studio_panel_input PROPERTIES LABELS "EDITOR;INPUT")
endif()

# Keep dependency-light input/history contracts in the ordinary CTest inventory.
if(NEMI_BUILD_TESTS)
    find_program(NEMI_STUDIO_SCENE_NODE node)
    if(NEMI_STUDIO_SCENE_NODE)
        add_test(NAME studio_scene_input_queue COMMAND "${NEMI_STUDIO_SCENE_NODE}" --experimental-strip-types --test
            "${PROJECT_SOURCE_DIR}/apps/studio-web/tests/sceneInputQueue.test.mjs"
            "${PROJECT_SOURCE_DIR}/apps/studio-web/tests/sceneInputDevices.test.mjs"
            "${PROJECT_SOURCE_DIR}/apps/studio-web/tests/bridge.test.mjs")
        set_tests_properties(studio_scene_input_queue PROPERTIES LABELS "EDITOR;INPUT")
    endif()
    add_executable(nemi_studio_scene_capture_generation_tests tests/StudioSceneCaptureGenerationTests.cpp)
    target_include_directories(nemi_studio_scene_capture_generation_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    add_test(NAME studio_scene_capture_generation COMMAND nemi_studio_scene_capture_generation_tests)
    set_tests_properties(studio_scene_capture_generation PROPERTIES LABELS "EDITOR;INPUT")
    add_executable(nemi_studio_wizard_dictation_tests tests/StudioWizardDictationTests.cpp)
    target_include_directories(nemi_studio_wizard_dictation_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_wizard_dictation_tests PRIVATE nemi_engine)
    add_test(NAME studio_wizard_dictation COMMAND nemi_studio_wizard_dictation_tests)
    add_executable(nemi_studio_owner_history_tests tests/StudioOwnerHistoryTests.cpp)
    target_include_directories(nemi_studio_owner_history_tests PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_studio_owner_history_tests PRIVATE nemi_engine nemi_pack nemi_editor_fledge)
    add_test(NAME studio_owner_history COMMAND nemi_studio_owner_history_tests)
    set_tests_properties(studio_owner_history PROPERTIES LABELS "EDITOR")
    if(Python3_Interpreter_FOUND)
        add_test(NAME studio_scene_input_source_contract
            COMMAND "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tools/studio/test_scene_tools.py")
        set_tests_properties(studio_scene_input_source_contract PROPERTIES LABELS "EDITOR;INPUT")
        if(APPLE)
            set(studio_distribution "$<TARGET_BUNDLE_DIR:nemi_studio>")
        else()
            set(studio_distribution "$<TARGET_FILE_DIR:nemi_studio>")
        endif()
        set(studio_player_check)
        if(TARGET nemi_client)
            set(studio_player_check --require-player)
        endif()
        add_test(NAME studio_standalone_bundle
            COMMAND "${Python3_EXECUTABLE}" -B "${CMAKE_CURRENT_SOURCE_DIR}/tests/standalone_bundle.py"
                "${studio_distribution}" ${studio_player_check})
        set_tests_properties(studio_standalone_bundle PROPERTIES LABELS "EDITOR;MCP")
        add_test(NAME studio_wizard_art_download
            COMMAND "${Python3_EXECUTABLE}" -B "${PROJECT_SOURCE_DIR}/tests/wizard_art_download.py")
    endif()
    if(TARGET SQLite::SQLite3 AND TARGET nemi_editor_core)
        add_executable(nemi_studio_building_bridge_tests
            tests/StudioBuildingBridgeTests.cpp
            StudioSession.cpp StudioHumanCreator.cpp
            StudioAssetCatalog.cpp
            StudioAssetTransfers.cpp)
        target_include_directories(nemi_studio_building_bridge_tests PRIVATE
            "${PROJECT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/third_party/box3d/include")
        target_link_libraries(nemi_studio_building_bridge_tests PRIVATE
            SQLite::SQLite3 nemi_lua nemi_editor_core nemi_models
            nemi_vivid_human nemi_modeling NEMI::libraries)
        add_test(NAME studio_building_bridge
            COMMAND nemi_studio_building_bridge_tests "${PROJECT_SOURCE_DIR}")
        set_tests_properties(studio_building_bridge PROPERTIES LABELS "EDITOR"
            PASS_REGULAR_EXPRESSION "studio building bridge PASS")
    endif()
    if(TARGET nemimcp AND Python3_Interpreter_FOUND)
        add_test(NAME studio_mcp_registry
            COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/tools/mcp/audit_registry.py"
                "$<TARGET_FILE:nemimcp>" --engine "${PROJECT_SOURCE_DIR}")
        set_tests_properties(studio_mcp_registry PROPERTIES LABELS "EDITOR;MCP" TIMEOUT 90)
    endif()
endif()

foreach(target nemi_studio nemi_studio_session_tests nemi_studio_human_appearance_session_tests nemi_studio_human_creator_tests
        nemi_studio_render_lighting_tests nemi_studio_inspector_tests nemi_studio_metal_lighting_tests)
    if(TARGET ${target})
        target_link_libraries(${target} PRIVATE nemi_vivid_human nemi_modeling)
    endif()
endforeach()
if(APPLE)
    add_executable(nemi_vivid_assemble ../../tools/vivid-creator/assemble.cpp)
    target_include_directories(nemi_vivid_assemble PRIVATE "${PROJECT_SOURCE_DIR}")
    target_link_libraries(nemi_vivid_assemble PRIVATE nemi_vivid_human nemi_modeling)
endif()

if(NEMI_BUILD_TESTS)
    get_property(studio_test_targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
    list(FILTER studio_test_targets INCLUDE REGEX "^nemi_studio_.*_tests$")
    add_custom_target(nemi_studio_verification DEPENDS nemi_studio nemimcp ${studio_test_targets})
endif()
