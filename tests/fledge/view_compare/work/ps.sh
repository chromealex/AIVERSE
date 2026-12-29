# particle steps: new compiler, compare with the old code, measure
cd @WORK@; F=${F:-/tmp/fledgeD} python3 mini.py && gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c mini/nemi_fdg.c -o so/fdg.o || exit 1
bash par.sh; (par/sim 0 40 0 | tail -2 & par/sim 100 130 1 | tail -2 & wait)
g++ $(ls so/*.o | grep -vE "/sim|prof") rl/*.o -lm -lpthread -o real_c; bash /tmp/quiet.sh ./real_c 25 $(cat real.txt) | grep -v "inf\|expected\|unknown"
