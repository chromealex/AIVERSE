"""Exercise source selection and incremental guards with the pinned compiler."""
import argparse
import os
import sys
from pathlib import Path
import shutil
import subprocess
import tempfile

from fledge_compiled_extension import ROOT, prepare


def check(source):
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp).resolve() / "provider with spaces"
        prepare(folder)
        project = folder / "project"
        build = folder / "build"
        provider = folder / "pulse.c"
        key = "NEMI_FLEDGE_COMPILED_BINDINGS"
        link = folder / "link.c"
        link.symlink_to(provider)
        directory = folder / "dir.c"
        directory.mkdir()
        plain = folder / "plain"
        shutil.copytree(project, plain, ignore=shutil.ignore_patterns("native"))
        (plain / "rules.json").write_text("{}", encoding="utf-8")

        def configure(path, expected="", *extra, content=project):
            cmd = ["cmake", "-S", ROOT, "-B", build, "-DNEMI_HEADLESS_ONLY=ON",
                   "-DNEMI_FLEDGE_HEADLESS=AUTO", "-DNEMI_FLEDGE_HEADLESS_KIT=",
                   "-DNEMI_BUILD_TESTS=OFF", "-DNEMI_FETCH_TEMPLATES=OFF",
                   "-DNEMI_FLEDGE_INTERPRETER=OFF", f"-DNEMI_CONTENT_DIR={content}",
                   f"-DNEMI_FLEDGE_SOURCE={source}", f"-D{key}={path}", *extra]
            p = subprocess.run(cmd, capture_output=True, text=True, timeout=120)
            output = " ".join((p.stdout + p.stderr).split())
            assert (p.returncode != 0) == bool(expected) and expected in output, output

        configure(provider)
        for path in ("relative.c", folder / "bad.h", f"{provider};{provider}",
                     folder / "$<CONFIG>.cpp"):
            configure(path, key + " must name one absolute")
        for path in (link, directory, folder / "missing.cpp"):
            configure(path, key + " requires a regular source")
        configure(provider, key + " requires compilation from source", f"-DNEMI_FLEDGE_HEADLESS_KIT={folder}")
        configure(provider, "needs NEMI_FLEDGE_HEADLESS=AUTO or ON", "-DNEMI_FLEDGE_HEADLESS=OFF")
        configure(provider, key + " requires a compiled project_native.fdg", content=plain)
        configure(provider, key + " requires the pinned Fledge compiler", f"-DNEMI_FLEDGE_SOURCE={folder}/absent")
        configure(provider)

        def guard(ok):
            p = subprocess.run(["cmake", "--build", build, "--target", "nemi_compiled_binding_check"],
                               capture_output=True, text=True, timeout=120)
            assert (p.returncode == 0) == ok, p.stdout + p.stderr

        guard(True)
        saved = provider.rename(folder / "same source.c")
        provider.symlink_to(saved)
        guard(False)
        provider.unlink()
        saved.rename(provider)
        guard(True)
        # A regular generated installer can keep its editable sources even
        # in a compiled-only build. A provider import still needs its source.
        rejected = "NEMI_HEADLESS_ONLY requires a supported Fledge project"
        configure("", rejected)
        generator = [sys.executable, "-B", ROOT / "tools/agent_bridge/native_module.py",
                     "new", "--project", plain, "--id"]
        for name in ("pulse", "relay"):
            subprocess.run([*generator, name], check=True, stdout=subprocess.PIPE)
            configure("", content=plain)
        registry = plain / "native"
        twin = registry / "pulse/pulse.twin.fdg"
        backup = twin.rename(folder / twin.name)
        configure("", rejected, content=plain)
        backup.rename(twin)
        configure("", content=plain)
        original = twin.stat()
        complete = twin.read_bytes()
        twin.write_bytes(b"\0" * len(complete))
        os.utime(twin, ns=(original.st_atime_ns, original.st_mtime_ns))
        guard_data = ["cmake", "--build", build, "--target", "nemi_headless_data_check"]
        result = subprocess.run(guard_data, capture_output=True, text=True, timeout=120)
        assert result.returncode and "Project inputs changed" in result.stdout + result.stderr
        twin.write_bytes(complete)
        configure("", content=plain)
        subprocess.run(guard_data, check=True, timeout=120)
        original = registry / "project_native.fdg"
        original.write_text(original.read_text() + "// stale\n")
        configure("", rejected, content=plain)
        print("Compiled binding selection and incremental guards passed")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    check(parser.parse_args().source.resolve())
