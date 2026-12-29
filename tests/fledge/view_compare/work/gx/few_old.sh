# ONLY='view view_tree' bash few_old.sh : a small library, few_old/fdg.o
cd @WORK@; mkdir -p few_old; python3 few_old.py && cd few_old && gcc ${O:--O1} -std=gnu11 -fwrapv -fno-math-errno -ffp-contract=off -fno-strict-aliasing -w -c nemi_fdg.c -o fdg.o; echo few_old
