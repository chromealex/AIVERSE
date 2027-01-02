"""Read real C++ PackWriter output through both release readers on macOS."""
import os
from pathlib import Path
import statistics
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]

CPP = r"""
#include "engine/pack/PackWriter.h"
#include <chrono>
#include <fstream>
#include <iostream>
using namespace nemi::pack;
int main() {
    for (int i=0;i<8;i++) {
        const auto dir=std::to_string(i)+"/";
        WriteOptions opt;
        opt.encrypt=true;
        opt.key.fill(42);
        opt.encryptToc=i&1;
        opt.compress=i&2;
        opt.threads=1;
        PackWriter w;
        std::string buf, out;
        std::vector<std::string> parts;
        if (!w.addData("map/a","pilot") || !w.addData("zip",std::string(4096,'z'))) return 1;
        if (i&4) {
            if (!w.writeSplit(buf,parts,opt,SplitOptions{}) || parts.size()!=1) return 2;
            std::ofstream(dir+"content.001.rpkc",std::ios::binary)<<parts[0];
        } else if (!w.writeToString(buf,opt)) return 3;
        std::ofstream(dir+"content.rpak",std::ios::binary)<<buf;
        auto p=Pack::open(memorySource(buf),&opt.key);
        if (!p || (!parts.empty() && !p->attachChunk(1,memorySource(parts[0])))) return 4;
        std::ofstream(dir+"digest",std::ios::binary).write((const char*)p->tocDigest().data(),32);
        p->setVerifyReads(true);
        if (!p->read("map/a",out) || out!="pilot" || !p->read("zip",out) || out!=std::string(4096,'z')) return 5;
        if (i==1 || i==3) for (int j=0;j<7;j++) {
            auto start=std::chrono::steady_clock::now();
            long count=0;
            for (int k=0;k<1000;k++) {
                if (!p->read("zip",out)) return 6;
                count+=out.size();
            }
            auto elapsed=std::chrono::steady_clock::now()-start;
            std::cout<<i<<" "<<count<<" "<<std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()<<"\n";
        }
    }
}
"""

FDG = r"""
use fs
use time
use pack_access as access
use pack_reader as packs
use game/actor_content as actor

fn wipe(s:access.Scratch) { for i in 0..len(s.bytes) { s.bytes[i]=0 } }

fn main() {
    let key:[u8]=array(32,42)
    for i in 0..8 {
        let dir=str(i)
        let digest=fs.read(dir+"/digest",0,32)?
        let a=access.Access {approve:d=>str(d)==digest,open:(out,n,b)=>access.unlock(key,out,n,b),wipe}
        let files=actor.disk()
        files.policy=a
        let read=actor.reader(files,dir)
        assert read("map/a")?=="pilot"
        assert read("zip")?==join(array(4096,"z"),"")
        if i==1||i==3 {
            let path=dir+"/content.rpak"
            let data=fs.read(path,0,fs.info(path)?.size)?
            let p=packs.protected_directory(packs.memory(data),actor.LIMIT,actor.LIMIT,a)?
            for j in 0..7 {
                let start=time.monotonic()
                var count=0
                for k in 0..1000 { count+=len(packs.read(p,"zip",true)?) }
                let ns=time.monotonic()-start
                print($"{i} {count} {ns}")
            }
        }
    }
}
"""


def compare(build):
    cache = (build / "CMakeCache.txt").read_text()
    native = Path(next(line.partition("=")[2] for line in cache.splitlines()
                       if line.startswith("CMAKE_HOME_DIRECTORY:INTERNAL=")))
    with tempfile.TemporaryDirectory(dir=build) as temp:
        d = Path(temp)
        for i in range(8):
            (d / str(i)).mkdir()
        for p in (ROOT / "engine/fledge").iterdir():
            if p.suffix == ".fdg" or p.name in ("game", "fledge.toml", "fledge.lock"):
                (d / p.name).symlink_to(p)
        (d / "run.cpp").write_text(CPP)
        (d / "probe.fdg").write_text(FDG)
        subprocess.run(["clang++", "-std=c++20", "-O3", "-DNDEBUG", "-Wl,-dead_strip", "-I", native,
                        d / "run.cpp", native / "engine/pack/PackWriter.cpp",
                        "-L", build, "-lnemi_pack", "-lnemi_fledge", "-lnemi_engine", "-lnemi_apple",
                        "-framework", "Foundation", "-o", d / "native"], check=True, cwd=d)
        subprocess.run([os.environ["FLEDGE"], "build", "--release", "probe.fdg", "-o", "reader"], cwd=d, check=True)
        for binary in ("native", "reader"):
            times = {1: [], 3: []}
            for line in subprocess.check_output([d / binary], cwd=d, text=True).splitlines():
                case, size, ns = map(int, line.split())
                assert size == 4096000
                times[case].append(ns)
            assert all(len(t) == 7 for t in times.values())
            print(binary, "stored / compressed ns per read", *(statistics.median(t)/1000 for t in times.values()))


if __name__ == "__main__":
    compare(Path(sys.argv[1]).resolve())
