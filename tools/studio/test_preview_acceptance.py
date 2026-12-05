"""Regression fixtures for the strict Studio Preview JUnit gate."""
import contextlib
import io
from pathlib import Path
import tempfile
import unittest
import xml.etree.ElementTree as ET

from preview_acceptance import REQUIRED, main, violations


class PreviewAcceptanceTests(unittest.TestCase):
    def setUp(self):
        self.root = ET.Element("testsuite")
        for name in REQUIRED:
            ET.SubElement(self.root, "testcase", name=name, status="run")

    def test_complete_report(self):
        self.assertEqual(violations(self.root), [])

    def test_missing_result(self):
        self.root.remove(self.root[0])
        self.assertIn(f"{REQUIRED[0]}: expected one result, found 0", violations(self.root))

    def test_duplicate_result(self):
        ET.SubElement(self.root, "testcase", name=REQUIRED[0], status="run")
        self.assertIn(f"{REQUIRED[0]}: expected one result, found 2", violations(self.root))

    def test_failed_or_skipped_required_test(self):
        for tag in ("failure", "error", "skipped"):
            with self.subTest(tag=tag):
                child = ET.SubElement(self.root[0], tag)
                self.assertIn(f"{REQUIRED[0]}: not passed", violations(self.root))
                self.root[0].remove(child)
        self.root[0].set("status", "notrun")
        self.assertIn(f"{REQUIRED[0]}: not passed", violations(self.root))

    def test_unrelated_skipped_test(self):
        ET.SubElement(ET.SubElement(self.root, "testcase", name="unrelated", status="notrun"), "skipped")
        self.assertEqual(violations(self.root), [])

    def test_contracts_only_never_waives_other_required_cases(self):
        with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stderr(io.StringIO()), contextlib.redirect_stdout(io.StringIO()):
            report = Path(folder) / "report.xml"
            self.root.remove(self.root[0])  # GPU is excluded only by explicit CI mode.
            ET.ElementTree(self.root).write(report, encoding="utf-8")
            self.assertEqual(main([str(report)]), 1)
            self.assertEqual(main([str(report), "--contracts-only"]), 0)
            self.root.remove(self.root[0])
            ET.ElementTree(self.root).write(report, encoding="utf-8")
            self.assertEqual(main([str(report), "--contracts-only"]), 1)

    def test_malformed_missing_and_valid_cli_reports(self):
        with tempfile.TemporaryDirectory() as folder, contextlib.redirect_stderr(io.StringIO()), contextlib.redirect_stdout(io.StringIO()):
            report = Path(folder) / "report.xml"
            self.assertEqual(main([str(report)]), 1)
            report.write_text("<invalid", encoding="utf-8")
            self.assertEqual(main([str(report)]), 1)
            ET.ElementTree(self.root).write(report, encoding="utf-8")
            self.assertEqual(main([str(report)]), 0)


if __name__ == "__main__":
    unittest.main()
