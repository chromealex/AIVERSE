bash ${REPO}/tests/fledge/compare/media/tools/gather.sh; cp ${REPO}/tests/fledge/modules/$1_test.fdg ${WORK}/lt/; F=${FLEDGE}
$F fmt ${REPO}/tests/fledge/modules/$1_test.fdg | grep -v '"ok":true'
cd ${WORK}/lt; timeout 170 $F test $1_test.fdg 2>&1 | python3 -c "
import sys,json
for l in sys.stdin:
  if l[0]=='{':
    d=json.loads(l); d.pop('warnings',0); l=str(d)
  print(l.rstrip()[:1500])"
