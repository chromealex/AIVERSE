"""Run Fledge parity without the legacy discovery module or any Lua sources.

Usage: fledge_parity_isolation.py LIBNEMI_SCRIPT [--float]
"""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import ENGINE, stage

CHECK = r'''
use game/interpreted_twins as twins
use game_data as data
use headless_options as cli
use map_info

fn _read(name:str) -> str! {
    if ends_with(name,".lua") { fail("unexpected legacy script access") }
    return map_info._read(name)?
}

fn _compare(project:str,status:int) -> data.Node! {
    let a = cli.parse(["--fledge-twin-parity","--seed","37","--twin-ticks","42","--require-twins"],project)?
    let result = twins.compare(a,_read)?
    assert result.code==status&&starts_with(result.out,"FLEDGE TWIN PARITY ")
    return data.parse(result.out[len("FLEDGE TWIN PARITY ")..])?
}

test "isolated parity runs a real Fledge twin and reports the first disagreement" {
    let good = _compare("match",0)?
    assert data.write(good)==@"{""ok"":true,""ticks"":42,""twinned"":[""income""],""missing"":[],""refused"":[],""firstDivergence"":-1,""differences"":[],""errors"":{},""seed"":37}"
    let missing = _compare("absent",1)?
    assert data.write(missing)==@"{""ok"":false,""ticks"":42,""twinned"":[],""missing"":[""income""],""refused"":[],""firstDivergence"":-1,""differences"":[],""errors"":{},""seed"":37}"
    let changed = _compare("field",1)?
    assert data.member(changed,"firstDivergence").text=="1"&&data.member(changed,"ticks").text=="1"
    assert data.write(data.member(changed,"differences"))==@"[{""module"":""income"",""key"":""amount"",""compiled"":""327680"",""interpreted"":""327681""}]"
    let world = _compare("world",1)?
    assert data.member(world,"firstDivergence").text=="21"&&data.member(world,"ticks").text=="21"
    assert len(data.member(world,"differences").items)==0
    assert data.text_in(world,"note","")=="module state is equal: the twin changed the world or players differently"
}
'''


def project(work, name, source):
    pulse = ROOT / "tests/fledge/pulse"
    folder = work / name
    (folder / "native").mkdir(parents=True)
    for path in ("game.json", "map.json"):
        shutil.copyfile(pulse / path, folder / path)
    rules = json.loads((pulse / "rules.json").read_bytes())
    rules["nativeModules"] = [{"id": "income"}]
    rules["resources"] = {"gold": {"kind": "stock", "start": 0}}
    (folder / "rules.json").write_text(json.dumps(rules))
    if source:
        (folder / "native/income.twin.fdg").write_text(source, encoding="utf-8")


def verify(work, library, floating):
    # Shared simulation owners may still support legacy projects transitively.
    # Neither parity layer may delegate to a legacy discovery or Lua VM owner.
    for name in ("headless_parity", "interpreted_twins"):
        source = (ENGINE / "game" / (name + ".fdg")).read_text(encoding="utf-8")
        imports = re.findall(r"^\s*use\s+([\w/]+)", source, re.MULTILINE)
        for dependency in imports:
            leaf = dependency.split("/")[-1]
            assert not (leaf == "headless_twins" or "lua" in leaf or
                        (leaf.startswith("twin_") and leaf not in ("twin_hook", "twin_parity"))), dependency
        assert ".twin.lua" not in source and '"lua:"' not in source

    game = work / "game"
    game.mkdir()
    for path in (ENGINE / "game").glob("*.fdg"):
        if path.name != "headless_twins.fdg":
            stage(path, game)
    for path in [*ENGINE.glob("*.fdg"), *ENGINE.glob("*.c"), ENGINE / "fledge.toml",
                 ENGINE / "fledge.lock", library]:
        if not path.name.endswith("_test.fdg"):
            stage(path, work)
    source = (ROOT / "examples/native/income/income.twin.fdg").read_text(encoding="utf-8")
    project(work, "match", source)
    project(work, "absent", None)
    project(work, "field", source.replace("return amount", "return amount+1"))
    project(work, "world", source.replace("now%rate==0", "now==0"))
    assert not (game / "headless_twins.fdg").exists() and not list(work.rglob("*.lua"))
    (work / "isolation_test.fdg").write_text(CHECK, encoding="utf-8")
    compiler = os.environ.get("FLEDGE", "fledge")
    env = dict(os.environ, TMPDIR=str(work), CPATH=str(ROOT))
    for key in ("LIBRARY_PATH", "DYLD_LIBRARY_PATH" if sys.platform == "darwin" else "LD_LIBRARY_PATH"):
        env[key] = str(work) + (os.pathsep + env[key] if env.get(key) else "")
    subprocess.run([compiler, "fetch", "--locked"], cwd=work, env=env, check=True)
    features = ["--feature", "interpreter"]
    if floating:
        features += ["--feature", "float"]
    output = subprocess.check_output([compiler, "test", *features, "--filter", "isolated parity",
                                      "isolation_test.fdg"], cwd=work, env=env, text=True)
    result = json.loads(output.splitlines()[-1])
    assert result["ok"] and result["passed"] == 1, result
    print("Isolated Fledge parity passed for match, missing twin, field and world differences.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("library", type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        verify(Path(temp), args.library.resolve(strict=True), args.float)
