cd @WORK@; g++ $(ls so/*.o | grep -vE "o_ps.o|o_emit.o|o_render.o|prof") oldp/*.o -lm -lpthread -o par/sim
