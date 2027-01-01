"""Cross-open native and Fledge shard journals, including split frames and recovery."""
import argparse
import os
from pathlib import Path
import statistics
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ENGINE = ROOT / "engine/fledge"

CPP = r"""
#include "engine/net/shard/ShardJournal.h"
#include <cassert>
#include <chrono>
#include <iostream>
using namespace nemi::net::shard;
int main(int argc,char** argv){
    std::string snap,why;
    std::vector<std::string> rows;
    auto f=openFileJournal(argv[1]);
    const auto lease=f->take(snap,rows,why);
    assert(lease);
    if(argc>2){
        assert(snap.size()==8388611 && snap.back()=='s');
        assert(rows.size()==4 && rows[0].size()==8388603 && rows[1].empty());
        assert(rows[2]==std::string("\0\xff",2) && rows[3]=="last");
        std::cout << "cross OK\n";
        return 0;
    }
    assert(f->replace(lease,std::string(8388611,'s')));
    assert(f->append(lease,{std::string(8388603,'r'),"",std::string("\0\xff",2),"last"}));
    for(int repeat=0;repeat<9;++repeat){
        MemoryJournal j;
        auto l=j.take(snap,rows,why);
        const std::vector<std::string> input(4,std::string(80,'a'));
        auto start=std::chrono::steady_clock::now();
        for(int i=0;i<10000;++i) {
            assert(j.append(l,input));
            if(i%32==31) assert(j.replace(l,input.front()));
        }
        auto elapsed=std::chrono::steady_clock::now()-start;
        std::cout<<j.writes()<<" "<<j.bytes()<<" "<<std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count()<<"\n";
    }
}
"""

FDG = r'''
use shard_journal as store
use time

fn main() {
    let source=store.file("native-store")
    let state=store.take(source)?
    assert len(state.snapshot)==8388611&&state.snapshot[8388610]==115
    assert len(state.records)==4&&len(state.records[0])==8388603&&len(state.records[1])==0
    assert state.records[2][1]==255&&str(state.records[3])=="last"
    store.close(source)
    let target_=store.file("fdg-store")
    let l=store.take(target_)?.lease
    assert store.replace(target_,l,state.snapshot)
    assert store.append(target_,l,state.records)
    store.close(target_)
    for repeat in 0..9 {
        let j=store.memory()
        let lease=store.take(j)?.lease
        let input:[[u8]]=array(4,array(80,97))
        let start=time.monotonic()
        for i in 0..10000 {
            assert store.append(j,lease,input)
            if i%32==31 { assert store.replace(j,lease,input[0]) }
        }
        let elapsed=time.monotonic()-start
        print($"{j.writes} {store.bytes(j)} {elapsed}")
    }
}
'''


def timing(output):
    rows = [list(map(int, line.split())) for line in output.splitlines()]
    assert len(rows) == 9 and all(row[:2] == [10312, 5200] for row in rows)
    return statistics.median(row[2] for row in rows[1:]) / 1e6


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    opt = parser.parse_args()
    build = opt.build.resolve()
    with tempfile.TemporaryDirectory(dir=build, prefix="shard-journal-") as work:
        d = Path(work)
        env = dict(os.environ, TMPDIR=work, CLANG_MODULE_CACHE_PATH=str(d/"modules"))
        for p in ENGINE.iterdir():
            if p.suffix == ".fdg" or p.name in ("fledge.toml", "fledge.lock"):
                (d / p.name).symlink_to(p)
        (d/"probe.fdg").write_text(FDG)
        (d/"run.cpp").write_text(CPP)
        subprocess.run(["clang++", "-std=c++20", "-O2", "-I", ROOT, "run.cpp",
                        ROOT / "engine/net/shard/ShardJournal.cpp", build / "libnemi_engine.a",
                        build / "libnemi_fledge.a", "-Wl,-dead_strip", "-o", "native"], cwd=d, env=env, check=True)
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", "probe.fdg", "-o", "current"],
                       cwd=d, env=env, check=True)

        def run(*cmd):
            return subprocess.check_output(cmd, cwd=d, env=env, timeout=90)

        before = timing(run("./native", "native-store"))
        with (d/"native-store/world.1.wal").open("ab") as f:
            f.write(b"WAL1")
        after = timing(run("./current"))
        for name in ("world.1.wal", "world.1.snapshot"):
            assert (d/"native-store"/name).read_bytes() == (d/"fdg-store"/name).read_bytes()
        with (d/"fdg-store/world.1.wal").open("ab") as f:
            f.write(b"WAL1")
        assert run("./native", "fdg-store", "cross") == b"cross OK\n"
        assert (d/"native-store/world.1.wal").read_bytes() == (d/"fdg-store/world.1.wal").read_bytes()
        print("two-way shard snapshot and WAL matched, 10312 memory writes ms", before, after)


if __name__ == "__main__":
    main()
