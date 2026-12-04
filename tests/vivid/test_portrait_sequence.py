"""Verify portrait sequence rejection and actual FFmpeg timestamp round-trip."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from portrait_sequence import read_frames, run


class PortraitSequenceTests(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.table = Path(folder.name) / "fixture.frames"
        self.rows = [f"{42+i} {1000+i*16667+i%7} 16 16" for i in range(120)]
        self.table.write_text("\n".join(self.rows))

    def test_round_trip(self):
        self.table.with_suffix(".rgba").write_bytes(bytes(120*16*16*4))
        run(self.table, True)
        run(self.table, False)

    def test_missing_pixels(self):
        self.table.with_suffix(".rgba").write_bytes(bytes(16*16*4))
        with self.assertRaises(ValueError):
            run(self.table, True)

    def test_bad_records(self):
        for rows in (self.rows[:-1], self.rows[:10]+self.rows[9:119],
                     self.rows[:2]+["44 0 16 16"]+self.rows[3:],
                     self.rows[:-1]+["161 2000000 16 17"]):
            with self.subTest(last=rows[-1]):
                self.table.write_text("\n".join(rows))
                with self.assertRaises(ValueError):
                    read_frames(self.table)


if __name__ == "__main__":
    unittest.main()
