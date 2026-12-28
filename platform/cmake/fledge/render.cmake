# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(texture_files)
nemi_fledge_test(texture_pack)
foreach(test model_bsp model_dae model_files model_games model_gltf model_mdx model_w3d)
    nemi_fledge_test(${test})
    target_link_libraries(nemi_fledge_${test}_tests PRIVATE nemi_models)
endforeach()
