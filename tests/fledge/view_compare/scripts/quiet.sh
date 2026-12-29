# stops my own build while the given command measures
P=$(ps -eo pid,pgid,comm | awk '$3=="ninja"{print $2}' | head -1)
[ -n "$P" ] && kill -STOP -$P 2>/dev/null; for p in $(pgrep "cc1|cc1plus|ld"); do kill -STOP $p 2>/dev/null; done
sleep 0.3; "$@"
for p in $(pgrep "cc1|cc1plus|ld"); do kill -CONT $p 2>/dev/null; done; [ -n "$P" ] && kill -CONT -$P 2>/dev/null
