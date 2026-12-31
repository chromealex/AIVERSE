"""Check both Desync.cpp implementations against the same release Fledge runtime."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
CPP = "engine/net/lockstep/Desync.cpp"
CHECK = r"""
#include "engine/net/lockstep/Desync.h"
#include "Call.h"
#include <algorithm>
#include <bit>
#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <tuple>

namespace nemi::net::lockstep {
namespace before {
OLD_CODE
}
namespace after {
NEW_CODE
}
using namespace std::chrono;
auto primitive(const HashSections::Value& v) {
    return std::tuple(v.kind,v.label,v.bits,std::bit_cast<uint64_t>(v.num));
}
auto summary(const SectionDiff& x) {
    return std::tie(x.kind,x.name,x.id,x.hashA,x.hashB,x.hasValue,x.valueIndex,x.valuesA,x.valuesB,x.label);
}
void compare(const DesyncReport& a, const DesyncReport& b) {
    const auto old = before::diffDesync(a,b), now = after::diffDesync(a,b);
    assert(old.comparable == now.comparable && old.checksumsDiffer == now.checksumsDiffer && old.problem == now.problem);
    assert(old.sections.size() == now.sections.size());
    for (size_t i = 0; i < old.sections.size(); ++i) {
        const auto& x = old.sections[i];
        const auto& y = now.sections[i];
        assert(summary(x)==summary(y) && primitive(x.valueA)==primitive(y.valueA) && primitive(x.valueB)==primitive(y.valueB));
    }
    for (size_t limit : {0,1,40,1000})
        assert(before::formatDesyncDiff(old,limit)==after::formatDesyncDiff(now,limit));
}
void measure(const DesyncReport& a, const DesyncReport& b, int stride) {
    compare(a,b);
    std::vector<double> times[2];
    size_t bytes[2]{};
    for (int i=0;i<14;++i) {
        const int newer=i%2;
        const auto start=steady_clock::now();
        for (int j=0;j<100;++j) {
            auto text = newer ? after::formatDesyncDiff(after::diffDesync(a,b),40)
                              : before::formatDesyncDiff(before::diffDesync(a,b),40);
            bytes[newer]+=text.size();
        }
        times[newer].push_back(duration<double,std::micro>(steady_clock::now()-start).count()/100);
    }
    assert(bytes[0]==bytes[1]);
    for (auto& sample:times) std::sort(sample.begin(),sample.end());
    std::cout << "1024 rows, stride " << stride << " median us old " << times[0][3] << " new " << times[1][3] << '\n';
}
void run() {
    std::mt19937 rng(7);
    for (int i=0;i<4096;++i) {
        DesyncReport a{.buildId="test"}, b{.buildId="test"};
        a.tick=i%13==0; a.seed=i%7==0; b.dataHash=i%11==0; a.checksum=i%2;
        for (auto* s:{&a.sections,&b.sections}) {
            s->captureValues=rng()%4!=0;
            s->labels={"",s==&a.sections?"first":"second"};
            for (int n=rng()%20;n>0;--n) {
                auto& e=s->entries.emplace_back();
                e.name=rng()%2 ? "units" : "players";
                e.id=rng()%3; e.hash=rng()%5;
                for (int m=rng()%4;m>0;--m)
                    e.values.push_back({"iuds"[rng()%4],uint16_t(rng()%3),rng()%7,double(rng()%11)});
            }
        }
        compare(a,b);
    }
    std::cout << "4096 pairs identical\n";
    for (int stride:{64,1}) {
        DesyncReport a{.buildId="test"};
        a.sections.captureValues=true;
        for (uint64_t i=0;i<1024;++i)
            a.sections.entries.push_back({"entity",i,i,{{'u',0,i,0}},1});
        auto b=a;
        for (int i=0;i<1024;i+=stride) {
            ++b.sections.entries[i].hash;
            ++b.sections.entries[i].values[0].bits;
        }
        measure(a,b,stride);
    }
}
}
int main() { nemi::net::lockstep::run(); }
"""


def comparison(source):
    begin = source.index("using namespace nemi::fledge::detail;")
    end = source.index("std::string DesyncReport::encode")
    return source[begin:end] + source[source.index("DesyncDiff diffDesync("):source.rindex("} // namespace nemi")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--before", default="f90c9f23ca")
    args = parser.parse_args()
    prior = subprocess.check_output(["git", "show", f"{args.before}:{CPP}"], cwd=ROOT, text=True)
    source = (ROOT / CPP).read_text()
    exports = (ROOT / "engine/fledge/exports/media.fdg").read_text()
    # Call.h includes helpers for three unrelated arrays. Request their ABI types too.
    api = "use desync\n@export(probe_types) fn probe(x:[int],y:[f32],z:[str]) -> int = len(x)+len(y)+len(z)\n"
    for block in exports.split("\n\n"):
        if block.startswith("@export(nemi_fdg_desync_"):
            api += block + "\n"
    with tempfile.TemporaryDirectory(prefix="desync-") as work:
        root = Path(work)
        for name in ("Call.h", "ThreadEnd.h", "desync.fdg"):
            shutil.copyfile(ROOT / "engine/fledge" / name, root / name)
        (root / "nemi_fdg.fdg").write_text(api)
        (root / "probe.cpp").write_text(CHECK.replace("OLD_CODE", comparison(prior)).replace("NEW_CODE", comparison(source)))
        subprocess.run([os.environ.get("FLEDGE", "fledge"), "build", "--release", "--lib", "static",
                        "nemi_fdg.fdg", "-o", "libnemi_fdg.a"], cwd=root, check=True)
        (root / "generated").mkdir()
        shutil.copyfile(root / "nemi_fdg.h", root / "generated/nemi_fdg.h")
        subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O3", "-I", ROOT, "probe.cpp",
                        "libnemi_fdg.a", "-lm", "-lpthread", "-o", "probe"], cwd=root, check=True)
        subprocess.run([root / "probe"], cwd=root, check=True)


if __name__ == "__main__":
    main()
