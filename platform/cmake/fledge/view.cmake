# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(interface)
nemi_fledge_test(map_picture)
nemi_fledge_test(effect_file)
nemi_fledge_test(effect_graph engine/data/Json.cpp engine/core/Fixed.cpp)
target_compile_definitions(nemi_fledge_effect_graph_tests PRIVATE EFFECT_DATA="${NEMI_FLEDGE_ROOT}/tests/data/effects")
nemi_fledge_test(particles)
nemi_fledge_test(particle_drawing)
nemi_fledge_test(skeletons engine/spine/SpineSkeleton.cpp)
target_compile_definitions(nemi_fledge_skeletons_tests PRIVATE SPINE_DATA="${NEMI_FLEDGE_ROOT}/tests/data/spine")
foreach(test particles particle_drawing) # over the whole system of particles
  target_link_libraries(nemi_fledge_${test}_tests PRIVATE nemi_fx)
endforeach()
