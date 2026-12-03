set(bundle "$ENV{TARGET_BUILD_DIR}/$ENV{UNLOCALIZED_RESOURCES_FOLDER_PATH}")
if(NOT IS_DIRECTORY "${bundle}" OR NOT EXISTS "${SCENE}/scene.json")
    message(FATAL_ERROR "Missing Xcode app bundle or museum scene")
endif()
execute_process(COMMAND "${PYTHON}" "${CMAKE_CURRENT_LIST_DIR}/prepare_ios.py" "${SCENE}" "${bundle}/content"
    COMMAND_ERROR_IS_FATAL ANY)
file(COPY "${ASSETS}/" DESTINATION "${bundle}/content/engine")
