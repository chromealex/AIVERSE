cd $NEMI_COMPARE/cmp19; W=../wt; g++ -std=c++20 -O2 -w -I. -I$W -c cmp.cpp -o cmp.o & for f in Markup MarkupStories; do g++ -std=c++20 -O1 -I$W -c $W/engine/markup/fledge/$f.cpp -o $f.o & done; wait
g++ -o cmp cmp.o Markup.o MarkupStories.o dep_*.o fdg.o -lpthread 2>&1 | grep -oE "undefined ref.*|error.*" | sort -u | head
