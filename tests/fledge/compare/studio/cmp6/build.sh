W=$NEMI_TREE; I="-I$NEMI_COMPARE/cmp6 -I$W -I$W/libraries/include -I$W/libraries/.. -std=c++20 -O1"
cd $NEMI_COMPARE/cmp6
g++ $I -c cmp.cpp -o cmp.o 2>&1 | grep -E "error" | head &
bash $W/tools/fledge/object.sh ed.o editor 2>&1 | tail -3 &
wait
