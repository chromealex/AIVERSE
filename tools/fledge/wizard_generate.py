"""Create a standalone Fledge game from a plain game using the editor Wizard."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from tools.fledge.build_battle import ROOT, _document
from tools.fledge.headless_data import inputs
from tools.fledge.wizard_export import WIZARD, inventory_project


def generate(project, destination, spec):
    root, target, files, rules, maps = inventory_project(project, destination)
    if not isinstance(spec, dict):
        raise ValueError("expected Wizard answers")
    languages = spec.get("languages", [])
    if not isinstance(languages, list) or any(
            not isinstance(code, str) or not re.fullmatch(r"[a-zA-Z0-9_-]+", code) for code in languages):
        raise ValueError("invalid language identifier")
    if any(WIZARD in path.parents or path.suffix.lower() == ".lua" for path in files):
        raise ValueError("use a plain template without Wizard or Lua sources")
    for path in rules + maps:
        doc = _document(root / path)
        if "wizardData" in doc or any("scripts/wizard/" in item for item in doc.get("scripts", [])):
            raise ValueError("template already uses Wizard")
    compiler = os.environ.get("FLEDGE", "fledge")
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        work = Path(tmp)
        output = work / "project"
        for path in files:
            (output / path).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(root / path, output / path)
        answers = work / "spec.json"
        answers.write_text(json.dumps(spec, ensure_ascii=False, allow_nan=False), encoding="utf-8")
        run = subprocess.run([compiler, "run", "--interpret", "wizard_standalone.fdg",
                              output, ROOT / "tools/wizard/kit", answers],
                             cwd=ROOT / "apps/editor/fledge", capture_output=True, timeout=180)
        if run.returncode or run.stdout.strip() != b"ok":
            raise ValueError("Wizard generation failed")
        options = argparse.Namespace(check=False, wizard_compiler=compiler, wizard_digest=None,
                                     wizard_work=work, wizard_float=False)
        inputs(output, bound=True, catalog=True, wizard=options)
        if target.exists() or target.is_symlink():
            raise ValueError("destination already exists")
        output.rename(target)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("project", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--spec", type=Path)
    args = parser.parse_args()
    try:
        generate(args.project, args.destination, _document(args.spec) if args.spec else {})
    except (OSError, ValueError, KeyError, TypeError, subprocess.TimeoutExpired):
        parser.error("check the template, answers, locked compiler dependencies and output directory")
