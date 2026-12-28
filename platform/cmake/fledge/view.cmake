# CTests of the Fledge parts of this area: nemi_fledge_test(name [sources...]).
nemi_fledge_test(interface)
nemi_fledge_test(map_picture)
nemi_fledge_test(effect_file)
nemi_fledge_test(particles)
target_link_libraries(nemi_fledge_particles_tests PRIVATE nemi_fx) # over the whole system of particles
