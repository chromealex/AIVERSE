"""Compare the two compiled runners on custom project scripts."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def fixture(project, module, body="SOURCE"):
    source = (ROOT / f"tests/fledge/modules/project_{module}_test.fdg").read_text()

    def literal(name):
        match = re.search(r'^const ' + name + r'=@"((?:[^"]|"")*)"$', source, re.S | re.M)
        if not match:
            raise ValueError("Missing project fixture " + name)
        return match[1].replace('""', '"')

    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    level, rules = ("EMPTY", "PLAIN") if body == "ABSENT" else ("MAP", "RULES")
    for path, key in (("a.json", level), ("rules.json", rules), ("scripts/custom.lua", body)):
        (project / path).write_text(literal(key))
    if module == "services":
        (project / "tiles.json").write_text(literal("TILES"))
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


def mixed(project, templates, runners, floating):
    # Both files declare on_start. Final globals differ by registration order.
    (project / "scripts/lib").mkdir(parents=True)
    (project / "game.json").write_text('{"maps":[{"file":"a.json"}]}')
    (project / "a.json").write_text(json.dumps({
        "size": [12, 12], "players": [{"team": 1}, {"team": 2}],
        "entities": [{"type": "drone", "owner": 1, "pos": [2, 2]},
                     {"type": "drone", "owner": 2, "pos": [9, 9]}]}))
    for template, script in (("extraction", "raid.lua"), ("perk_arena", "perks.lua"),
                             ("scripted", "rules.lua"), ("scripted", "abilities.lua"),
                             ("scripted", "lib/util.lua")):
        data = (templates / template / "scripts" / script).read_bytes()
        if template != "scripted":
            data = data.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
        (project / "scripts" / script).write_bytes(data)
    for order, fixed, real in (
        (["raid", "rules", "abilities", "perks"], "7f47f937f4297ca7", "bcd2027f5a6e88e7"),
        (["rules", "abilities", "perks", "raid"], "bd2942a8be87d4d2", "93ad824f29f664d2"),
    ):
        (project / "rules.json").write_text(json.dumps({
            "types": {"drone": {"health": {"max": 90}}},
            "scripts": [f"scripts/{name}.lua" for name in order]}))
        native, fledge = [events(exe, project, 3) for exe in runners]
        expected = real if floating else fixed
        if native != fledge or "Checksum: " + expected not in native:
            raise ValueError("Mixed on_start registration changed for " + order[0])
        print("mixed", order[0], expected, flush=True)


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
        mixed(Path(work) / "mixed", args.templates, runners, args.floating)
        for name, seconds, fixed, floating in (
            ("spatial", 1, "c2302caa6885ba9c", "b1f7b1380b469527"),
            ("spatial_errors", 1, "60cd745f3159a843", "98cb4444d53dc424"),
            ("spatial_absent", 1, "acfe751884b73a2e", "cb7ab338924038ee"),
            ("grid", 1, "a058d8a7214640dc", "42158c18e2e37760"),
            ("grid_errors", 1, "4430c1254b4cf3c5", "2a9b8145ea96b329"),
            ("services", 1, "9bcd548611db817a", "8d73b9cb4c8aa494"),
            ("services_free", 1, "484a07295bdc9745", "8ebd67f966b5537b"),
            ("services_errors", 1, "0d0c7c5f67c52db1", "95767d94903e16e1"),
            ("prompts", 1, "a23f893cee2e8543", "8fae5f7693729054"),
            ("prompts_errors", 1, "1fcbc00c8dc5c4d9", "52f65252542a2904"),
            ("prompts_clip", 1, "fa921c5f90be1190", "e8e2c69e5406995b"),
            ("prompts_meta", 1, "5c910171f83084d1", "3cb7f5b90e0ad10e"),
            ("driving", 1, "e252906016583ea5", "27b413e9b433756e"),
            ("driving_errors", 1, "897c7b4fdec8fe50", "a0308347ff7b0e2f"),
            ("commerce", 1, "f8a7b78f2a7aa392", "f9fcb6469b78dbd8"),
            ("commerce_errors", 1, "4c72bb91ebc08ec3", "69d8631ff8e4c589"),
            ("commerce_pack", 1, "903586ffad35b2f3", "88c2fc05c6d64579"),
            ("career", 1, "ba25cd90cf02009f", "7f6ea74f989cfd1b"),
            ("career_errors", 1, "de7de69572f7b232", "ec02fd55b9e7bccd"),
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
            elif name.endswith("_errors"):
                fixture(project, name.removesuffix("_errors"), "BAD")
            elif name in ("commerce_pack", "prompts_clip", "prompts_meta", "services_free", "spatial_absent"):
                module, key = name.split("_")
                fixture(project, module, key.upper())
            else:
                receipt = fixture(project, name)
            native, fledge = [events(exe, project, seconds) for exe in runners]
            expected = floating if args.floating else fixed
            if native != fledge or "Checksum: " + expected not in native:
                raise ValueError(name + " script log or checksum mismatch")
            if receipt and "[script t=2] " + receipt not in native:
                raise ValueError("Missing or changed extraction receipt")
            print(name, expected, flush=True)
            if args.benchmark and (template or name in ("career", "commerce", "driving", "prompts", "services", "grid", "spatial")):
                subprocess.run([sys.executable, ROOT / "tools/fledge/headless_speed.py", *runners, project,
                                "--seed", "7", "--seconds", "120", "--repeats", "8"], check=True)


if __name__ == "__main__":
    main()
