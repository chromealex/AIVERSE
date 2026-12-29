#!/usr/bin/env python3
"""Builds one of the programs here that give the same random input to the old C++ and to the Fledge that took its place.

    FLEDGE=<compiler> python3 tests/fledge/compare/build.py trees --old <tree of the old commit> --old-build <its cmake build> --out <empty folder>
    <empty folder>/t 0 500

See README.md beside this file."""
import argparse, json, os, pathlib, re, shutil, subprocess, sys

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[2]
LIBRARIES = "models fledge engine macro materials pack"
WITH_CARD = {"gi_pages", "gi_pictures", "gi_holes", "gi_movers", "macro_heights", "macro_rays", "macro_tiles", "shadow_asks", "shadow_pages", "crowd"}


def run(*what):
    done = subprocess.run([str(w) for w in what], capture_output=True, text=True)
    if done.returncode:
        sys.exit((done.stderr or done.stdout)[-3000:])


def prototypes(header, source, old):
    """What of the header of the trial a file needs that also includes the header of the old library."""
    known = ""
    if "nemi_fdg.h" in source:
        known = (old / "engine/fledge/generated/nemi_fdg.h").read_text()
    out = "#include <cstdint>\n"
    for m in re.finditer(r"typedef struct[^;]*?\{[^}]*\}\s*(fl_(?:fn_|arr_|str)\w*);", header):
        if not re.search(r"\b" + m.group(1) + ";", known):
            out += m.group(0) + "\n"
    for p in re.findall(r"^[^\n]*gi_trial_\w+\([^\n]*\);", header, re.M):
        out += 'extern "C" ' + p.replace("extern ", "") + "\n"
    return out


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("name", choices=sorted(p.name for p in HERE.iterdir() if (p / "trial.fdg").exists()))
    a.add_argument("--old", type=pathlib.Path, required=True)
    a.add_argument("--old-build", type=pathlib.Path, required=True)
    a.add_argument("--new", type=pathlib.Path, default=ROOT, help="the tree with the Fledge, if not this one")
    a.add_argument("--out", type=pathlib.Path, required=True)
    a.add_argument("--only-cpp", action="store_true", help="the Fledge of the last run stays")
    o = a.parse_args()
    here, out, old = HERE / o.name, o.out.resolve(), o.old.resolve()
    out.mkdir(parents=True, exist_ok=True)
    if not o.only_cpp:
        # A module sees its neighbours only from their folder.
        trial = o.new.resolve() / "engine/fledge" / f"compare_{o.name}.fdg"
        shutil.copy(here / "trial.fdg", trial)
        try:
            subprocess.run([os.environ["FLEDGE"], "build", "--release", "--lib", "static", trial.name, "-o", out / "libtrial.a", "--emit-c", out / "trial.c"],
                           cwd=trial.parent, check=True, stdout=(out / "fledge.json").open("w"))
        finally:
            trial.unlink()
        header = pathlib.Path(json.loads((out / "fledge.json").read_text().splitlines()[-1])["header"]).read_text()
        (out / "gi_trial.h").write_text(re.sub(r"^enum \{.*\n", "", header, flags=re.M))
    header = (out / "gi_trial.h").read_text()
    flags = ["-std=c++20", "-O1", "-w", "-DNDEBUG", "-fno-access-control", '-DNEMI_TEMPLATES_DIR=""', f"-I{old}", f"-I{out}", f"-I{here}"]
    objects, work = [], []
    sources = sorted(here.glob("*.cpp"))
    if o.name in WITH_CARD:
        sources += [old / "engine/compute/fledge/DeviceDoor.cpp", old / "engine/fledge/gpu.c"]
    if o.name == "macro_tiles":
        sources.append(old / "engine/render/MacroGpuScreen.cpp")
    for s in sources:
        obj = out / (s.stem + ".o")
        objects.append(obj)
        if s.suffix == ".c":
            work.append(subprocess.Popen(["gcc", "-std=gnu11", "-O1", "-w", f"-I{old}", f"-I{old}/engine/fledge", "-c", s, "-o", obj]))
            continue
        text = s.read_text()
        if s.parent == here:
            made = out / ("made_" + s.name)
            made.write_text(re.sub(r"^PROTO$", lambda _: prototypes(header, text, old), text, count=1, flags=re.M))
            s = made
        work.append(subprocess.Popen(["g++", *flags, f"-I{old}/engine/fledge", "-c", s, "-o", obj]))
    if any([w.wait() for w in work]):
        sys.exit("The C++ does not compile")
    run("g++", *objects, out / "libtrial.a", "-Wl,--start-group", *[o.old_build / f"libnemi_{n}.a" for n in LIBRARIES.split()], "-Wl,--end-group",
        "-lpthread", "-ldl", "-lz", "-lm", "-o", out / "t")
    print(out / "t")


main()
