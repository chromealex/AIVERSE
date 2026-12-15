#!/usr/bin/env python3
"""Measure existing A05s test APKs. Stdout is sanitized JSON, never logcat text."""
from __future__ import annotations

import argparse
from contextlib import contextmanager
import json
import os
import re
import shlex
import signal
import subprocess
import sys
import time

PACKAGES = {
    "castle": "com.aiverse.strataaccept",
    "spheres": "com.aiverse.strataspheres",
    "skirmish": "com.aiverse.ironandgold",
}
KEYS = ["debug.aiverse.args"] + ["debug.aiverse.env" + str(i) for i in range(16)]
WINDOW = re.compile(
    r"\[perf\] window backend=(gles|vulkan) frames=([0-9]{1,6}) fps=([0-9]{1,4}\.[0-9]) "
    r"wall_ms avg=([0-9]{1,6}\.[0-9]{2}) p50=[0-9.]+ p95=[0-9.]+ p99=([0-9]{1,6}\.[0-9]{2}) "
)
FIRST = re.compile(r"\[loading\] first map frame in ([0-9]{1,8}\.[0-9]) ms")
EPOCH = re.compile(r"^\s*([0-9]{10}\.[0-9]+)\s")
RENDER = re.compile(r"\[gfx\] screen \d+x\d+, render (\d{2,5})x(\d{2,5})")


class ProbeError(Exception):
    """Fixed messages only. Raw Android and host output never crosses this boundary."""


def parse(lines, api):
    """PerfLog is configured for five seconds. Never mix processes or APIs."""
    windows, first_ms, first_at, render = [], None, None, None
    for line in lines:
        stamp = EPOCH.match(line)
        at = float(stamp[1]) if stamp else None
        first = FIRST.search(line)
        if first:
            if first_ms is not None:
                raise ProbeError("multiple map starts")
            first_ms, first_at = float(first[1]), at
        size = RENDER.search(line)
        if size:
            render = [int(size[1]), int(size[2])]
        if "[perf] window" not in line:
            continue
        m = WINDOW.search(line)
        if not m or m[1] != api:
            raise ProbeError("invalid or mixed PerfLog windows")
        frames, fps, avg, p99 = int(m[2]), float(m[3]), float(m[4]), float(m[5])
        if not frames or min(fps, avg, p99) <= 0:
            raise ProbeError("invalid measurement")
        # avg is rounded to hundredths of a millisecond. A complete window
        # can appear up to frames*0.005 ms shorter than the five-second target.
        elapsed = frames * avg / 1000
        if elapsed + frames * .000005 < 5 or elapsed > 60:
            raise ProbeError("incomplete or stalled five-second window")
        if abs(avg - 1000 / fps) > .006 + 50 / (fps * (fps - .05)):
            raise ProbeError("inconsistent wall and frame rates")
        windows.append((at, elapsed, [frames, fps, avg, p99]))
    # Always discard two complete windows. With epoch timestamps also reject
    # windows starting within five seconds of the first real map frame.
    steady = [w for at, sec, w in windows[2:]
              if first_at is None or (at is not None and at-sec >= first_at+5)]
    return steady, first_ms, render


def score(windows):
    """Each printed window is already a consecutive >=5s PerfLog chunk."""
    if len(windows) < 2:
        return {"fps30": "insufficient", "windows": windows}
    seconds = sum(n / fps for n, fps, _, _ in windows)
    mean = sum(w[0] for w in windows) / seconds
    slow = min(w[1] for w in windows)
    worst = max(w[3] for w in windows)
    return {"fps30": "pass" if slow >= 30 and mean >= 30 and worst <= 100 else "fail",
            "mean_fps": round(mean, 2), "min_5s_fps": slow, "worst_p99_ms": worst, "windows": windows}


def adb(*args, optional=False, timeout=12):
    try:
        p = subprocess.run([os.environ.get("ADB", "adb"), *args], stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL, text=True, errors="replace", timeout=timeout)
    except (OSError, subprocess.TimeoutExpired):
        raise ProbeError("adb unavailable or timed out") from None
    if p.returncode and not (optional and p.returncode == 1):
        raise ProbeError("adb command failed")
    return p.stdout.rstrip("\r\n")


def shell(*args, optional=False):
    return adb("shell", shlex.join(args), optional=optional)


def condition(command):
    return adb("shell", command, optional=True)


def ready():
    if not re.fullmatch(r"SM-A057[A-Z]", shell("getprop", "ro.product.model")):
        raise ProbeError("select a Galaxy A05s with ANDROID_SERIAL")
    if (condition("dumpsys power | grep -m1 -oE 'mWakefulness=[A-Za-z]+'") != "mWakefulness=Awake"
            or condition("dumpsys window policy | grep -m1 -oE 'showing=(true|false)'") != "showing=false"):
        raise ProbeError("display asleep, locked or state unknown")


def pid(package):
    value = shell("pidof", package, optional=True)
    if value and not re.fullmatch(r"[1-9][0-9]*", value):
        raise ProbeError("ambiguous app process")
    return value


