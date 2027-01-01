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
    registry = ROOT / "examples/native/universal_ai_gather/native/project_server.fdg"
    options = [(name, None) for name in reversed(NETWORK)] + [("server", registry)]
    for name, binding in options:
        with tempfile.TemporaryDirectory() as temp:
            folder = Path(temp)
            stage_sources(folder, server=binding)
            expected = binding or ENGINE / "project_server.fdg"
            assert (folder / "project_server.fdg").read_bytes() == expected.read_bytes()
            stage_host(folder, name)
            for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock"):
                stage(path, folder)
            if name == "server":
                (folder / "standalone_build.fdg").write_text('const PREFIX = "check|"\n', encoding="utf-8")
            assert (folder / "match_ports.fdg").exists() == (name == "server")
            assert (folder / "SocketHost.c").is_file()
            modes = ([], ["--feature", "float"]) if name == "voxel-server" else ([],)
            for flags in modes:
                proc = subprocess.run([os.environ.get("FLEDGE", "fledge"), "check", *flags, "main.fdg"],
                                  cwd=folder, capture_output=True, text=True)
                print(name if not binding else "community server", flags, proc.returncode, (proc.stdout + proc.stderr)[:900])
                if proc.returncode:
                    failed = True
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
