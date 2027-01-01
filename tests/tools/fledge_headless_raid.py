"""Compare the two compiled runners on custom raid scripts, including receipts."""
import argparse
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def fixture(project):
    source = (ROOT / "tests/fledge/modules/project_raid_test.fdg").read_text()

    def literal(name):
        match = re.search(r'^const ' + name + r'=@"(.*?)"$', source, re.S | re.M)
        if not match:
            raise ValueError("Missing raid fixture " + name)
        return match[1].replace('""', '"')

    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    for path, key in (("a.json", "MAP"), ("rules.json", "RULES"), ("scripts/custom.lua", "SOURCE")):
        (project / path).write_text(literal(key))
    return literal("RECEIPT")


def extraction(project, templates):
    original = templates / "extraction"
    (project / "maps").mkdir()
    for path in ("game.json", "maps/salvage.json", "maps/crossfire.json"):
        shutil.copyfile(original / path, project / path)
    rules = (original / "rules.json").read_bytes()
    if rules.count(b"scripts/raid.lua") != 1:
        raise ValueError("Extraction script registration changed")
    (project / "rules.json").write_bytes(rules.replace(b"scripts/raid.lua", b"scripts/custom.lua"))
    shutil.copyfile(original / "scripts/raid.lua", project / "scripts/custom.lua")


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
            ("receipt", 1, "fa23882110f1aa29", "a30870a843dde806"),
            ("extraction", 3, "9793219cbb34baf5", "da3702b890115779"),
        ):
            project = Path(work) / name
            (project / "scripts").mkdir(parents=True)
            receipt = fixture(project) if name == "receipt" else extraction(project, args.templates)
            native, fledge = [events(exe, project, seconds) for exe in runners]
            expected = floating if args.floating else fixed
            if native != fledge or "Checksum: " + expected not in native:
                raise ValueError(name + " script log or checksum mismatch")
            if receipt and "[script t=2] " + receipt not in native:
                raise ValueError("Missing or changed extraction receipt")
            print(name, expected, flush=True)
            if args.benchmark and name == "extraction":
                subprocess.run([sys.executable, ROOT / "tools/fledge/headless_speed.py", *runners, project,
                                "--seed", "7", "--seconds", "120", "--repeats", "8"], check=True)


if __name__ == "__main__":
    main()
