cd @WORK@; g++ $(ls so/*.o | grep -vE "/sim|prof|o_ps.o|o_emit.o|o_render.o") rd/*.o oldp/*.o -lm -lpthread -o rdraw && ./rdraw ${1:-15} $(cat real.txt)
