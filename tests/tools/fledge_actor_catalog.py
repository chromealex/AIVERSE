"""Compare the five stock actor projects with the native authority at tick 60."""
import argparse
from pathlib import Path
import tempfile

from fledge_actor_server import baseline, exchange

CASES = {
    "fps_training": (5278733969065517661, ""),
    "fps_arena": (16813220159108069298, ""),
    "fps_tactical": (3249007105853722553, ""),
    "fps_survival": (11335401767902862666, "standing"),
    "racing": (4243455737950262097, "race"),
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runner", type=Path)
    parser.add_argument("templates", type=Path)
    parser.add_argument("--probe", type=Path)
    parser.add_argument("--native-probe", action="store_true")
    parser.add_argument("--only", choices=CASES, action="append")
    args = parser.parse_args()
    for name in args.only or CASES:
        digest, expected = CASES[name]
        project = (args.templates / name).resolve(strict=True)
        print(name, flush=True)
        baseline(args.runner.resolve(), project, digest)
        if args.probe:
            # Ticket rotation must never write to the installed package.
            with tempfile.TemporaryDirectory() as work:
                exchange(args.runner.resolve(), Path(work), args.probe.resolve(),
                         "" if args.native_probe else expected, project)


if __name__ == "__main__":
    main()
