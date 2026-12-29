cd ${WORK}/srv/lib; mkdir -p ../o; N=${1:-40}; F=${2:-0}
(TR=${WORK}/srv/o/a.tr timeout 50 ./lobby.old $N $F | sed -E 's/run[0-9]+/run/;s/[0-9]{8}-[0-9]{6}/T/' > ../o/a.txt) & (TR=${WORK}/srv/o/b.tr timeout 50 ./lobby.new $N $F | sed -E 's/run[0-9]+/run/;s/[0-9]{8}-[0-9]{6}/T/' > ../o/b.txt) & wait
cmp ../o/a.tr ../o/b.tr; diff -a ../o/a.txt ../o/b.txt | head -8 | cut -c1-200; diff -a ../o/a.tr ../o/b.tr | head -12 | cut -c1-500
