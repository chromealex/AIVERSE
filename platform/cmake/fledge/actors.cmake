# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
foreach(name people_walk people_studio sculpt_draw sculpt_sent)
    nemi_fledge_test(${name})
    target_link_libraries(nemi_fledge_${name}_tests PRIVATE nemi_vivid_human)
endforeach()
nemi_fledge_test(face_stream)
target_link_libraries(nemi_fledge_face_stream_tests PRIVATE nemi_vivid_human nemi_vivid_actor nemi_vivid_render)
nemi_fledge_test(match_people)
target_link_libraries(nemi_fledge_match_people_tests PRIVATE nemi_game nemi_actor)
