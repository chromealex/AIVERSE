cd $NEMI_COMPARE/cmp15; timeout 105 stdbuf -oL ./cmp $1 $(cat recipes.txt) > out.txt 2>err.txt; echo "exit $?"; tail -${2:-50} out.txt | cut -c1-900; tail -5 err.txt
