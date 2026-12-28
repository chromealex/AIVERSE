nemi_native_module(ID world_processes VERSION 1 ENTRY createWorldProcessesModule SOURCES WorldProcessesModule.cpp)
target_link_libraries(nemi_native_world_processes PRIVATE NEMI::libraries)

# Optional physics remains a native-project dependency, never an engine-wide dependency.
if(TARGET NEMI::physics)
    target_compile_definitions(nemi_native_world_processes PRIVATE NEMI_PLANET_FOREST_PHYSICS_HOST=1)
    target_link_libraries(nemi_native_world_processes PRIVATE NEMI::physics)
    target_link_libraries(nemi_native_modules INTERFACE NEMI::physics)
endif()
