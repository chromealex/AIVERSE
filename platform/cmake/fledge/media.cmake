# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(sound)
nemi_fledge_test(voice_net)
nemi_fledge_test(video_file ${CMAKE_CURRENT_SOURCE_DIR}/engine/video/Mp4.cpp)
nemi_fledge_test(net)
target_link_libraries(nemi_fledge_net_tests PRIVATE nemi_net)
nemi_fledge_test(net_message)
target_link_libraries(nemi_fledge_net_message_tests PRIVATE nemi_net)
