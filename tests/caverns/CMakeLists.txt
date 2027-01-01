# Caverns compiler-smoke tests independent of optional RHI and Box3D.
# These targets intentionally cover only pure CPU contracts. Integration
# tests for GeometryScene, Studio and physics require full native QA.
foreach(cave_test IN ITEMS
        terraweave_caverns_mesh_test
        terraweave_caverns_swap_policy_test
        terraweave_caverns_owner_barrier_test
        terraweave_caverns_preview_pacer_test
        terraweave_caverns_streaming_test
        terraweave_caverns_test
        terraweave_caverns_async_rebuild_test
        terraweave_caverns_dirty_queue_test
        terraweave_caverns_entrances_test
        terraweave_caverns_lod_policy_test
        terraweave_caverns_lod_transition_test
        terraweave_caverns_lod_weld_test
        terraweave_caverns_publication_test
        terraweave_caverns_raycast_test
        terraweave_caverns_seam_gate_test
        terraweave_caverns_shard_seam_test
        terraweave_caverns_snapshot_workers_test)
    add_executable(nemi_${cave_test}
        ${PROJECT_SOURCE_DIR}/tests/${cave_test}.cpp)
    target_include_directories(nemi_${cave_test} PRIVATE
        ${PROJECT_SOURCE_DIR})
    target_compile_features(nemi_${cave_test} PRIVATE cxx_std_20)
    target_link_libraries(nemi_${cave_test} PRIVATE nemi_fledge Threads::Threads)
    nemi_keep_test_asserts(nemi_${cave_test})
    add_test(NAME ${cave_test} COMMAND nemi_${cave_test})
    set_tests_properties(${cave_test} PROPERTIES LABELS "TerraWeave;Caverns;CPU")
endforeach()

# makeEntranceShaftSurface pulls in CavePlanets.cpp, which still queries the game surface.
target_sources(nemi_terraweave_caverns_streaming_test PRIVATE
    ${PROJECT_SOURCE_DIR}/engine/game/Surface.cpp)
