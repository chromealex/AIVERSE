"""Replay the pre-port controller and the current adapter with identical drive inputs."""
import argparse
import math
from pathlib import Path
import os
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[3]
HEADER = "engine/mechanics/VehicleControllers.h"
RECORD = struct.Struct("=19d8IQQ")
NAMES = ("car", "springs", "manual", "tracks", "hover", "aircraft")
# Apple Clang can fold the original expressions into a paired sincos call.
ARM_RELEASE = (0x5F0C8DEA6D75ED60, 0x0B4886DB769F602C, 0xCCFB9C70936CBF57,
               0x4B3CA643232AB412, 0x0CE49A262189D9B9, 0xB9FB6C41EEEC5EF2)
TRACE = """
        double values[] = {car.position.x.v, car.position.y.v, car.position.z.v,
            car.velocity.x.v, car.velocity.y.v, car.velocity.z.v, car.yaw.v, car.yawRate.v,
            car.pitch.v, car.roll.v, car.steer.v, car.rpm.v, car.airspeed.v, car.sink.v,
            car.longAccel.v, car.trackLeft.v, car.trackRight.v, done->forwardSpeed.v, done->slipAngle.v};
        uint32_t flags[] = {uint32_t(car.gear), car.shiftUntil, car.slipMask, car.lastTick,
            car.grounded, car.drifting, car.stalled, car.initialized};
        uint64_t events = 0;
        for (const auto& e : done->events)
            events = splitMix64(splitMix64(events ^ uint64_t(e.kind)) ^ uint64_t(e.value));
        std::fwrite(values, sizeof(values), 1, stdout);
        std::fwrite(flags, sizeof(flags), 1, stdout);
        std::fwrite(&events, sizeof(events), 1, stdout);
        std::fwrite(&sum, sizeof(sum), 1, stdout);
"""


def compare(args):
    os.chdir(ROOT)
    build = Path(tempfile.mkdtemp(dir=args.scratch, prefix="rides-"))
    include = build / "old"
    old = include / HEADER
    old.parent.mkdir(parents=True)
    old.write_bytes(subprocess.check_output(["git", "show", "0b47585e98^:" + HEADER]))
    source = subprocess.check_output(["git", "show", "0b47585e98:tests/fledge/streets.cpp"], text=True)
    source = source[:source.index("void streets()")] + source[source.index("} // namespace"):]
    source = source.replace('#include "engine/mechanics/Traffic.h"', '')
    source = source.replace("    }\n    if (stepVehicle(def, car, 3000", TRACE + "    }\n    if (stepVehicle(def, car, 3000")
    source = source[:source.index("    state = 7;")] + "    return failures != 0;\n}\n"
    source = source[:source.index("    const uint64_t want")] + "    sum = 0;\n}\n\n" + source[source.index("void ride("):]
    cpp = build / "drives.cpp"
    cpp.write_text(source)

    def run(name, flags):
        exe = build / name
        subprocess.run(["clang++", "-std=c++20", "-O3", "-DNDEBUG", "-arch", args.arch,
                        "-DNEMI_NUMERIC_FLOAT=1", "-fno-fast-math", "-ffp-contract=off",
                        *flags, "-I.", "-Ilibraries/include", str(cpp), "engine/core/Fixed.cpp",
                        "engine/core/FixedMath.cpp", "-Wl,-dead_strip", "-o", str(exe)], check=True)
        data = subprocess.check_output([exe])
        if len(data) != RECORD.size * 18000:
            raise ValueError(f"{name} incomplete trace")
        return data

    original = run("native", ["-I" + str(include)])
    scalar = run("scalar", ["-I" + str(include), "-fno-builtin-sin", "-fno-builtin-cos"])
    current = run("adapter", [str(args.archive)])
    if current != scalar:
        raise ValueError("the adapter diverged from separate C++ sin and cos")
    if args.arch == "x86_64" and current != original:
        raise ValueError("the adapter diverged from x86_64 Release C++")
    for i, name in enumerate(NAMES):
        delta = [0.0] * 19
        changes = 0
        for tick in range(3000):
            pos = (i * 3000 + tick) * RECORD.size
            before, after = (RECORD.unpack_from(buf, pos) for buf in (original, current))
            if before[19:-1] != after[19:-1]:
                changes += 1
            for j in range(19):
                diff = abs(before[j] - after[j])
                if not math.isfinite(diff):
                    raise ValueError("nonfinite reading")
                delta[j] = max(delta[j], diff)
        print(f"{name}: {before[-1]:016x} -> {after[-1]:016x}, flags/events {changes}, "
              f"position {max(delta[:3]):.4g}, velocity {max(delta[3:6]):.4g}, other {max(delta[6:]):.4g}")

        if changes or max(delta) > 5e-13:
            raise ValueError(f"{name} Release trace changed")
        if args.arch == "arm64" and before[-1] != ARM_RELEASE[i]:
            raise ValueError(f"{name} arm64 Release C++ digest changed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("arch", choices=("arm64", "x86_64"))
    parser.add_argument("archive", type=Path)
    parser.add_argument("scratch", type=Path)
    args = parser.parse_args()
    args.archive = args.archive.resolve()
    args.scratch = args.scratch.resolve()
    compare(args)
