. "$(dirname "${BASH_SOURCE[0]}")/../env.sh"
cd $OLD; FLEDGE=$FLEDGE python3 tools/fledge/generate.py > $WORK/genold.txt 2>&1; tail -c 200 $WORK/genold.txt
sed "s|cd $REPO;|cd $OLD;|; s|$WORK/objlist|$WORK/objlistold|g; s|$WORK/allfdg.o|$WORK/allfdg_old.o|; s|$WORK/gen.txt|$WORK/genold.txt|" $HERE/obj.sh > $WORK/objold.sh; bash $WORK/objold.sh nogen
sed -i 's|S=$OLD|S=$OLD|' $HERE/prisma/calls.sh
OLDFDG=$WORK/allfdg_old.o bash $HERE/prisma/calls.sh clang++ old
