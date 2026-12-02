"""Measure the same Arbor workloads locally or on a paired iOS renderbench host."""
import argparse
import json
import subprocess
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scene", type=Path)
    parser.add_argument("output", type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--bench", type=Path)
    mode.add_argument("--device", help="CoreDevice identifier; install the verification host and copy input to Documents/bark")
    args = parser.parse_args()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    device = ["xcrun", "devicectl", "device"]
    app = "com.aiverse.devicebench"
    def receive(name):
        subprocess.run(device + ["copy", "from", "--device", args.device, "--domain-type", "appDataContainer",
                       "--domain-identifier", app, "--source", "Documents/"+name, "--destination", str(output/name)], check=True)
    # Interleave the paired measurements and alternate ordering between poses.
    for index, pose in enumerate(("tour", "0", "1", "2", "3")):
        variants = ("before", "after") if index % 2 == 0 else ("after", "before")
        if pose == "tour":
            variants += ("original",)
        for variant in variants:
            prefix = variant+"-"+pose
            report = prefix+"-report.json"
            capture = prefix+".ppm"
            base = "bark/" if args.device else ""
            cli = ["--scene", base+variant+".json", "--profile", "hdr", "--warmup", "30",
                   "--samples", "120", "--camera", "0" if pose == "tour" else pose]
            if pose == "tour":
                cli += ["--benchmark-tour", "--tour", base+"route.json"]
            else:
                cli += ["--capture", capture if args.device else str(output/capture)]
            cli += ["--output", report if args.device else str(output/report)]
            command = device+["process", "launch", "--console", "--device", args.device, app] if args.device else [str(args.bench.resolve())]
            with (output/(prefix+".log")).open("w") as log:
                subprocess.run(command+cli, cwd=args.scene, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=180)
            if args.device:
                receive(report)
                if pose != "tour":
                    receive(capture)
            j = json.loads((output/report).read_bytes())
            assert j["complete"] and len(j["frames"]) == 120, j["error"]
            assert not j["assetWarnings"] and all(f["gpuMs"] is not None for f in j["frames"])
            if variant == "after":
                assert all(f["rigidHeroTriangles"] <= 90000 for f in j["frames"])
            print(prefix, j["device"], len(j["frames"]), flush=True)


if __name__ == "__main__":
    main()
