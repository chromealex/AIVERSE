cd ${REPO}; bash ${REPO}/tests/fledge/compare/media/tools/gather.sh; cp engine/fledge/*.c tests/fledge/system/* tests/data/audio/tone.ogg ${WORK}/lt/; cd ${WORK}/lt; export CPATH=${REPO}
timeout 110 ${FLEDGE} test ${1}_test.fdg 2>&1 | grep -v WARN | python3 -c "
import sys,json
for l in sys.stdin:
  if l[0]==chr(123):
    d=json.loads(l); d.pop(\"warnings\",0); l=str(d)
  print(l.rstrip()[:900])" | tail -40
