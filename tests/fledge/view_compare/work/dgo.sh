cd @WORK@; bash ck.sh | sed -n '/fx_draw/,/exports/p' | grep -v "True\|^f\|^e"
python3 mini.py; gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c mini/nemi_fdg.c -o so/fdg.o; bash dl.sh
