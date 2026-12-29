f=$1; side=$2; R=$NEMI_TREE
if [ $side = old ]; then root=$NEMI_COMPARE/cmp/oldroot; else root=$R; fi
g++ -std=c++20 -O1 -DNEMI_WITH_MOCK_PLUGINS=1 -Wall -Wextra -I$root -I$R -c $f -o $NEMI_COMPARE/cmp/$side/$(basename $f .cpp).o
