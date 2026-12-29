# many.sh first count parts: compares sums of old and new on more seeds, 4 at a time
cd ${WORK}/srv/lib; mkdir -p ../m
for i in 0 1; do F=$(($1+i*$2)); for v in old new; do (timeout 55 ./lobby.$v $2 $F 2>../m/$v.$i.err | sed -E 's/run[0-9]+/run/;s/[0-9]{8}-[0-9]{6}/T/' > ../m/$v.$i) & done; done; wait
for i in 0 1; do cat ../m/old.$i.err ../m/new.$i.err; diff -a ../m/old.$i ../m/new.$i | head -6 | cut -c1-200; done
