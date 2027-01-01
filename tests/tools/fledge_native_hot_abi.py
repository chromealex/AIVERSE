"""Compare the original loadNativeCode checks with inert, statically linked tables."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]

# Use the actual NativeModule sizes, compiler identity and C ABI from the host.
# Enter immediately after symbol lookup and stop before taking shared ownership.
CPP = r'''
#include "engine/game/NativeAbi.h"
#include <cstring>
#include <iostream>
using namespace nemi::game;
static unsigned mask, calls;
static NativeModule instance;
static NativeModule* create() { ++calls; return mask & 2048 ? nullptr : &instance; }
static void destroy(NativeModule*) {}
static const NemiNativeModuleAbi* table() {
    static NemiNativeModuleAbi t;
    t = {mask & 4 ? UINT32_MAX : kNativeModuleAbi,
         uint32_t(sizeof(NativeModule) + !!(mask & 8)), uint32_t(sizeof(NativeState) + !!(mask & 16)),
         mask & 32 ? nullptr : mask & 64 ? "other" : nativeToolchainId(),
         mask & 128 ? nullptr : mask & 256 ? "Pulse" : "pulse", UINT32_MAX,
         mask & 512 ? nullptr : create, mask & 1024 ? nullptr : destroy};
    return mask & 2 ? nullptr : &t;
}
static std::string check(const std::string& expectedId) {
    auto fail=[](const std::string& why){return why;};
    auto entry = mask & 1 ? nullptr : table;
    CHECKS
    return std::to_string(abi->version);
}
int main() {
    std::cout << sizeof(NativeModule) << " " << sizeof(NativeState) << "\n"
              << nativeToolchainId() << "\n" << kNativeModuleAbiSymbol << "\n";
    for (mask=0;mask<4096;++mask) {
        calls=0;
        auto reply=check("pulse");
        std::cout << calls << " " << reply << "\n";
    }
}
'''

PROBE = r'''
use game/native_hot as hot
fn _table(host:hot.HostLayout,m:long) -> hot.Abi? {
    if m&2!=0 { return none }
    let tool:str?=m&32!=0 ? none : (m&64!=0 ? "other" : host.toolchain)
    let id:str?=m&128!=0 ? none : (m&256!=0 ? "Pulse" : "pulse")
    return hot.Abi {abi:m&4!=0 ? 4294967295 : hot.ABI_VERSION,
        module_size:host.module_size+(m&8!=0 ? 1 : 0),state_size:host.state_size+(m&16!=0 ? 1 : 0),
        toolchain:tool,id,version:4294967295,create:m&512==0,destroy:m&1024==0}
}
fn main() {
    let host=hot.HostLayout {module_size:MODULE_SIZE,state_size:STATE_SIZE,toolchain:TOOLCHAIN}
    print(hot.ABI_SYMBOL)
    for i in 0..4096 {
        let m=long(i)
        if let version=hot.check_abi(host,"pulse",m&1==0,_table(host,m)) {
            if let _=hot.check_instance(m&2048==0) { print("1 "+str(version)) }
            else why { print("1 "+why) }
        } else why { print("0 "+why) }
    }
}
'''


def compare(work, floating):
    src = (ROOT / "engine/game/NativeHotReload.cpp").read_text()
    start = src.index("if (!entry) return fail(")
    checks = src[start:src.index("LoadedNativeCode out;", start)]
    (work / "native.cpp").write_text(CPP.replace("CHECKS", checks))
    env = dict(os.environ, TMPDIR=str(work), CLANG_MODULE_CACHE_PATH=str(work / "modules"))
    subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-O2", "-I", ROOT,
                    f"-DNEMI_NUMERIC_FLOAT={int(floating)}", "native.cpp", "-o", "native"],
                   cwd=work, env=env, check=True)
    layout, compiler, *expected = subprocess.check_output(["./native"], cwd=work, text=True).splitlines()
    module, state = layout.split()
    probe = PROBE.replace("MODULE_SIZE", module).replace("STATE_SIZE", state).replace("TOOLCHAIN", json.dumps(compiler))
    (work / "probe.fdg").write_text(probe)
    for source in (ROOT / "engine/fledge").iterdir():
        if source.suffix == ".fdg" or source.name in ("fledge.toml", "fledge.lock", "game", "gpu.c"):
            (work / source.name).symlink_to(source)
    mode = ["--feature", "float"] if floating else []
    actual = subprocess.check_output([os.environ.get("FLEDGE", "fledge"), "run", *mode, "probe.fdg"],
                                     cwd=work, env=env, text=True).splitlines()
    if len(actual) != len(expected):
        raise AssertionError(f"expected {len(expected)} lines, got {len(actual)}")
    for i, (old, new) in enumerate(zip(expected, actual)):
        if old != new:
            raise AssertionError(f"{'symbol' if i == 0 else i - 1}: native {old!r}, Fledge {new!r}")
    print("float" if floating else "fixed", "ABI export and 4096 combinations matched")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--float", action="store_true")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="native-abi-") as temp:
        compare(Path(temp).resolve(), args.float)
