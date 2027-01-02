"""Reject a desktop CI configuration that silently fell back to the C++ runner."""
import argparse
import json
from pathlib import Path
import subprocess


def verify(tests, binary):
    commands = {}
    for test in tests:
        if any(prop["name"] == "DISABLED" and prop["value"] for prop in test.get("properties", [])):
            continue
        commands[test["name"]] = test.get("command", [])

    for name in ("fledge_headless_cli", "playtest_headless", "fledge_headless_openings"):
        command = commands.get(name, [])
        if not any(Path(arg).name == binary.name and Path(arg).resolve() == binary.resolve()
                   for arg in command):
            raise ValueError(f"{name} must exercise the binary used by the bot matches")
    for name in ("parallel_tick", "fledge_shared_match", "fledge_ecs_derived"):
        command = commands.get(name, [])
        if not any(Path(arg).name == "fledge_match_suite.py" for arg in command):
            raise ValueError(f"{name} must run the standalone Fledge suite")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("binary", type=Path)
    args = parser.parse_args()
    if not args.binary.is_file():
        parser.error("missing desktop match runner")
    result = subprocess.run(["ctest", "--test-dir", args.build, "-C", "Release",
                             "--show-only=json-v1"], check=True, stdout=subprocess.PIPE)
    try:
        verify(json.loads(result.stdout)["tests"], args.binary)
    except ValueError as exc:
        parser.error(str(exc))
    print("Standalone headless, playtest, openings and Fledge match suites selected")


if __name__ == "__main__":
    main()
