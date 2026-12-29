# merges st3 into the main checkout and lands it
cd @REPO@ && git checkout -q -- engine/fledge/generated && git clean -fdq engine/fledge/generated && git merge --no-edit st3-local 2>&1 | tail -2 && export FLEDGE=@FLEDGE@ && (setsid nohup bash tools/fledge/land.sh > /tmp/land2.log 2>&1 </dev/null &)
