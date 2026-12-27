# Existing full-native Caverns fixtures. Included after the owning targets
# are defined, never from the portable smoke-test directory.
function(nemi_caverns_native_fixture suffix labels)
    set(test_name terraweave_caverns_${suffix}_test)
    add_executable(nemi_${test_name} ${PROJECT_SOURCE_DIR}/tests/${test_name}.cpp)
    target_link_libraries(nemi_${test_name} PRIVATE ${ARGN})
    nemi_keep_test_asserts(nemi_${test_name})
    add_test(NAME ${test_name} COMMAND nemi_${test_name})
    set_tests_properties(${test_name} PROPERTIES LABELS "TerraWeave;Caverns;${labels}")
endfunction()

foreach(suffix IN ITEMS edit_runtime editor_visual_preview multinav surface_cut)
    nemi_caverns_native_fixture(${suffix} "CPU;ECS" nemi_engine nemi_world Threads::Threads)
endforeach()

foreach(suffix IN ITEMS batch_geometry edit_presentation geometry_scene mixed_shard presentation resident shard_gpu_host stage6)
    nemi_caverns_native_fixture(${suffix} "CPU;Renderer3D" nemi_models nemi_world nemi_zstd_dec Threads::Threads)
endforeach()

if(NEMI_ENABLE_PHYSICS AND TARGET NEMI::physics)
foreach(suffix IN ITEMS authored_nav_stage box3d empty_tile shadow_owners volume_collision_nav)
    nemi_caverns_native_fixture(${suffix} "PHYSICS" nemi_models nemi_world NEMI::physics)
endforeach()
endif()

if(TARGET nemi_editor_core)
foreach(suffix IN ITEMS editor)
    nemi_caverns_native_fixture(${suffix} "EDITOR;MCP" nemi_editor_core nemi_zstd_dec)
endforeach()
endif()
