"""Compare the original Lua host with the built-in float registrations."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from fledge_headless_bench import CASES, LAB, run
from fledge_headless_float_catalog import RESTORES, SAVE_AT, SECONDS, checkpoints, compare, same
from fledge_legacy_lab import materialize


def compare_stock(native, fledge, legacy, project, root, level=None):
    # On matching data, retain the original replay byte and cross-build checks.
    report = compare(native, fledge, legacy, root, level=level)
    # Changing scripts to fledgeRules changes replay dataSum. Play this
    # recording on its own inputs and compare all simulation data with Lua.
    def play(*options):
        cmd = [fledge, "--project", project, *(["--map", level] if level else []),
               "--seed", "7", "--quiet", "--max-seconds", str(SECONDS), *options]
        proc = subprocess.run(cmd, cwd=root, capture_output=True, text=True, timeout=300)
        if proc.returncode:
            raise ValueError((proc.stderr or proc.stdout)[-360:])
        return proc.stdout.splitlines()

    lines = play("--record", "stock.rpl", "--save", "stock.sav", "--save-at", str(SAVE_AT),
                 "--checksum-log", "stock.log", "--cow-snapshots",
                 "--verify-restore-at", "0", "--verify-restore-ticks", "3")
    same("stock restores", [line for line in lines if line.startswith("Restore OK")],
         [f"Restore OK ({method}): 3 per-tick checks, from tick 0" for method in RESTORES])
    for suffix in (".log", ".sav", ".sav.ai"):
        same("stock" + suffix, (root / ("native" + suffix)).read_bytes(), (root / ("stock" + suffix)).read_bytes())
    _, rows = checkpoints((root / "stock.log").read_text())
    end, checksum = rows[-1]
    result = play("--replay", "stock.rpl")
    if not result or not result[-1].startswith(f"Replay OK: {end} ticks, "):
        raise ValueError("stock replay failed")
    if "Checksum: " + checksum not in play("--load", "native.sav", "--checksum-log", "stock.continued"):
        raise ValueError("stock continuation failed")
    same("stock continuation", (root / "fledge.continued").read_bytes(), (root / "stock.continued").read_bytes())
    return report


def check(native, fledge, legacy):
    errors = []
    bench = LAB / "bench"
    levels = {p.stem: p for p in (bench / "maps").glob("*.json")}
    if not CASES.keys() <= levels.keys():
        raise ValueError("missing benchmark handler map")
    for name in ["lua_lab", *CASES, *sorted(levels.keys() - CASES.keys())]:
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            try:
                if name == "lua_lab":
                    report = compare_stock(native, fledge, legacy, LAB, root)
                elif name in CASES:
                    report = compare_stock(native, fledge, legacy / "bench", bench, root, level=f"maps/{name}.json")
                else:
                    left = run(native, root, name, "native", None, legacy)
                    right = run(fledge, root, name, "fledge", None)
                    same(name, left, right)
                    report = "40 ticks + replay"
                print(name, report, flush=True)
            except (AssertionError, ValueError) as error:
                print(name, "FAIL", error, flush=True)
                errors.append(name)
    if errors:
        raise SystemExit("Failed: " + ", ".join(errors))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("native", type=Path)
    parser.add_argument("fledge", type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as work:
        legacy = materialize(Path(work) / "legacy_lab")
        check(args.native.resolve(strict=True), args.fledge.resolve(strict=True), legacy)
