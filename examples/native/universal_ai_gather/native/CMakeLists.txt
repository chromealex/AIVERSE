nemi_native_module(ID ai_gather_lab VERSION 1 ENTRY createAiGatherLab SOURCES GatherModule.cpp)
nemi_native_use_libraries(nemi_native_ai_gather_lab behavior)

# Opt-in server-only provider. No transport/provider code in the game module,
# client, editor or deterministic simulation target.
if(TARGET nemi_server AND UNIX AND NOT EMSCRIPTEN AND NOT ANDROID AND NOT IOS)
    target_sources(nemi_server PRIVATE ${CMAKE_CURRENT_LIST_DIR}/CommunityServerExtension.cpp)
    target_link_libraries(nemi_server PRIVATE NEMI::lib_behavior)
endif()
