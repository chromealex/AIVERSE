"""Carry an accepted script through Git and the interpreter's actual parity report."""
import argparse
import base64
import contextlib
import io
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/agent_bridge"))
import carry_over
import native_module
from store import Store

IMAGE = base64.b64encode(b"\x89PNG\r\n\x1a\n" + (13).to_bytes(4, "big") + b"IHDR"
                         + (1).to_bytes(4, "big") * 2 + b"\x08\x06\0\0\0" + b"\0" * 4).decode()


def exercise(work, exe):
    project = work / "project"
    project.mkdir()
    for name in ("game.json", "rules.json", "map.json"):
        shutil.copyfile(ROOT / "tests/fledge/pulse" / name, project / name)
    for args in (["init", "-q", "-b", "work"], ["config", "user.name", "test"],
                 ["config", "user.email", "test@example.invalid"], ["add", "."], ["commit", "-qm", "base"]):
        subprocess.run(["git", *args], cwd=project, check=True, capture_output=True)
    name = "native/pulse/pulse.twin.fdg"
    source = (ROOT / "tests/livepatch/twins/pulse.twin.fdg").read_text()
    bundle = native_module.bundle([(name, None, source)])
    db = work / "store.sqlite"
    store = Store(db)
    session = store.create_session("a"*40, "b"*64)
    agent, device = session["agent_token"], session["device_token"]
    fb, pid = "1"*32, "2"*32
    store.submit_feedback(device, fb, 1, 7, 42, 0, "test script", IMAGE, IMAGE)
    store.propose_patch(agent, fb, pid, "Logic", "fledge:pulse", base64.b64encode(source.encode()).decode())
    store.report_patch(device, pid, "accepted", "receipt")
    store.record_project_patch(agent, pid, bundle["files"], bundle["diff_base64"])
    args = ["--project", str(project), "--patch-id", pid, "--store", str(db), "--token", agent]
    changed = work / "changed.json"
    changed.write_text(json.dumps(native_module.bundle([(name, None, source + "// altered\n")])))
    with contextlib.redirect_stderr(io.StringIO()) as err:
        assert carry_over.main(args + ["--bundle", str(changed)]) == 2
    assert "differs from the accepted project patch" in err.getvalue()
    assert not (project / name).exists()
    with contextlib.redirect_stdout(io.StringIO()) as result:
        assert carry_over.main(args + ["--build-cmd", f'"{exe}" --project . --max-seconds 1 --fledge-twin pulse',
                                       "--parity-cmd", f'"{exe}" --project . --fledge-twin-parity --twin-ticks 300 --require-twins']) == 0
    assert json.loads(result.getvalue())["status"] == "carried_over"
    logic = store.patch_state(agent, pid)["logic"]
    assert logic["script"] == "in_build" and logic["twin_parity"]["ticks"] == 300
    print("Accepted Fledge source, Git carry-over, real Pulse run and 300-tick parity passed.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    with tempfile.TemporaryDirectory() as work:
        exercise(Path(work), parser.parse_args().executable.resolve())
