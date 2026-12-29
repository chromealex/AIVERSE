# go.sh compiler dir
mkdir -p $2; cd $2; cp ../q/quick.fdg .; $1 build --release --lib static quick.fdg >/dev/null || $1 build --release --lib static quick.fdg
grep -n "typedef.*fl_arr" quick.h | head -3
gcc -O2 -I. ../b.c -L. -lquick -lm -lpthread -o b && ./b
