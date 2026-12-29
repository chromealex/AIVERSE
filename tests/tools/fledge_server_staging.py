"""Check standalone network entry points without binding any port."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, NETWORK, stage, stage_host, stage_sources


def main():
    failed = False
    for name in reversed(NETWORK):
        with tempfile.TemporaryDirectory() as temp:
            folder = Path(temp)
            stage_sources(folder)
            stage_host(folder, name)
            for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock"):
                stage(path, folder)
            if name == "server":
                (folder / "standalone_build.fdg").write_text('const PREFIX = "check|"\n', encoding="utf-8")
            assert (folder / "match_ports.fdg").exists() == (name == "server")
            assert (folder / "SocketHost.c").is_file()
            proc = subprocess.run([os.environ.get("FLEDGE", "fledge"), "check", "main.fdg"],
                                  cwd=folder, capture_output=True, text=True)
            print(name, proc.returncode, (proc.stdout + proc.stderr)[:900])
            if proc.returncode:
                failed = True
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
