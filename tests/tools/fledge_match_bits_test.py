#!/usr/bin/env python3
"""Regenerate the list writer from the old translator input and check its actual word stream."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ADAPTER = Path("engine/game/fledge/MatchCrossing.cpp")
TRANSLATOR = ROOT / "tools/fledge/game_translator/repo_crossing.py"


def block(source, start, end="\n}"):
    at = source.index(start)
    return source[at:source.index(end, at) + len(end)]


def main():
    source = (ROOT / ADAPTER).read_text()
    step = block(source, "struct Step {", "\n};")
    writer = "template <class L> static void giveList("
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        gl = root / "gl"
        gl.mkdir()
        (root / ADAPTER).parent.mkdir(parents=True)
        for name in ("crossing", "crossing_core", "crossing_take_base", "crossing_take"):
            (gl / (name + ".h")).touch()
        (gl / "crossing_base.h").write_text("// The state of a match\nstruct Out {};\n" + step + """
template <class L> void giveList(Out& o, const L& l, size_t n) {
    o.put(int64_t(n));
    for (size_t i = 0; i < n; ++i) { Step s(o, [&] { return "[" + std::to_string(i) + "]"; }); give(o, l[i]); }
}
""")
        subprocess.run([sys.executable, TRANSLATOR, root], check=True, stdout=subprocess.DEVNULL,
                       env={**os.environ, "NEMI_TRANSLATOR_WORK": work})
        generated = (root / ADAPTER).read_text()
        method = block(generated, writer)
        if method != block(source, writer):
            sys.exit("The generated list writer differs from MatchCrossing.cpp")
        headers = "\n".join(line for line in generated.splitlines() if line.startswith("#include <"))
        arithmetic = block(source, "template <class T> requires std::is_arithmetic_v<T>")
        probe = root / "probe.cpp"
        probe.write_text(headers + """
#include "engine/game/fledge/MatchCrossing.h"
using Out = nemi::game::MatchWords;
""" + step + "\n" + arithmetic + "\n" + method + """
int main() {
    Out out;
    out.find = 2;
    giveList(out, std::vector<bool>{true, false, true}, 3);
    giveList(out, std::vector<bool>{}, 0);
    const int values[] = {-3, 5};
    giveList(out, values, 2);
    return out.found != "[1]" || !out.path.empty() || out.w != std::vector<int64_t>{3, 1, 0, 1, 0, 2, -3, 5};
}
""")
        exe = root / "probe"
        subprocess.run([os.environ.get("CXX", "c++"), "-std=c++20", "-I", ROOT, probe, "-o", exe], check=True)
        subprocess.run([exe], check=True)
    print("PASS match words and diagnostic path for packed bits and a C array")


if __name__ == "__main__":
    main()
