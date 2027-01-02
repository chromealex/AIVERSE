"""Exercise the actual checked-in factory trees with a compiler-free kit."""
import os
from pathlib import Path
import shutil


def exercise(source, repo, kit, configure, check, checkout):
    projects = [Path("demos") / name for name in (
        "campaign-encounter", "fog-memory", "order-upgrade", "selection-targeting")]
    projects += [Path("examples/genres/rts") / name for name in (
        "action-rpg", "city-builder", "colony", "idle", "moba", "survival", "survivors", "tower-defense")]
    labs = [Path("examples/native") / name for name in (
        "mechanics520", "universal_ai", "universal_ai_director", "universal_ai_gather")]
    for project in projects + labs:
        shutil.copytree(source / project / "native", repo / project / "native")
    for candidate in ("", kit):
        for project in projects + labs:
            content = repo / project
            configure("ON", f"-DNEMI_CONTENT_DIR:PATH={content}", f"-DNEMI_NATIVE_DIR:PATH={content / 'native'}",
                      f"-DNEMI_FLEDGE_HEADLESS_KIT={candidate}")
            check(True)
            if project in labs:
                configure("ON", "-DNEMI_NATIVE_DIR=")

    # Reuse the cache. Nothing outside the expected source pair qualifies.
    for index, project in enumerate((projects[1], projects[-1])):
        content = repo / project
        native = content / "native"
        choose = f"-DNEMI_FLEDGE_HEADLESS_KIT={kit if index else ''}"
        configure("OFF", choose, f"-DNEMI_CONTENT_DIR={content}",
                  f"-DNEMI_NATIVE_DIR={repo / projects[0] / 'native'}")
        configure("ON", "-DNEMI_NATIVE_DIR=")
        check(True)
        configure("ON", f"-DNEMI_NATIVE_DIR={native}")
        for path in (native / "CMakeLists.txt", next(native.glob("*.cpp"))):
            original = path.read_bytes()
            saved = path.stat()
            path.write_bytes(original + b"\0extra")
            os.utime(path, ns=(saved.st_atime_ns, saved.st_mtime_ns))
            check(False, "Sample factory changed")
            output = configure("OFF")
            assert "Sample factory inputs changed" in output
            path.write_bytes(original.replace(b"\r\n", b"\n"))
            configure("ON")
            outside = path.rename(content / path.name)
            path.symlink_to(outside)
            configure("OFF")
            path.rename(content / (path.name + ".link"))
            outside.rename(path)
            configure("ON")
        active = next(native.glob("*.cpp"))
        original = active.read_bytes()
        active.write_bytes(next((repo / projects[0] / "native").glob("*.cpp")).read_bytes())
        configure("OFF")
        active.write_bytes(original.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n"))
        configure("ON")
        for extra in ("shadow.h", "project_native.fdg", "project_ai.fdg"):
            path = native / extra
            path.write_text("changed")
            configure("OFF")
            path.rename(content / extra)
            configure("ON")
        outside = native.rename(content / "moved")
        native.symlink_to(outside, target_is_directory=True)
        configure("OFF")
        native.rename(content / "alias")
        outside.rename(native)
        configure("ON")

    # A private Gather header is just as much an input as its factory.
    content = repo / labs[-1]
    native = content / "native"
    configure("ON", f"-DNEMI_CONTENT_DIR={content}", f"-DNEMI_NATIVE_DIR={native}")
    header = native / "CommunityStory.h"
    saved, original = header.stat(), header.read_bytes()
    header.write_bytes(original + b" ")
    os.utime(header, ns=(saved.st_atime_ns, saved.st_mtime_ns))
    check(False, "Sample factory changed")
    configure("OFF")
    configure("OFF", "-DNEMI_NATIVE_DIR=")
    header.write_bytes(original)
    configure("ON")

    # Compiler AUTO and kit AUTO must agree. Only build the guard target.
    configure("ON", "-DNEMI_FLEDGE_HEADLESS_KIT=", f"-DNEMI_FLEDGE_SOURCE:PATH={checkout}")
    for project in labs:
        content = repo / project
        native = content / "native"
        configure("ON", f"-DNEMI_CONTENT_DIR={content}", "-DNEMI_NATIVE_DIR=")
        configure("ON", f"-DNEMI_NATIVE_DIR={native}")
        check(True, target="nemi_headless_factory_check")
    with (native / "CMakeLists.txt").open("a") as declaration:
        declaration.write("\n# replaced\n")
    check(False, "Sample factory changed", target="nemi_headless_factory_check")
    configure("OFF")


if __name__ == "__main__":
    import unittest
    import fledge_headless_kit
    unittest.main(module=fledge_headless_kit, defaultTest="Kit.test_sample_kit")
