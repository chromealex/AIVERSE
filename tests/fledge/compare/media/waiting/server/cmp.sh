# cmp.sh name: builds tests old/new from ${WORK}/srv/t/<name>.cpp and links against the old and new server
cd ${WORK}/srv; F="-O2 -DNDEBUG -std=c++20 -Wall -Wextra"
g++ $F -I${REPO} -c new/engine/net/server/Server.cpp -o lib/Server.o 2>&1 | grep -E "error|warning" | head -30
L="${WORK}/build/libnemi_net_server.a ${WORK}/build/libnemi_net.a ${WORK}/build/libnemi_engine.a ${WORK}/build/libnemi_fledge.a ${WORK}/build/libnemi_system.a -ldl -lm"
g++ $F -I${REPO} -c new/engine/net/server/BattleControl.cpp -o lib/BattleControl.o 2>&1 | grep -E "error|warning" -A3 | head -40
for n in "$@"; do g++ $F -I${REPO} -c t/$n.cpp -o lib/$n.o || exit 1
g++ lib/$n.o ${WORK}/build/libnemi_fledge.a $L -o lib/$n.old; g++ lib/$n.o lib/Server.o lib/BattleControl.o lib/x.a ${WORK}/build/libnemi_fledge.a $L -o lib/$n.new 2>&1 | head -20; done
