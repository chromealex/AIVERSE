# names that the exports of all areas have twice
cd ${REPO}; cat engine/fledge/exports/*.fdg | grep -oP '@export\(\K\w+' | sort | uniq -d
cat engine/fledge/exports/*.fdg | grep -oP '^@export\(\w+\) fn \K\w+' | sort | uniq -d
