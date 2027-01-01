"""Exercise an installer-specific id through the real interpreted CLI."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage, stage_sources

CHECK = r'''
use encoding
use game/headless_cli as cli
use map_info

fn _read(name:str) -> [u8]! = encoding.bytes(map_info._read(name)?)

test "installer supplies a project tick without an engine module name" {
    let args = ["--project","project","--seed","5","--max-seconds","2"]
    let check = ["--fledge-twin-parity","--require-twins","--twin-ticks","40"]
    let compare = map(args,x=>x)
    for arg in check { push(compare,arg) }
    let parity = cli.run(compare,"","test",_read,(p,b)=>false)
    if parity.code!=0 { fail(parity.error+" "+parity.out) }
    assert contains(parity.out,"clockwork")
    for arg in ["--fledge-twin","clockwork","--verify-restore-at","0","--verify-restore-ticks","20"] { push(args,arg) }
    let live = cli.run(args,"","test",_read,(p,b)=>false)
    if live.code!=0 { fail(live.error+" "+live.out) }
    assert contains(live.out,"Restore OK (fresh serialized)")
}
'''


def verify(work, library):
    pulse = ROOT / "tests/fledge/pulse"
    stage_sources(work, native=pulse / "native/project_native.fdg")
    for item in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", library):
        stage(item, work)
    # Keep the original module's fields and tick logic. Rename only its
    # registration and ECS system so no built-in name can satisfy the test.
    installer = work / "project_native.fdg"
    text = installer.read_text()
    assert 'fn handles(id: str) -> bool = id=="pulse"' in text
    installer.write_text(text.replace('id=="pulse"', 'id=="clockwork"'))
    project = work / "project"
    (project / "native").mkdir(parents=True)
    for name in ("game.json", "map.json"):
        stage(pulse / name, project)
    rules = json.loads((pulse / "rules.json").read_text())
    rules["nativeModules"][0]["id"] = "clockwork"
    (project / "rules.json").write_text(json.dumps(rules))
    # Build the actual nested script through the generator. The installer
    # above supplies the projection, not the generated C++ skeleton.
    body = project / "tick.inc"
    body.write_text("if now%second==0 { return state+third }\nreturn state\n")
    subprocess.run([sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py",
                    "new", "--project", ".", "--id", "clockwork", "--twin-tick", body.name],
                   cwd=project, check=True, stdout=subprocess.PIPE)
    assert (project / "native/clockwork/clockwork.twin.fdg").is_file()
    (work / "project_tick_test.fdg").write_text(CHECK)
    env = dict(os.environ, TMPDIR=str(work), CPATH=str(ROOT))
    for key in ("LIBRARY_PATH", "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"):
        env[key] = str(work) + (os.pathsep + env[key] if env.get(key) else "")
    compiler = os.environ.get("FLEDGE", "fledge")
    subprocess.run([compiler, "fetch", "--locked"], cwd=work, env=env, check=True)
    subprocess.run([compiler, "test", "--feature", "interpreter", "--filter", "installer supplies",
                    "project_tick_test.fdg"], cwd=work, env=env, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp), parser.parse_args().library.resolve())
