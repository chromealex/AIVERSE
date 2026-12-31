"""Check the project bot reader against Config.h and the matching numeric build."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
DRIVER = r"""
#include "engine/bots/Config.h"
#include "settings.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

using namespace nemi;
namespace bots = nemi::lib::bots;
std::string native(const std::string& text, int fallback) {
    try {
        auto b = Json::parse(text);
        bots::keys(b, {"preset", "ticks", "reach"});
        auto p = bots::preset(b);
        auto ticks = bots::integer(b,"ticks",fallback,-4,4);
        auto reach = bots::number(b,"reach",Real::fromInt(1),Real::fromInt(-2),Real::fromInt(2));
        return p+"/"+std::to_string(ticks)+"/"+std::to_string(q16(reach));
    } catch (const JsonError& e) { return e.what(); }
}
std::string port(const std::string& text, int fallback) {
    auto s = read_bot({text.data(), int64_t(text.size())},fallback);
    if (!s.ptr) throw std::runtime_error("bot probe failed");
    return std::string(s.ptr,size_t(s.len));
}
int main() {
    std::vector<std::string> values = {"false","null","[]","{}","\"guard\"","1e2","-0.000001","3.999999","4.000001"};
    for (int i=-128;i<=128;i++) values.push_back(std::to_string(i/16.0));
    std::vector<std::string> cases = {"{}","null","[]","{\"z\":1,\"a\":2}"};
    for (auto k : {"ticks","reach","preset"}) for (const auto& v : values)
        cases.push_back(std::string("{\"")+k+"\":"+v+"}");
    size_t count = 0;
    for (const auto& s : cases) for (int fallback : {-5,-4,0,4,5}) {
        auto a = native(s,fallback), b = port(s,fallback);
        if (a!=b) { std::cerr<<s<<" "<<fallback<<" "<<a<<" vs "<<b<<"\n"; return 1; }
        ++count;
    }
    std::cout << count << " matching settings\n";
    std::vector<std::string> valid;
    for (int i=0;i<10000;i++)
        valid.push_back("{\"ticks\":"+std::to_string(i%9-4)+",\"reach\":0.5,\"preset\":\"guard\"}");
    std::vector<double> times[2];
    size_t bytes[2]{};
    for (int j=0;j<10;j++) for(int k=0;k<2;k++) {
        int i=(j+k)%2;
        auto fn=i?port:native;
        auto start=std::chrono::steady_clock::now();
        for (auto& s : valid) bytes[i]+=fn(s,1).size();
        if (j) times[i].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());
    }
    for (auto& t : times) { std::sort(t.begin(),t.end()); std::cout << t[4] << " ms "; }
    std::cout<<"for 10000 valid documents, C++ then Fledge\n";
    return bytes[0]!=bytes[1];
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve()
    with tempfile.TemporaryDirectory() as work:
        d = Path(work)
        source = ROOT / "engine/fledge"
        for path in [source / "game", *source.glob("*.fdg"), *source.glob("fledge.*")]:
            (d / path.name).symlink_to(path)
        case = (ROOT / "tests/fledge/modules/bot_config_test.fdg").read_text()
        (d / "settings.fdg").write_text(case.split('test "')[0] +
            '@export(read_bot) fn probe(text:str,n:int) -> str = result(text,n)\n')
        (d / "check.cpp").write_text(DRIVER)
        mode = ["--feature", "float"] if args.float else []
        subprocess.run([os.environ.get("FLEDGE","fledge"), "build", "--release", *mode,
                        "--lib","static","settings.fdg","-o","libsettings.a","--emit-c","settings.c"],
                       cwd=d, check=True, stdout=subprocess.DEVNULL)
        subprocess.run([os.environ.get("CXX","c++"), "-std=c++20","-O3","-I",ROOT,
                        "-DNEMI_NUMERIC_FLOAT="+str(int(args.float)), "check.cpp",
                        "libsettings.a",build / "libnemi_engine.a",build / "libnemi_fledge.a",
                        "-o","check"],cwd=d,check=True)
        subprocess.run(["./check"],cwd=d,check=True)


if __name__ == "__main__":
    main()
