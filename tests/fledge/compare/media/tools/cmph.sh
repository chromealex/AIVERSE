unset JAVA_TOOL_OPTIONS _JAVA_OPTIONS; R=${REPO}; cd ${WORK}/build
(ninja nemi_fledge_android_http_tests 2>&1 | grep -E "error|warning:|FAILED") &
(g++ -std=c++20 -O2 -I$R -I$R/engine/pack/http -I${WORK}/arold/shim ${WORK}/arold/HttpOld.cpp $R/tests/fledge/android_http.cpp -ldl -lpthread -o ${WORK}/arold/http 2>&1 | grep error) ; wait
(timeout 60 ${WORK}/arold/http print > ${WORK}/arold/ha.txt & timeout 60 ./nemi_fledge_android_http_tests print > ${WORK}/arold/hb.txt; wait); diff ${WORK}/arold/ha.txt ${WORK}/arold/hb.txt; cat ${WORK}/arold/ha.txt; for i in 1 2; do timeout 60 ${WORK}/arold/http time; timeout 60 ./nemi_fledge_android_http_tests time; done
