cd @WORK@; g++ $(ls so/*.o | grep -vE "/sim|prof") rl/*.o -lm -lpthread -o real && ./real ${1:-7} $(cat real.txt)
