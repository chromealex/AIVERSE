#!/usr/bin/env python3
"""Evidence reader regression fixtures, not GPU tests."""
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path
from verify_ctest import evaluate

GPU = "macro_gpu_screen_metal"
FULL = "\n".join([
    "[macro-gpu] device: fixture",
    "[macro-gpu] PASS 4K macro3 tail: 16 records",
    "[macro-gpu] PASS odd viewport clipped footprints: 6 records",
    "[macro-gpu] PASS uint32 maximum sample ID: 16 records",
] + ["[macro-gpu] PASS resolve 4x4: 1 pixel groups"] * 7
  + ["[macro-gpu] PASS capture 4x4 tile 4 orientation 0: 16 records"] * 16
  + ["[macro-gpu] PASS guarded HDR composition: 1 changed"] * 16
  + ["[macro-gpu] PASS spatial feather"] * 4
  + ["[macro-gpu] full native fixture PASS"])


class EvidenceTests(unittest.TestCase):
    def report(self, rows, expected):
        root = ET.Element("testsuite")
        for name, status, child, output in rows:
            case = ET.SubElement(root, "testcase", name=name, status=status)
            if child:
                ET.SubElement(case, child)
            ET.SubElement(case, "system-out").text = output
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "results.xml"
            ET.ElementTree(root).write(path)
            return evaluate(path, expected)

    def test_complete(self):
        result = self.report([("macro_screen", "run", None, ""), (GPU, "run", None, FULL)],
                             ["macro_screen", GPU])
        self.assertTrue(result["passed"])
        self.assertEqual(result["tests"][GPU]["markers"]["hdr"], 16)

    def test_failure_skip_and_missing(self):
        for status, child in (("fail", "failure"), ("run", "failure"),
                              ("notrun", "skipped"), ("run", "skipped"),
                              ("run", "error"), ("unknown", None)):
            with self.subTest(status=status, child=child):
                self.assertFalse(self.report([(GPU, status, child, FULL)], [GPU])["passed"])
        self.assertEqual(self.report([], [GPU])["tests"][GPU]["status"], "MISSING")

    def test_partial(self):
        for output in (FULL.replace("[macro-gpu] PASS spatial feather", ""),
                       FULL.replace("[macro-gpu] PASS guarded HDR composition:", "[macro-gpu] SKIP HDR:"),
                       FULL + "\n[macro-gpu] SKIP HDR composition",
                       "[macro-gpu] full native fixture PASS",
                       FULL + "\n[macro-gpu] full native fixture PASS"):
            with self.subTest(output=output[:70]):
                self.assertEqual(self.report([(GPU, "run", None, output)], [GPU])
                                 ["tests"][GPU]["status"], "INCOMPLETE")

    def test_duplicate_unexpected(self):
        row = ("macro_screen", "run", None, "")
        self.assertEqual(self.report([row, row], ["macro_screen"])
                         ["tests"]["macro_screen"]["status"], "DUPLICATE")
        self.assertFalse(self.report([row, (GPU, "run", None, FULL)], ["macro_screen"])["passed"])
        with self.assertRaises(ValueError):
            self.report([row], ["macro_screen", "macro_screen"])

    def test_invalid_xml(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "broken.xml"
            path.write_text("<truncated")
            with self.assertRaises(ET.ParseError):
                evaluate(path, ["macro_screen"])


if __name__ == "__main__":
    unittest.main()
