"""Require output before opening the save reader. Run with native and Fledge executables on POSIX."""
import os
from pathlib import Path
import selectors
import subprocess
import sys
import tempfile

import fledge_project_hooks as hooks


def check(program, game):
    pipe = game.parent / "checkpoint"
    os.mkfifo(pipe)
    # Exceed normal stdio buffering before the writer blocks at the checkpoint.
    with subprocess.Popen([program, "--project", game, "--seed", "1", "--workers", "0",
                           "--max-seconds", "27", "--save-at", "26", "--save", pipe],
                          cwd=game.parent, stdout=subprocess.PIPE, stderr=subprocess.PIPE) as runner:
        try:
            with selectors.DefaultSelector() as selector:
                selector.register(runner.stdout, selectors.EVENT_READ)
                prefix = b""
                while len(prefix) < 512:
                    assert selector.select(15), "no match output before the checkpoint"
                    chunk = os.read(runner.stdout.fileno(), 4096)
                    assert chunk, "runner exited before writing diagnostics"
                    prefix += chunk
                assert prefix.startswith(b"Match: ") and b"[script t=" in prefix, prefix[:80]
                assert runner.poll() is None
            # The save is deliberately left blocked. Do not retain a partial save.
        finally:
            if runner.poll() is None:
                runner.kill()
            runner.communicate(timeout=10)
            pipe.unlink()


def main():
    if len(sys.argv) != 3:
        raise SystemExit("usage: fledge_headless_live.py NATIVE FLEDGE")
    with tempfile.TemporaryDirectory() as work:
        game = hooks.project(Path(work), "scripts/log.lua", """on("tick", function(tick)
  game.log("dispatch=01234567890123456789012345678901234567890123456789" .. tick)
end)
""")
        for program in sys.argv[1:]:
            check(Path(program).resolve(), game)
            print("output before save OK", flush=True)


if __name__ == "__main__":
    main()
