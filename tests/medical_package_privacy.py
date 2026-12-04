"""Run with python3 -B tests/medical_package_privacy.py from the repository root."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools/medical-sdk"))
import package as sdk


class PortableArchive(unittest.TestCase):
    def test_roots(self):
        for sep, root in [("/", "Volumes"), ("/", "Users"), ("/", "home"),
                          ("/", "private/var/folders"), (chr(92), "Users")]:
            for codec in ("utf-8", "utf-16-le", "utf-16-be"):
                path = sep.join(("", root, "fixture", "sample.c"))
                with self.assertRaisesRegex(ValueError, "Local path"):
                    sdk.check_portable(b"binary" + path.encode(codec), "module")
        sdk.check_portable(b"./third_party/example.c", "module")

    def test_installer_is_portable(self):
        sdk.check_portable(Path(sdk.__file__).read_bytes(), "package.py")


if __name__ == "__main__":
    unittest.main()
