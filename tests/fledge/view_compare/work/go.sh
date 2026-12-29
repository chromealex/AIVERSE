cd @REPO@; (FLEDGE=@FLEDGE@ timeout 110 python3 tools/fledge/generate.py nemi_fdg | tail -1); cd ../fz;  bash rc.sh 2>&1 | grep error; bash re.sh;bash par.sh; (par/sim 0 40 0 & par/sim 100 130 1 & wait)
for k in 1 2 3 4; do bash real.sh 25 > r$k.txt; tail -1 r$k.txt; done; python3 best.py
