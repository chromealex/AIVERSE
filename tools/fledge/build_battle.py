#!/usr/bin/env python3
"""Build a standalone fixed-point battle or headless CLI with FLEDGE and the locked engine packages."""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine/fledge"
SYSTEM = ROOT / "engine/system/fledge"
TRANSPORT = ("net_ways", "sockets", "lines", "native", "jni", "tls_apple",
             "tls_java", "tls_openssl", "tls_schannel")


def stage(source, folder):
    try:
        (folder / source.name).symlink_to(source, target_is_directory=source.is_dir())
    except OSError:
        # Windows hosts may lack the privilege to create symbolic links.
        if source.is_dir():
            shutil.copytree(source, folder / source.name)
        else:
            shutil.copyfile(source, folder / source.name)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--app", choices=("battle", "headless"), default="battle")
    parser.add_argument("--release", action="store_true", help="enable native optimizations")
    args = parser.parse_args()
    output = args.output.resolve()
    compiler = shutil.which(os.environ.get("FLEDGE", "fledge"))
    if not compiler:
        parser.error("set FLEDGE to the pinned compiler")
    compiler = Path(compiler).resolve()
    expected = (ENGINE / "generated/VERSION").read_text(encoding="utf-8").strip()
    version = subprocess.check_output([compiler, "--version"], text=True).strip()
    if version != expected:
        parser.error(f"engine/fledge/generated/VERSION requires {expected}, found {version}")
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as temp:
        folder = Path(temp)
        for source in [*ENGINE.glob("*.fdg"), *ENGINE.glob("*.c"), ENGINE / "game"]:
            stage(source, folder)
        if args.app == "battle":
            for name in TRANSPORT:
                stage(SYSTEM / (name + ".fdg"), folder)
            for name in ("SocketHost.c", "NativeCall.c", "AppleCalls.c"):
                stage(SYSTEM / name, folder)
        else:
            # Replay::currentBuildId takes the same engine version as the CMake project.
            release = ROOT / "tools/release/release_assets.py"
            engine = subprocess.check_output([sys.executable, "-B", release, "version"], text=True).strip()
            prefix = f"nemi-{engine}|{version.replace(' ', '_')}|"
            (folder / "standalone_build.fdg").write_text(
                f"const PREFIX = {json.dumps(prefix)}\n", encoding="utf-8")
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", ROOT / "apps" / args.app / "fledge/main.fdg"):
            shutil.copyfile(path, folder / path.name)
        env = dict(os.environ, TMPDIR=temp)
        home = Path(os.environ.get("FLEDGE_HOME", Path.home() / ".fledge")).resolve()
        env["FLEDGE_HOME"] = str(home)
        subprocess.run([compiler, "fetch", "--locked"], cwd=folder, env=env, check=True)
        # Runtime diagnostics include package filenames. Refer to the verified
        # package cache by a relative path to keep user directories out of them.
        (folder / "packages").mkdir()
        stage(home / "pkg", folder / "packages")
        env["FLEDGE_HOME"] = "packages"
        flags = ["--release"] if args.release else []
        subprocess.run([compiler, "build", *flags, "main.fdg", "-o", output],
                       cwd=folder, env=env, check=True)


if __name__ == "__main__":
    main()
