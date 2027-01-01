"""Exercise the standalone installer generator and its AUTO data contract."""
import base64
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[2]
PULSE = ROOT / "tests/fledge/pulse"
TOOL = ROOT / "tools/agent_bridge/native_module.py"
INSTALLER = "native/project_native.fdg"
TWIN = "native/clockwork/clockwork.twin.fdg"
BODY = "if now%second==0 { return state+third }\nreturn state\n"


def snapshot(project):
    return {path.relative_to(project).as_posix(): None if path.is_dir() else path.read_bytes()
            for path in project.rglob("*")}


def exercise(work):
    project = work / "Clockwork project"
    project.mkdir()
    for name in ("game.json", "map.json"):
        shutil.copyfile(PULSE / name, project / name)
    rules = json.loads((PULSE / "rules.json").read_bytes())
    del rules["nativeModules"]
    (project / "rules.json").write_text(json.dumps(rules, indent=2) + "\n", encoding="utf-8")
    tick = work / "tick body.fdg"
    tick.write_text(BODY, encoding="utf-8")
    override = ("--twin-tick", tick)
    bundle = work / "changes.json"

    def invoke(*args, status=0):
        result = subprocess.run([sys.executable, "-B", *args], cwd=ROOT, timeout=30, capture_output=True)
        assert result.returncode == status, (result.returncode, result.stderr[:300])
        return result

    def generate(*args, module="clockwork", reject=False):
        before = snapshot(project)
        result = invoke(TOOL, "new", "--fledge", "--project", project, "--id", module,
                        "--param", "period:int=20:1", "--param", "amount:fixed=1.5:0", *args,
                        status=2 if reject else 0)
        dry = "--dry-run" in args
        if dry or reject:
            assert snapshot(project) == before, "failed generation or dry-run changed project"
        if reject:
            assert b"native_module:" in result.stderr and not result.stdout, result.stderr[:300]
            return
        report = json.loads(result.stdout)
        assert report["module"] == module and report["written"] is (not dry)
        return sorted(report["files"])

    def validate():
        check = ("-m", "tools.fledge.headless_data", project)
        assert TWIN in invoke(*check, "--interpreter").stdout.decode().strip().split(";")
        invoke(*check, "--interpreter", "--check", "--installer")
        invoke(*check, "--interpreter", "--check", status=1)
        invoke(*check, status=1)

    for option in ("--logic-setup", "--logic-tick"):
        generate(*override, option, tick, reject=True)
    expected = sorted((INSTALLER, TWIN, "rules.json"))
    assert generate(*override, "--dry-run", "--bundle", bundle) == expected
    preview = json.loads(bundle.read_bytes())
    assert generate(*override, "--bundle", bundle) == expected
    assert json.loads(bundle.read_bytes()) == preview
    first = snapshot(project)
    assert set(first) == {*expected, "game.json", "map.json", "native", "native/clockwork"}
    assert preview["files"] == [
        {"path": name, "bytes": len(first[name]), "sha256": hashlib.sha256(first[name]).hexdigest()}
        for name in expected]
    patch = base64.b64decode(preview["diff_base64"], validate=True)
    for name in expected:
        assert patch.count(b"+++ b/" + name.encode() + b"\n") == 1
    assert b"clockwork" in first[INSTALLER] and b"return state+third" in first[TWIN]
    rules["nativeModules"] = [{"id": "clockwork", "config": {"period": 20, "amount": 1.5}}]
    assert json.loads(first["rules.json"]) == rules
    validate()
    assert generate(*override) == []
    assert generate() == []
    assert snapshot(project) == first
    generate(*override, module="other", reject=True)

    tick.write_text(BODY.replace("state+third", "state+2*third"), encoding="utf-8")
    changed = generate(*override, "--dry-run")
    assert set(changed) == {INSTALLER, TWIN}
    assert generate(*override) == changed
    second = snapshot(project)
    assert set(second) == set(first) and second["rules.json"] == first["rules.json"]
    assert b"return state+2*third" in second[TWIN] and b"return state+third" not in second[TWIN]
    assert generate() == [] and snapshot(project) == second
    validate()

    invoke(TOOL, "new", "--project", project, "--id", "clockwork", status=2)
    assert snapshot(project) == second
    (project / INSTALLER).write_bytes(second[INSTALLER] + b"// local edit\n")
    generate(*override, reject=True)
    # A generated header alone does not authorize overwriting local edits.
    (project / INSTALLER).write_bytes(second[INSTALLER].replace(b"\n", b"\n// Local edit\n", 1))
    generate(*override, reject=True)
    (project / INSTALLER).write_text("// Hand-written installer\n", encoding="utf-8")
    generate(*override, reject=True)
    (project / INSTALLER).write_bytes(second[INSTALLER])
    command = work / "direct.inc"
    command.write_text("return state+word(2)\n", encoding="utf-8")
    direct = ("--twin-command", command)
    generate(*direct, reject=True)
    generate("--command", "40000", reject=True)
    for invalid in ("32767", "61696", "61697", "65536"):
        generate("--command", invalid, *direct, reject=True)
    # A nested key and comments must not receive the top-level registration.
    rules["nativeModules"].insert(0, {"id": "income", "command": 41000})
    prefix = '{\n  "nested": {"nativeModules":[]}, /* other modules */\n'
    document = prefix + json.dumps(rules, indent=2)[1:]
    (project / "rules.json").write_text(document, encoding="utf-8")
    generate("--command", "41000", *direct, reject=True)
    assert generate("--command", "40000", *direct) == expected
    updated = (project / "rules.json").read_text(encoding="utf-8")
    assert updated.startswith(prefix)
    assert updated.replace('"command": 40000, ', "") == document
    assert generate() == []
    generate("--command", "40001", reject=True)
    assert generate(*direct) == []
    command.write_text("return state+word(2)+7\n", encoding="utf-8")
    assert set(generate(*direct)) == {INSTALLER, TWIN}
    for path in (INSTALLER, TWIN):
        assert "return state+word(2)+7" in (project / path).read_text(encoding="utf-8")
    command.write_text("// LOGIC-COMMAND-END\n", encoding="utf-8")
    generate(*direct, reject=True)
    validate()
    (project / "native/CMakeLists.txt").write_text("# Existing native project\n", encoding="utf-8")
    generate(*override, reject=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as root:
        exercise(Path(root))
    print("Fledge generator, patch preview, regeneration, conflict and AUTO checks passed.")
