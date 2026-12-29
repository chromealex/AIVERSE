g++ -x c++ -std=c++20 -O2 -w -I. -c prof.cc -o /tmp/prof.o; g++ /tmp/prof.o old.o new.o new_impl.o o1.o o2.o fdg.o ../so/o_Json.o ../so/o_Fixed.o -lm -lpthread -o prof
for w in o n; do (valgrind --tool=callgrind --callgrind-out-file=cg$w ./prof $w $1 >/dev/null 2>&1; callgrind_annotate cg$w > cg$w.t) & done; wait
for w in o n; do echo "== $w per frame"; awk '/ \(/{gsub(",","",$1); if($1+0>400000) {n=$0; sub(/^.*\?\?\?:/,"",n); sub(/^.*sysdeps/,"",n); printf "%7.0f %s\n",$1/20000,substr(n,1,100)}}' cg$w.t | head -${2:-22}; done
