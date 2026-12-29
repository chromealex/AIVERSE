# FBX files, the passes of the 3D renderer and PRISMA; the rest of engine/render is in render.cmake.
nemi_fledge_test(model_fbx)
target_link_libraries(nemi_fledge_model_fbx_tests PRIVATE nemi_models)
nemi_fledge_test(post_frame)
target_link_libraries(nemi_fledge_post_frame_tests PRIVATE nemi_postfx_data)
