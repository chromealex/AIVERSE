#!/usr/bin/env python3
"""Build a standalone fixed-point battle CLI with FLEDGE and the locked engine packages."""
import argparse
import os
import shutil
import subprocess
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
        for source in [*ENGINE.glob("*.fdg"), *ENGINE.glob("*.c"), ENGINE / "game",
                       *(SYSTEM / (name + ".fdg") for name in TRANSPORT),
                       *(SYSTEM / name for name in ("SocketHost.c", "NativeCall.c", "AppleCalls.c"))]:
            stage(source, folder)
        for path in (ENGINE / "fledge.toml", ENGINE / "fledge.lock", ROOT / "apps/battle/fledge/main.fdg"):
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
