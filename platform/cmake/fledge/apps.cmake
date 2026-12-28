# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]), and for those of the editor, whose library
# is nemi_editor_fledge, nemi_editor_fledge_test(name [sources...]).
function(nemi_editor_fledge_test name)
    nemi_fledge_test(${name} ${ARGN})
    target_link_libraries(nemi_fledge_${name}_tests PRIVATE nemi_editor_fledge)
endfunction()
nemi_editor_fledge_test(resource_repair)
nemi_fledge_test(match_rules)
nemi_editor_fledge_test(atlas)
target_link_libraries(nemi_fledge_atlas_tests PRIVATE nemi_atlas_builder)
nemi_editor_fledge_test(pictures)
target_link_libraries(nemi_fledge_pictures_tests PRIVATE nemi_branding)
nemi_editor_fledge_test(ui_kit)
nemi_editor_fledge_test(ground)
