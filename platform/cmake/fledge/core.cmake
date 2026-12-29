# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(road_paint)
nemi_fledge_test(turns engine/core/Fixed.cpp engine/core/FixedMath.cpp)
nemi_fledge_test(road_net engine/roads/RoadNet.cpp engine/roads/RoadTypes.cpp engine/roads/RoadNetworkData.cpp
                 engine/core/Fixed.cpp engine/core/FixedMath.cpp engine/data/Json.cpp)
nemi_fledge_test(road_model engine/roads/RoadModel.cpp engine/roads/RoadNet.cpp engine/roads/RoadTypes.cpp engine/roads/RoadNetworkData.cpp
                 engine/core/Fixed.cpp engine/core/FixedMath.cpp engine/data/Json.cpp)
nemi_fledge_test(space_ways)
nemi_fledge_test(pack_file)
target_link_libraries(nemi_fledge_pack_file_tests PRIVATE nemi_pack_writer)
if(TARGET nemi_build_fledge)
    nemi_fledge_test(unpackers)
    target_link_libraries(nemi_fledge_unpackers_tests PRIVATE nemi_unpackers)
    target_compile_definitions(nemi_fledge_unpackers_tests PRIVATE NEMI_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
endif()
nemi_fledge_test(ray_tree)
nemi_fledge_test(map_grid)
target_link_libraries(nemi_fledge_map_grid_tests PRIVATE nemi_game)
nemi_fledge_test(secrets)
nemi_fledge_test(breaking)
nemi_fledge_test(mesh_field)
nemi_fledge_test(atlas_pages engine/atlas/AtlasFormat.cpp engine/data/Json.cpp engine/core/Fixed.cpp)
nemi_fledge_test(road_data engine/roads/RoadTypes.cpp engine/roads/RoadNetworkData.cpp engine/core/Fixed.cpp engine/core/FixedMath.cpp
                 engine/data/Json.cpp)
