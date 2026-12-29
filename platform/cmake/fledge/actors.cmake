# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
foreach(name people_walk people_studio sculpt_draw)
    nemi_fledge_test(${name})
    target_link_libraries(nemi_fledge_${name}_tests PRIVATE nemi_vivid_human)
endforeach()
