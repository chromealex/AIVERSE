# VIVID core is a pure C++20 presentation module, independent of any game and RHI.
# Higher layers (asset, runtime, authoring) link to it, not the other way round.
add_library(nemi_vivid STATIC Face.cpp SparseMorph.cpp FaceShapeBinding.cpp)
add_library(NEMI::vivid ALIAS nemi_vivid)
target_include_directories(nemi_vivid PUBLIC ${PROJECT_SOURCE_DIR})
target_compile_features(nemi_vivid PUBLIC cxx_std_20)

# Opt-in sparse morph GPU execution through the cross-platform gfx::Device RHI.
# No direct Metal or Vulkan implementation is linked from this library.
add_library(nemi_vivid_gpu STATIC GpuMorph.cpp)
add_library(NEMI::vivid_gpu ALIAS nemi_vivid_gpu)
target_link_libraries(nemi_vivid_gpu PUBLIC nemi_vivid nemi_engine)
target_compile_features(nemi_vivid_gpu PUBLIC cxx_std_20)

# Optional 48B -> 60B GPU ModelVertex stream conversion. Renderer3D still
# requires an explicit opt-in draw-path integration (not enabled by default).
add_library(nemi_vivid_mesh STATIC GpuMorphMeshStream.cpp)
add_library(NEMI::vivid_mesh ALIAS nemi_vivid_mesh)
target_link_libraries(nemi_vivid_mesh PUBLIC nemi_vivid_gpu nemi_models)
target_compile_features(nemi_vivid_mesh PUBLIC cxx_std_20)

# Per-character GPU presentation owner. Each actor owns independent writable
# compute/model vertex streams, with no second animation scheduler.
add_library(nemi_vivid_actor STATIC GpuActorStream.cpp GpuActorRetirement.cpp GpuMorphSharedAsset.cpp GpuMorphAssetCache.cpp)
add_library(NEMI::vivid_actor ALIAS nemi_vivid_actor)
target_link_libraries(nemi_vivid_actor PUBLIC nemi_vivid_mesh)
target_compile_features(nemi_vivid_actor PUBLIC cxx_std_20)

# Asset layer: the versioned human data contract (DNA, rig, materials, groom,
# face shape) that runtime presentation and authoring both read. No GPU actor,
# no Creator, no import; independent of gameplay ECS.
add_library(nemi_vivid_asset STATIC
    HumanDNA.cpp HumanRig.cpp HumanMaterials.cpp HumanGroom.cpp HumanFaceShape.cpp)