@contextmanager
def temporary(values):
    # The 16 slots are global. Never replace existing arguments, including
    # those beyond the slots we need. Only mutate a verified idle setup.
    if len(values) > len(KEYS) or any(shell("getprop", k) for k in KEYS):
        raise ProbeError("debug properties already in use")
    changed = {}
    try:
        for k, v in zip(KEYS, values):
            if shell("getprop", k):
                raise ProbeError("another benchmark started")
            changed[k] = v
            shell("setprop", k, v)
            if shell("getprop", k) != v:
                raise ProbeError("property update failed")
        yield
    finally:
        failed = False
        for k, v in reversed(list(changed.items())):
            for _ in range(3):
                try:
                    current = shell("getprop", k)
                    if current == v:
                        shell("setprop", k, "")
                    if not shell("getprop", k):
                        break
                except ProbeError:
                    pass
                time.sleep(.25)
            else:
                failed = True
        if failed:
            raise ProbeError("could not restore temporary debug settings")


def metadata(package):
    info = condition("dumpsys package " + package + " | grep -E '^ *versionCode=|^ *versionName=|^ *lastUpdateTime='")
    version = re.search(r"\bversionName=([0-9]+(?:\.[0-9]+){1,3})\s", info + "\n")
    code = re.search(r"\bversionCode=([0-9]+)\b", info)
    date = re.search(r"\blastUpdateTime=(\d{4}-\d{2}-\d{2})", info)
    if not version or not code or not date:
        raise ProbeError("test package absent or version unavailable")
    return {"installed_version": version[1], "version_code": int(code[1]), "updated": date[1]}


def sample(scene, api, strata_log=False):
    ready()
    package = PACKAGES[scene]
    info = metadata(package)
    if any(pid(p) for p in PACKAGES.values()):
        raise ProbeError("test application already running")
    target = shell("cmd", "package", "resolve-activity", "--brief", package).splitlines()
    if not target or not re.fullmatch(re.escape(package) + r"/[.A-Za-z0-9_]+", target[-1]):
        raise ProbeError("unexpected launcher")
    gfx = "gl" if api == "gles" else "vulkan"
    values = ["--map 0 --spectate --gfx " + gfx, "AIVERSE_PERF_LOG=5",
              "AIVERSE_EXIT_AFTER_FRAMES=1900", "AIVERSE_SEED=3", "AIVERSE_GFX=" + gfx]
    if scene != "skirmish":
        values += ["AIVERSE_STRATA=on"]
        if strata_log:
            values.append("AIVERSE_STRATA_LOG=1")
    with temporary(values):
        stamp = shell("date", "+%s")
        if not re.fullmatch(r"[0-9]{10}", stamp):
            raise ProbeError("device clock unavailable")
        ready()
        if pid(package):
            raise ProbeError("test application started elsewhere")
        process = ""
        try:
            status = shell("am", "start", "-W", "-n", target[-1])
            if "Status: ok" not in status or "Warning:" in status or "Error:" in status:
                raise ProbeError("could not launch an idle test activity")
            started = time.monotonic()
            for _ in range(30):
                process = pid(package)
                if process:
                    break
                time.sleep(.2)
            if not process:
                raise ProbeError("test process did not start")
            # No device-wide dumps. Restrict on-device to this PID, launch,
            # tag and the three metric lines. No files or screen capture.
            command = ("logcat -b main -d -v epoch -T " + stamp + ".000 --pid=" + process +
                       " -s AIVERSE:I | grep -E '\\[perf\\] (window|summary)|\\[loading\\] first map frame|\\[gfx\\] screen '")
            while time.monotonic() - started < 150:
                time.sleep(2)
                lines = condition(command).splitlines()
                # Older APKs can continue running after seven full windows.
                count = sum("[perf] window" in line for line in lines)
                if count >= 7 or any("[perf] summary" in line for line in lines):
                    break
                if not count and time.monotonic() - started > 35:
                    raise ProbeError("no PerfLog window in 35 seconds")
                if pid(package) != process:
                    lines = condition(command).splitlines()
                    if (sum("[perf] window" in line for line in lines) < 7 and
                            not any("[perf] summary" in line for line in lines)):
                        raise ProbeError("missing PerfLog summary")
                    break
            else:
                raise ProbeError("device run timed out")
            steady, first, render = parse(lines, api)
            result = dict(score(steady), **info, scene=scene, api=api, map=0, render=render,
                          first_map_ms=first, source="installed", strata_requested=scene != "skirmish",
                          strata_log=strata_log)
            if first is None:
                result["fps30"] = "unverified_map"
            return result
        finally:
            # Never stop an unrelated process or an application that was in use.
            if process and pid(package) == process:
                shell("am", "force-stop", package)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--api", choices=("gles", "vulkan"), required=True)
    src = parser.add_mutually_exclusive_group(required=True)
    src.add_argument("--scene", choices=PACKAGES)
    src.add_argument("--stdin", action="store_true", help="evaluate one existing five-second PerfLog run")
    parser.add_argument("--strata-log", action="store_true", help="diagnostic run only, excluded from acceptance")
    args = parser.parse_args()
    if args.strata_log and args.scene not in ("castle", "spheres"):
        parser.error("--strata-log requires --scene castle or spheres")

    def interrupted(*unused):
        raise KeyboardInterrupt

    signal.signal(signal.SIGTERM, interrupted)
    try:
        if args.stdin:
            steady, _, _ = parse(sys.stdin, args.api)
            result = dict(score(steady), api=args.api, source="baseline")
        else:
            result = sample(args.scene, args.api, args.strata_log)
    except (ProbeError, KeyboardInterrupt) as exc:
        print(json.dumps({"fps30": "error", "reason": str(exc) or "interrupted"}))
        return 2
    print(json.dumps(result, sort_keys=True, allow_nan=False))
    return 0 if result["fps30"] == "pass" else 1


if __name__ == "__main__":
    sys.exit(main())
