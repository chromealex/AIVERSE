"""Check framework isolation for the macOS headless Release fallback."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def link(build, name):
    return (build / "CMakeFiles" / (name + ".dir") / "link.txt").read_text()


def configure(folder, config, *extra):
    subprocess.run(["cmake", "-G", "Unix Makefiles", "-S", ROOT, "-B", folder,
                    "-DCMAKE_BUILD_TYPE=" + config, "-DNEMI_BUILD_HEADLESS=ON",
                    "-DNEMI_FLEDGE_HEADLESS=OFF", "-DNEMI_FLEDGE_NETWORK=OFF",
                    "-DNEMI_BUILD_TESTS=OFF", "-DNEMI_BUILD_CLIENT=OFF",
                    "-DNEMI_BUILD_TOOLS=OFF", "-DNEMI_BUILD_SERVER=ON", *extra],
                   check=True, stdout=subprocess.DEVNULL, timeout=180)
    for target in ("nemi_server", "nemi_community_llm_host"):
        assert "Foundation" in link(folder, target)
    return link(folder, "nemi_headless")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("release", type=Path, help="ordinary macOS OFF executable")
    args = parser.parse_args()
    if sys.platform != "darwin":
        parser.error("requires macOS and otool")
    deps = subprocess.check_output(["otool", "-L", args.release], text=True)
    assert "Foundation.framework" not in deps and "libobjc." not in deps
    with tempfile.TemporaryDirectory() as work:
        root = Path(work)
        normal = configure(root / "ordinary", "Release")
        assert "Foundation" not in normal and "-dead_strip" in normal
        assert "Foundation" in configure(root / "debug", "Debug")
        assert "Foundation" in configure(root / "reload", "Release", "-DNEMI_NATIVE_HOT_RELOAD=ON")
        assert "Foundation" in configure(root / "custom", "Release",
                                         "-DNEMI_NATIVE_DIR=" + str(ROOT / "examples/native/income"))
    print("Mach-O dependencies and four native headless configurations passed")


if __name__ == "__main__":
    main()