add_library(NEMI::vivid_asset ALIAS nemi_vivid_asset)
target_include_directories(nemi_vivid_asset PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(nemi_vivid_asset PUBLIC nemi_vivid nemi_models nemi_shader_graph)
target_compile_features(nemi_vivid_asset PUBLIC cxx_std_20)

# Native bridge until the shared Fledge engine build reaches the version branch.
if(EMSCRIPTEN OR ((APPLE OR UNIX) AND NOT CMAKE_CROSSCOMPILING AND CMAKE_SIZEOF_VOID_P EQUAL 8))
    find_program(NEMI_VIVID_FLEDGE NAMES fledge NO_CMAKE_FIND_ROOT_PATH)
    if(NEMI_VIVID_FLEDGE)
        # Fledge embeds the input spelling in runtime diagnostics.
        set(face_src "engine/fledge/vivid_face.fdg")
        set(face_c "${CMAKE_CURRENT_BINARY_DIR}/vivid_face.c")
        set(face_header "${CMAKE_CURRENT_BINARY_DIR}/vivid_face.h")
        if(EMSCRIPTEN)
            add_custom_command(OUTPUT "${face_c}" "${face_header}"
                COMMAND "${NEMI_VIVID_FLEDGE}" build --target wasm32-emscripten --lib static "${face_src}" -o "${face_c}"
                WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
                DEPENDS "${PROJECT_SOURCE_DIR}/${face_src}" "${NEMI_VIVID_FLEDGE}" VERBATIM)
        else()
            # Fledge emits for the host. Compile its C with the engine toolchain
            # so a translated build or a universal Mac binary links matching slices.
            add_custom_command(OUTPUT "${face_c}" "${face_header}"
                BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/libvivid_face.a"
                COMMAND "${NEMI_VIVID_FLEDGE}" build --release --lib static --emit-c "${face_c}" "${face_src}" -o "${CMAKE_CURRENT_BINARY_DIR}/libvivid_face.a"
                WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
                DEPENDS "${PROJECT_SOURCE_DIR}/${face_src}" "${NEMI_VIVID_FLEDGE}" VERBATIM)
        endif()
        # Only the compiler-generated runtime has these warnings.
        set_source_files_properties("${face_c}" PROPERTIES COMPILE_OPTIONS
            "-Wno-unused-function;-Wno-missing-field-initializers;-Wno-unused-but-set-variable;$<$<C_COMPILER_ID:AppleClang,Clang>:-Wno-logical-op-parentheses>")
        target_sources(nemi_vivid_asset PRIVATE "${face_header}" "${face_c}" FaceWeather.cpp)
        if(NEMI_ENABLE_CLOTH)
            target_sources(nemi_vivid_asset PRIVATE FaceContact.cpp)
            target_link_libraries(nemi_vivid_asset PRIVATE nemi_cloth)
            target_compile_definitions(nemi_vivid_asset PUBLIC NEMI_VIVID_CONTACT=1)
        endif()
        target_include_directories(nemi_vivid_asset PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
        target_compile_definitions(nemi_vivid_asset PUBLIC NEMI_VIVID_AGE=1)
    endif()
endif()

# Authoring layer: procedural preview figure, Creator session, import,
# wardrobe assembly, LOD build and the MetaHuman adapter. Studio and the MCP
# human_* operations use it; game runtime does not need it.
add_library(nemi_vivid_human STATIC
    HumanPreview.cpp HumanCreatorSession.cpp HumanImport.cpp HumanWardrobe.cpp HumanLod.cpp MetaHumanAdapter.cpp)
add_library(NEMI::vivid_human ALIAS nemi_vivid_human)
add_library(NEMI::vivid_authoring ALIAS nemi_vivid_human)
target_include_directories(nemi_vivid_human PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(nemi_vivid_human PUBLIC nemi_vivid_asset nemi_models nemi_shader_graph)
target_compile_features(nemi_vivid_human PUBLIC cxx_std_20)

# Legacy render::Pose adapter; core remains usable without nemi_models.
add_library(nemi_vivid_render STATIC MorphBinding.cpp)
add_library(NEMI::vivid_render ALIAS nemi_vivid_render)
target_link_libraries(nemi_vivid_render PUBLIC nemi_vivid nemi_models)
target_compile_features(nemi_vivid_render PUBLIC cxx_std_20)

# MotionWeave owns the complete skeleton/animation graph and presentation ECS.
# VIVID adds only a post-animation facial composition adapter.
add_library(nemi_vivid_motionweave STATIC MotionWeaveBridge.cpp)
add_library(NEMI::vivid_motionweave ALIAS nemi_vivid_motionweave)
target_link_libraries(nemi_vivid_motionweave PUBLIC nemi_vivid_render nemi_motionweave_core)   # engine target: MotionWeave core only
target_compile_features(nemi_vivid_motionweave PUBLIC cxx_std_20)

# Layer entry points (docs/vivid.md § Layers; files per layer in tools/layers/subsystems.json):
#   core      NEMI::vivid_core      Face channels, sparse morphs, shape binding: no engine include
#   asset     NEMI::vivid_asset     versioned human data contract
#   runtime   NEMI::vivid_runtime   GPU/CPU actor streams, morph binding, MotionWeave bridge
#   authoring NEMI::vivid_authoring Creator, preview, import, wardrobe, LOD, sculpt (= nemi_vivid_human)
# Lower layers never include higher ones; tools/layers/check_layers.py enforces it.
add_library(NEMI::vivid_core ALIAS nemi_vivid)
add_library(nemi_vivid_runtime INTERFACE)
add_library(NEMI::vivid_runtime ALIAS nemi_vivid_runtime)
target_link_libraries(nemi_vivid_runtime INTERFACE nemi_vivid_actor nemi_vivid_motionweave nemi_vivid_asset)


option(NEMI_VIVID_SCULPT_BENCH
    "Build optional 10k/100k/1M CPU sculpt picking benchmark (not a CTest)" OFF)
if(NEMI_VIVID_SCULPT_BENCH)
    add_executable(nemi_vivid_sculpt_pick_bench
        ${PROJECT_SOURCE_DIR}/tools/vivid-creator/sculpt_pick_bench.cpp)
    target_link_libraries(nemi_vivid_sculpt_pick_bench PRIVATE
        nemi_vivid_human nemi_zstd_dec)
    target_compile_features(nemi_vivid_sculpt_pick_bench PRIVATE cxx_std_20)
endif()

if(NEMI_BUILD_TESTS)
    add_executable(nemi_vivid_human_rig_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_rig.cpp)
    target_link_libraries(nemi_vivid_human_rig_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_rig COMMAND nemi_vivid_human_rig_tests)

    add_executable(nemi_vivid_metahuman_adapter_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/metahuman_adapter.cpp)
    target_link_libraries(nemi_vivid_metahuman_adapter_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_metahuman_adapter COMMAND nemi_vivid_metahuman_adapter_tests)
    add_executable(nemi_vivid_metahuman_gpu_limits_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/metahuman_gpu_limits.cpp)
    target_link_libraries(nemi_vivid_metahuman_gpu_limits_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_metahuman_gpu_limits COMMAND nemi_vivid_metahuman_gpu_limits_tests)

    add_executable(nemi_vivid_human_lod_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_lod.cpp)
    target_link_libraries(nemi_vivid_human_lod_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_lod COMMAND nemi_vivid_human_lod_tests)

    add_executable(nemi_vivid_human_appearance_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_appearance.cpp)
    target_link_libraries(nemi_vivid_human_appearance_tests PRIVATE nemi_vivid_human nemi_zstd_dec)

    add_executable(nemi_vivid_human_hair_fringe_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_hair_fringe.cpp)
    target_link_libraries(nemi_vivid_human_hair_fringe_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_hair_fringe COMMAND nemi_vivid_human_hair_fringe_tests)

    add_executable(nemi_vivid_human_import_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_import.cpp)
    target_link_libraries(nemi_vivid_human_import_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_import COMMAND nemi_vivid_human_import_tests)

    add_executable(nemi_vivid_human_figure_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_figure.cpp)
    target_link_libraries(nemi_vivid_human_figure_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_figure COMMAND nemi_vivid_human_figure_tests)
    # Walk-cycle measurement on captured BVH walks (third-party clips, never committed): seam and stance
    # slip after retargeting to the VIVID figure. Not a CTest: the clip directory is an argument.
    add_executable(nemi_vivid_mocap_walk_measure
        ${PROJECT_SOURCE_DIR}/tests/vivid/mocap_walk_measure.cpp)
    target_link_libraries(nemi_vivid_mocap_walk_measure PRIVATE nemi_vivid_human nemi_zstd_dec)

    add_executable(nemi_vivid_human_creator_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_creator.cpp)
    target_link_libraries(nemi_vivid_human_creator_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_creator COMMAND nemi_vivid_human_creator_tests)

    add_executable(nemi_vivid_human_dna_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_dna.cpp)
    target_link_libraries(nemi_vivid_human_dna_tests PRIVATE nemi_vivid_human nemi_zstd_dec)
    add_test(NAME vivid_human_dna COMMAND nemi_vivid_human_dna_tests)

    add_executable(nemi_vivid_face_tests ${PROJECT_SOURCE_DIR}/tests/vivid/face.cpp)
    target_link_libraries(nemi_vivid_face_tests PRIVATE nemi_vivid)
    add_test(NAME vivid_face COMMAND nemi_vivid_face_tests)

    add_executable(nemi_vivid_sparse_tests ${PROJECT_SOURCE_DIR}/tests/vivid/sparse_morph.cpp)
    target_link_libraries(nemi_vivid_sparse_tests PRIVATE nemi_vivid)
    add_test(NAME vivid_sparse_morph COMMAND nemi_vivid_sparse_tests)

    add_executable(nemi_vivid_shape_tests ${PROJECT_SOURCE_DIR}/tests/vivid/shape_binding.cpp)
    target_link_libraries(nemi_vivid_shape_tests PRIVATE nemi_vivid)
    add_test(NAME vivid_shape_binding COMMAND nemi_vivid_shape_tests)

    add_executable(nemi_vivid_gpu_contract_tests ${PROJECT_SOURCE_DIR}/tests/vivid/gpu_contract.cpp)
    target_link_libraries(nemi_vivid_gpu_contract_tests PRIVATE nemi_vivid_gpu)
    add_test(NAME vivid_gpu_contract COMMAND nemi_vivid_gpu_contract_tests)

    add_executable(nemi_vivid_motionweave_tests ${PROJECT_SOURCE_DIR}/tests/vivid/motionweave_bridge.cpp)
    target_link_libraries(nemi_vivid_motionweave_tests PRIVATE nemi_vivid_motionweave nemi_zstd_dec)
    add_test(NAME vivid_motionweave_bridge COMMAND nemi_vivid_motionweave_tests)

    # Real Metal execution/readback, separate from the fake-RHI GPU contract.
    # Keep Objective-C++ and Apple frameworks out of non-macOS targets.
    if(NEMI_PLATFORM STREQUAL "macos")
        # Root CMake enables OBJCXX before add_subdirectory; never do it here.
        add_executable(nemi_vivid_metal_gpu_tests ${PROJECT_SOURCE_DIR}/tests/vivid/metal_gpu.mm)
        set_source_files_properties(${PROJECT_SOURCE_DIR}/tests/vivid/metal_gpu.mm
            PROPERTIES COMPILE_FLAGS "-fobjc-arc")
        target_link_libraries(nemi_vivid_metal_gpu_tests PRIVATE
            nemi_vivid_gpu "-framework Metal" "-framework Foundation")
        # CXX_STANDARD does not consistently select Objective-C++ language mode.
        # metal_gpu.mm includes std::span from the shared C++20 VIVID headers.
        set_target_properties(nemi_vivid_metal_gpu_tests PROPERTIES
            OBJCXX_STANDARD 20
            OBJCXX_STANDARD_REQUIRED ON
            OBJCXX_EXTENSIONS OFF)
        add_test(NAME vivid_metal_gpu COMMAND nemi_vivid_metal_gpu_tests)
        set_tests_properties(vivid_metal_gpu PROPERTIES SKIP_RETURN_CODE 77)

        # Real Nemi Metal RHI (not direct MTLDevice and not a recording mock).
        # Link the backend source into this small diagnostic executable rather
        # than pulling every editor/platform object from nemi_runtime.
        add_executable(nemi_vivid_metal_rhi_tests
            ${PROJECT_SOURCE_DIR}/tests/vivid/metal_rhi.mm
            ${PROJECT_SOURCE_DIR}/engine/gfx/metal/GfxMetal.mm)
        set_source_files_properties(
            ${PROJECT_SOURCE_DIR}/tests/vivid/metal_rhi.mm
            ${PROJECT_SOURCE_DIR}/engine/gfx/metal/GfxMetal.mm
            PROPERTIES COMPILE_FLAGS "-fobjc-arc")
        target_link_libraries(nemi_vivid_metal_rhi_tests PRIVATE
            nemi_vivid_actor nemi_vivid_mesh nemi_vivid_gpu
            "-framework Metal" "-framework QuartzCore" "-framework Foundation")
        set_target_properties(nemi_vivid_metal_rhi_tests PROPERTIES
            OBJCXX_STANDARD 20
            OBJCXX_STANDARD_REQUIRED ON
            OBJCXX_EXTENSIONS OFF)
        add_test(NAME vivid_metal_rhi COMMAND nemi_vivid_metal_rhi_tests)
        set_tests_properties(vivid_metal_rhi PROPERTIES SKIP_RETURN_CODE 77)

        # Actual Metal ID/depth raster oracle + async offscreen pixel readback.
        # Uses production gfx::Device; separate from pure source/CPU tests.
        add_executable(nemi_vivid_metal_sculpt_id_tests
            ${PROJECT_SOURCE_DIR}/tests/vivid/metal_sculpt_id.mm
            ${PROJECT_SOURCE_DIR}/engine/gfx/metal/GfxMetal.mm)
        set_source_files_properties(
            ${PROJECT_SOURCE_DIR}/tests/vivid/metal_sculpt_id.mm
            PROPERTIES COMPILE_FLAGS "-fobjc-arc")
        target_link_libraries(nemi_vivid_metal_sculpt_id_tests PRIVATE
            nemi_vivid_human nemi_zstd_dec
            "-framework Metal" "-framework QuartzCore" "-framework Foundation")
        set_target_properties(nemi_vivid_metal_sculpt_id_tests PROPERTIES
            OBJCXX_STANDARD 20
            OBJCXX_STANDARD_REQUIRED ON
            OBJCXX_EXTENSIONS OFF)
        add_test(NAME vivid_metal_sculpt_id
            COMMAND nemi_vivid_metal_sculpt_id_tests)
        set_tests_properties(vivid_metal_sculpt_id
            PROPERTIES SKIP_RETURN_CODE 77)
    endif()

    # Whole-character retirement: old Model and GPU actor resources share
    # the same completed-fence lifetime, not just the per-actor output.
    add_executable(nemi_vivid_human_retirement_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/human_retirement.cpp)
    target_link_libraries(nemi_vivid_human_retirement_tests PRIVATE
        nemi_vivid_human nemi_vivid_actor nemi_zstd_dec NEMI::MotionWeave)
    add_test(NAME vivid_human_retirement
        COMMAND nemi_vivid_human_retirement_tests)

    # Headless token/failure/idle actor GPU retirement test. Uses the same
    # game-independent AsyncResourceRetirementQueue as the renderer.
    # GLES3/WebGL2 CPU fallback: no compute shader or frame serial required.
    add_executable(nemi_vivid_cpu_actor_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/cpu_actor.cpp)
    target_link_libraries(nemi_vivid_cpu_actor_tests PRIVATE
        nemi_vivid_actor nemi_zstd_dec)
    add_test(NAME vivid_cpu_actor COMMAND nemi_vivid_cpu_actor_tests)

    add_executable(nemi_vivid_actor_retirement_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/actor_retirement.cpp)
    target_link_libraries(nemi_vivid_actor_retirement_tests PRIVATE
        nemi_vivid_actor nemi_zstd_dec)
    add_test(NAME vivid_actor_retirement COMMAND nemi_vivid_actor_retirement_tests)

    add_executable(nemi_vivid_vertex_override_tests
        ${PROJECT_SOURCE_DIR}/tests/vivid/render_vertex_override.cpp)
    target_link_libraries(nemi_vivid_vertex_override_tests PRIVATE nemi_models nemi_zstd_dec)
    add_test(NAME vivid_vertex_override COMMAND nemi_vivid_vertex_override_tests)

    add_executable(nemi_vivid_morph_tests ${PROJECT_SOURCE_DIR}/tests/vivid/morph_binding.cpp)
    target_link_libraries(nemi_vivid_morph_tests PRIVATE nemi_vivid_render nemi_zstd_dec)
    add_test(NAME vivid_morph_binding COMMAND nemi_vivid_morph_tests)
endif()
