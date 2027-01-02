# Read server recordings with native and Fledge headless
Apps, claude/project-thread-85kgdi.
Implementation feadcba842.


Compared the two apps/server and apps/netbot entry points against the
same loopback room. In each run a native and a Fledge bot share one
match. Swapped which one creates via UDP and which joins by WebSocket,
then repeated with the other server. All four plain and four tiled
matches passed. Both readers accepted each recording with 21 ticks,
two commands and one checkpoint. The original assertion looked for
Checksum in replay mode. Both apps/headless/main.cpp and headless_replay
compare the recorded final sum internally and print Replay OK instead.
The check now requires that result, a live checkpoint and identical counts.

After rebuilding both network programs with the new host selection,
root CTest passed fledge_server_netbot and fledge_server_replay 2/2.
The latter requires both standalone targets and uses a relative tileset.
The refreshed headless passed 15/15 fledge_headless_* cases and the
Income comparison with the native runner. Separate native and Fledge
Skirmish runs agreed on the save, AI sidecar and log bytes, rollback,
cross playback and resume at 300 ticks, 22 commands, 15 checkpoints,
checksum 3c15a646098c2951. These were fixed-mode macOS x86-64 runs.

The bot entry point has desktop coverage including the MT stream,
room setup and live matched inputs. Server shutdown remains POSIX only.
Keep native targets for unsupported project bindings and platforms.
Next cover asynchronous world loading in the judge.
