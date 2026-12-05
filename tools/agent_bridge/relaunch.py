#!/usr/bin/env python3
"""LivePatch Stage 36: hot relaunch helper (Android, iOS; devices that never load code).

  inspect BUNDLE                          header of an LPRLN1 relaunch bundle (no save bytes)
  fetch --db DB --patch-id ID --out FILE  agent: the bundle a device uploaded (token in AIVERSE_BRIDGE_TOKEN)
  android-deploy --bundle FILE --package PKG [--serial S] [--dry-run]
                                          put the bundle where the rebuilt Debug build restores it at start
                                          (app files folder: livepatch/relaunch.lprl, through adb run-as)
  report --db DB --patch-id ID --build BUILD --report FILE
                                          agent: record the rebuilt build's parity report (status restored)

The flow (docs/livepatch.md Stage 36): the owner chooses "relaunch" in MARKUP; the device uploads the bundle; the
agent carries the C++ project patch over (carry_over.py), builds and installs the commit (aiversebuild / Mac job),
marks it built, deploys the bundle with android-deploy and starts the app; the rebuilt build restores the snapshot,
pauses in MARKUP at the same tick and writes its parity report (log line "LIVEPATCH RELAUNCH PARITY {json}" and
livepatch/relaunch-parity.json next to the bundle).
"""
import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from store import Store, BridgeError, parse_relaunch, MAX_RELAUNCH  # noqa: E402

DEVICE_PATH = "files/livepatch/relaunch.lprl"   # relative to the app data folder (run-as working folder)
STAGING = "/data/local/tmp/aiverse-relaunch.lprl"


def read_bundle(path):
    data = Path(path).read_bytes()
    if len(data) > MAX_RELAUNCH:
        raise BridgeError("relaunch bundle too large")
    return data, parse_relaunch(data)


def android_commands(bundle, package, serial=None):
    if not package or not all(c.isalnum() or c in "._" for c in package):
        raise BridgeError("invalid Android package name")
    adb = ["adb"] + (["-s", serial] if serial else [])
    return [
        adb + ["push", str(bundle), STAGING],
        adb + ["shell", "run-as", package, "mkdir", "-p", "files/livepatch"],
        adb + ["shell", "run-as", package, "cp", STAGING, DEVICE_PATH],
        adb + ["shell", "rm", "-f", STAGING],
    ]


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="action", required=True)
    p = sub.add_parser("inspect"); p.add_argument("bundle")
    p = sub.add_parser("fetch"); p.add_argument("--db", required=True); p.add_argument("--patch-id", required=True)
    p.add_argument("--out", required=True)
    p = sub.add_parser("android-deploy"); p.add_argument("--bundle", required=True)
    p.add_argument("--package", required=True); p.add_argument("--serial"); p.add_argument("--dry-run", action="store_true")
    p = sub.add_parser("report"); p.add_argument("--db", required=True); p.add_argument("--patch-id", required=True)
    p.add_argument("--build", required=True); p.add_argument("--report", required=True)
    args = parser.parse_args(argv)
    try:
        if args.action == "inspect":
            _, header = read_bundle(args.bundle)
            preview = header["preview"]
            summary = {k: header[k] for k in ("patchId", "buildSha", "tick", "saveBytes")}
            summary["preview"] = None if preview is None else {
                "target": preview.get("target"), "ticks": len(preview["state"]), "probes": preview.get("probes")}
            print(json.dumps(summary, indent=2))
        elif args.action == "fetch":
            token = os.environ.get("AIVERSE_BRIDGE_TOKEN", "")
            got = Store(args.db).get_relaunch(token, args.patch_id, bundle=True)
            import base64
            data = base64.b64decode(got.pop("bundle_base64"))
            parse_relaunch(data)
            Path(args.out).write_bytes(data)
            print(json.dumps(got))
        elif args.action == "android-deploy":
            read_bundle(args.bundle)
            for cmd in android_commands(args.bundle, args.package, args.serial):
                print(" ".join(cmd))
                if not args.dry_run:
                    subprocess.run(cmd, check=True)
        else:
            token = os.environ.get("AIVERSE_BRIDGE_TOKEN", "")
            report = json.loads(Path(args.report).read_text(encoding="utf-8"))
            print(json.dumps(Store(args.db).mark_relaunch(token, args.patch_id, "restored", args.build, report)))
    except (BridgeError, OSError, ValueError, subprocess.CalledProcessError) as e:
        print("relaunch: " + str(e), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
