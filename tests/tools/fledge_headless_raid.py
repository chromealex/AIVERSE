"""Compare the two compiled runners on custom Raid and Perk Arena scripts."""
import argparse
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def fixture(project, module):
    source = (ROOT / f"tests/fledge/modules/project_{module}_test.fdg").read_text()

    def literal(name):
        match = re.search(r'^const ' + name + r'=@"(.*?)"$', source, re.S | re.M)
        if not match:
            raise ValueError("Missing project fixture " + name)
        return match[1].replace('""', '"')

    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    for path, key in (("a.json", "MAP"), ("rules.json", "RULES"), ("scripts/custom.lua", "SOURCE")):
        (project / path).write_text(literal(key))
    return literal("RECEIPT") if module == "raid" else None


def renamed(project, templates, name):
    original = templates / name
    (project / "maps").mkdir()
    if name == "perk_arena":
        script = "scripts/perks.lua"
        maps = ["maps/arena.json"]
        shutil.copytree(original / "scripts/view", project / "scripts/view")
    else:
        script = "scripts/raid.lua"
        maps = ["maps/salvage.json", "maps/crossfire.json"]
    for path in ["game.json", *maps]:
        shutil.copyfile(original / path, project / path)
    rules = (original / "rules.json").read_bytes()
    if rules.count(script.encode()) != 1:
        raise ValueError(name + " script registration changed")
    (project / "rules.json").write_bytes(rules.replace(script.encode(), b"scripts/custom.lua"))
    shutil.copyfile(original / script, project / "scripts/custom.lua")


def events(exe, project, seconds):
    run = subprocess.run([exe, "--project", ".", "--seed", "7", "--max-seconds", str(seconds)],
                         cwd=project, capture_output=True, text=True, timeout=60, check=True)
    return [s for s in run.stdout.splitlines() if s.startswith(("[script ", "Checksum:"))]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    parser.add_argument("templates", type=Path)
    parser.add_argument("--float", action="store_true", dest="floating")
    parser.add_argument("--benchmark", action="store_true")
    args = parser.parse_args()
    runners = [p.resolve(strict=True) for p in (args.native, args.fledge)]
    if runners[0].samefile(runners[1]):
        parser.error("two different runners required")
    with tempfile.TemporaryDirectory() as work:
        for name, seconds, fixed, floating in (
            ("progression", 1, "686a9d218bb2e3d9", "a13f698bf86d98d4"),
            ("perk_arena", 30, "747c3dd6e67ad453", "90b2621b41184a0a"),
            ("raid", 1, "fa23882110f1aa29", "a30870a843dde806"),
            ("extraction", 3, "9793219cbb34baf5", "da3702b890115779"),
        ):
            project = Path(work) / name
            (project / "scripts").mkdir(parents=True)
            template = name in ("extraction", "perk_arena")
            receipt = None
            if template:
                renamed(project, args.templates, name)
            else:
                receipt = fixture(project, name)
            native, fledge = [events(exe, project, seconds) for exe in runners]
            expected = floating if args.floating else fixed
            if native != fledge or "Checksum: " + expected not in native:
                raise ValueError(name + " script log or checksum mismatch")
            if receipt and "[script t=2] " + receipt not in native:
                raise ValueError("Missing or changed extraction receipt")
            print(name, expected, flush=True)
            if args.benchmark and template:
                subprocess.run([sys.executable, ROOT / "tools/fledge/headless_speed.py", *runners, project,
                                "--seed", "7", "--seconds", "120", "--repeats", "8"], check=True)


if __name__ == "__main__":
    main()
