"""Check compiler-free AUTO and both build guards on a trusted Lua project kit."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

from fledge_headless_kit_auto import FIXTURE, ROOT

sys.path.insert(0, str(ROOT))
from tools.fledge.build_battle import _document


def exercise(source, project, work):
    # This explicit test operates only on private copies, never the originals.
    kit = work / "project kit"
    game = work / "game copy"
    build = work / "same cache"
    for original, copy in ((source, kit), (project, game)):
        if work.is_relative_to(original):
            raise ValueError("the temporary directory must be outside the inputs")
        shutil.copytree(original, copy, symlinks=True)
    manifest = kit / "manifest.json"
    assert not manifest.is_symlink()
    meta = json.loads(manifest.read_bytes())
    digest = meta["catalog"]
    assert isinstance(digest, str) and len(digest) == 64
    env = os.environ.copy()
    for key in ("FLEDGE", "FLEDGE_HOME", "NEMI_FLEDGE_SOURCE", "NEMI_FLEDGE_HEADLESS_KIT",
                "NEMI_FLEDGE_COMMUNITY_KIT"):
        env.pop(key, None)
    options = ["cmake", "-S", FIXTURE, "-B", build, "-DEXPECT=TRACK",
               "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DNEMI_FLEDGE_SOURCE:PATH=",
               "-DNEMI_FLEDGE_COMMUNITY_HOST=OFF", f"-DNEMI_CONTENT_DIR={game}",
               f"-DNEMI_FLEDGE_HEADLESS_KIT:PATH={kit}", f"-DNEMI_NUMERIC_MODE={meta['mode']}"]
    if sys.platform == "darwin":
        options.append(f"-DCMAKE_OSX_ARCHITECTURES={meta['arch']}")

    def configure(expected, case):
        result = subprocess.run(options, env=env, capture_output=True, timeout=180)
        assert not result.returncode, (case, "configuration failed")
        selected = (build / "selection.txt").read_text().strip()
        assert selected == expected, (case, selected, expected)

    def guard(kind, success, case):
        target = f"nemi_headless_{kind}_check"
        run = subprocess.run(["cmake", "--build", build, "--target", target],
                             env=env, capture_output=True, timeout=180)
        if success:
            assert not run.returncode, (case, target, "unexpected failure")
        else:
            marker = b"Headless kit:" if kind == "kit" else b"Project inputs changed"
            assert run.returncode and marker in run.stdout + run.stderr, (case, target, "expected rejection")

    def change(path, replacement, case, guards):
        assert path.resolve() == path and path.is_relative_to(work)
        stamp = path.stat()
        original = path.read_bytes()
        assert replacement != original
        for data, expected in ((replacement, "OFF"), (original, "ON")):
            path.write_bytes(data)
            os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
            assert path.stat().st_mtime_ns == stamp.st_mtime_ns
            if expected == "OFF":
                for kind in guards:
                    guard(kind, False, case)
            configure(expected, case)
        for kind in guards:
            guard(kind, True, case)

    configure("ON", "original")
    both = ("data", "kit")
    for kind in both:
        guard(kind, True, "original")

    # Prefer the indirectly loaded grid.lua so tracking just the entry point
    # cannot pass. Other explicit projects can exercise a different helper.
    scripts = game / "scripts"
    script = scripts / "lib/grid.lua"
    if not script.is_file():
        choices = sorted(p for p in scripts.rglob("*.lua") if "view" not in p.relative_to(scripts).parts)
        assert choices, "a project with simulation scripts is required"
        script = next((p for p in choices if p.parent == scripts / "lib"), choices[0])
    assert script.resolve() == script and script.is_relative_to(game)
    change(script, script.read_bytes() + b"\n-- changed import\n", "import", both)

    # Change the registration on the map itself, keeping the manifest intact.
    path = game / _document(game / "game.json")["maps"][0]["file"]
    assert path.resolve() == path and path.is_relative_to(game)
    doc = _document(path)
    doc["scripts"] = [] if doc.get("scripts") else [script.relative_to(game).as_posix()]
    change(path, json.dumps(doc).encode(), "map registration", both)

    wrong = ("1" if digest[0] == "0" else "0") + digest[1:]
    change(manifest, json.dumps(dict(meta, catalog=wrong)).encode(), "wrong catalog", ("kit",))
    change(manifest, b"{", "malformed manifest", ("kit",))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("kit", type=Path)
    parser.add_argument("project", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        exercise(args.kit.resolve(), args.project.resolve(), Path(work).resolve())
    print("Compiler-free Lua project kit selection and stale-input checks passed")


if __name__ == "__main__":
    main()
