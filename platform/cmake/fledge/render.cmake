# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(texture_files)
nemi_fledge_test(texture_pack)
nemi_fledge_test(macro_relief engine/render/MacroNormal.cpp)
nemi_fledge_test(strata engine/render/StrataBuilder.cpp)
foreach(test model_bsp model_dae model_files model_games model_gltf model_mdx model_w3d texture_gen)
    nemi_fledge_test(${test})
    target_link_libraries(nemi_fledge_${test}_tests PRIVATE nemi_models)
endforeach()
