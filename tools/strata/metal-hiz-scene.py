#!/usr/bin/env python3
"""Link the benchmark against an already built, matching arm64 renderer."""
import argparse
import os
from pathlib import Path
import shlex
import subprocess

root = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument("build", type=Path, help="matching arm64 Make tree with aiverse_strata_metal_portable_parity built")
parser.add_argument("--out", type=Path, help="output on the external build volume (default: BUILD/strata-scene)")
parser.add_argument("--mode",choices=["hiz","mesh","lod","lod-hiz"],default="hiz")
parser.add_argument("--cycles",type=int,choices=range(1,11),default=1,help="repeat the same 96 camera positions inside each timing window")
parser.add_argument("--instancing",action="store_true",help="enable conventional instancing where available, including the indexed mesh control")
parser.add_argument("--unmerged",action="store_true",help="submit one draw per selected leaf")
parser.add_argument("--allow-fallback",action="store_true",help="measure a noncontiguous index-stream fallback")
parser.add_argument("--segments",type=int,default=32,choices=[16,32,64])
parser.add_argument("--rounds",type=int,default=3,choices=range(1,11))
args = parser.parse_args()
build = args.build.resolve()
out = (args.out or build / "strata-scene").resolve()
volume = next((p for p in build.parents if p.is_mount()), None)
if not volume or volume == Path("/") or not out.is_relative_to(volume):
    parser.error("build and output must share the external build volume")
if os.environ.get("BUILD_VOLUME") and volume != Path(os.environ["BUILD_VOLUME"]).resolve():
    parser.error("build must be on the configured BUILD_VOLUME")
out.mkdir(parents=True,exist_ok=True)
env = dict(os.environ,TMPDIR=str(out),CLANG_MODULE_CACHE_PATH=str(out/"modules"))
env["BENCH_CYCLES"]=str(args.cycles)
for name in ("AIVERSE_GPU_ENCODED_ICB","AIVERSE_BATCH_AUTO","AIVERSE_GPU_ICB_ADAPTIVE",
             "AIVERSE_GPU_TWO_PASS_HIZ","AIVERSE_GPU_ICB_LOD","AIVERSE_GPU_COMPACT_DRAW_RECORDS"):
    env[name]="0"
# Hi-Z has a process veto as well as a per-renderer switch. A/B/A uses
# the native switch within one process and keeps the unrelated path off.
env["AIVERSE_GPU_TWO_PASS_HIZ"]="1" if args.mode in ("hiz","lod-hiz") else "0"
env["AIVERSE_GPU_AUTHORED_DRAWS"]="1" if args.mode=="hiz" else "0"
if args.mode in ("lod","lod-hiz"):
    env.pop("AIVERSE_GPU_AUTHORED_DRAWS",None)
    env.pop("AIVERSE_GPU_ICB_LOD",None)
    env["AIVERSE_METAL_MESH"]="off"
env["AIVERSE_METAL_CPU_MDI"]="1" if args.mode=="mesh" else "0"
for key, enabled in (("BENCH_INSTANCING",args.instancing),("BENCH_UNMERGED",args.unmerged),("BENCH_ALLOW_FALLBACK",args.allow_fallback)):
    env.pop(key,None)
    if enabled:
        env[key]="1"
link = shlex.split((build/"CMakeFiles/aiverse_strata_metal_portable_parity.dir/link.txt").read_text())
obj=out/"bench.o"
exe=out/"bench"
subprocess.run([link[0],"-isysroot",link[link.index("-isysroot")+1],"-O3","-DNDEBUG","-arch","arm64","-std=c++20","-fobjc-arc","-fno-fast-math",
                "-I.","-Ithird_party/imgui","-Ithird_party/lua","-Ithird_party/meshoptimizer/src",
                "-DAIVERSE_WITH_MOCK_PLUGINS=1","-c","tests/render/metal_hiz_scene.mm","-o",str(obj)],
               cwd=root,env=env,check=True)
source=next(i for i,v in enumerate(link) if v.endswith("strata_metal_portable_parity.cpp.o"))
link[source]=str(obj)
link[link.index("-o")+1]=str(exe)
subprocess.run(link,cwd=build,env=env,check=True)
legs={"mesh":range(3),"hiz":[-1],"lod":[-2],"lod-hiz":[-3]}
for i in range(args.rounds):
    print(f"round={i+1} segments={args.segments} mode={args.mode} cycles={args.cycles} instancing={int(args.instancing)}",flush=True)
    for leg in legs[args.mode]:
        if args.mode=="mesh": env.pop("AIVERSE_METAL_MESH",None)
        if args.mode=="mesh" and leg!=1:
            env["AIVERSE_METAL_MESH"]="off"
        subprocess.run([str(exe),str(out),str(args.segments),str(leg)],cwd=root,env=env,check=True)
