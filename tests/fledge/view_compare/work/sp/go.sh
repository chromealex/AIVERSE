cd @WORK@/sp; bash all.sh; chmod +x cmp; g++ -static -no-pie /tmp/samp.o old.o new.o new_impl.o o1.o o2.o fdg.o ../so/o_Json.o ../so/o_Fixed.o -lm -lpthread -o samp 2>/dev/null
export TOL=0.01; (./cmp $(seq -f d/%g 0 999) & ./cmp $(seq -f d/%g 100000 100060) & wait)
bash /tmp/quiet.sh sh -c "./cmp s d/mini d/100001 d/100005 d/100007 d/5 d/17 d/33"
