# new code with the new compiler: build, compare, measure
cd @WORK@; F=/tmp/fledgeD python3 mini.py && gcc -O3 -DNDEBUG -fno-fast-math -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c mini/nemi_fdg.c -o sp/fdg_q.o; cd sp
O="old.o new.o new_impl.o o1.o o2.o ../so/o_Json.o ../so/o_Fixed.o"; g++ fdg_q.o main.o $O -lm -lpthread -o cmp_q; g++ -static -no-pie /tmp/samp.o fdg_q.o $O -lm -lpthread -o samp 2>/dev/null
export TOL=0.01; (./cmp_q $(seq -f d/%g 0 999) | tail -2 & ./cmp_q $(seq -f d/%g 100000 100060) | tail -2 & wait)
bash /tmp/quiet.sh sh -c "./cmp_q s d/mini d/100001 d/100005 d/100007 d/5 d/17 d/33"
