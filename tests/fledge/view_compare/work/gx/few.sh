# ONLY='view view_tree' bash few.sh : a small library, few/fdg.o
cd @WORK@; mkdir -p few; python3 few.py && cd few && gcc ${O:--O1} -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c nemi_fdg.c -o fdg.o; echo few
