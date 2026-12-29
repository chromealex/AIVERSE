# syntax check of a file of st3 with the flags of the build; $2: a file that is built already, if $1 is new
cd @BUILD@; T=${2:-$1}
[ -f /tmp/cdb.json ] || ninja -t compdb > /tmp/cdb.json
python3 - "$1" "$T" <<'P' > /tmp/syn_$$.sh
import json,sys,re
for c in json.load(open('/tmp/cdb.json')):
    if c['file'].endswith('/'+sys.argv[2]) and ' -c ' in c['command']:
        m=c['command'].replace('@REPO@','@REPO@').replace(sys.argv[2],sys.argv[1])
        m=re.sub(r' (-o|-MF|-MT) \S+','',m); m=m.replace(" -DNDEBUG","").replace(" -c "," -UNDEBUG -DNEMI_BRIDGE_ORIGIN=\\\"x\\\" -c ",1); m=re.sub(r' -M[DMG]* ',' ',m); m=m.replace('ccache ','').replace(' -c ',' -fsyntax-only -c '); print(m); break
P
[ -s /tmp/syn_$$.sh ] || echo "NOT IN THE BUILD: $1"; bash /tmp/syn_$$.sh 2>&1 | grep -E "error|warning" | head -${N:-10} | cut -c1-260; rm /tmp/syn_$$.sh
