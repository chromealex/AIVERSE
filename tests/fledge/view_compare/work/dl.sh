cd @WORK@; g++ $(ls so/*.o | grep -vE "/sim_|prof|o_ps.o|o_emit.o|o_render.o") dr/*.o oldp/*.o -lm -lpthread -o dr/sim
