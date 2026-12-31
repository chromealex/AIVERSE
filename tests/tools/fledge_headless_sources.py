"""In-memory checks for the Git snapshot used by packaged headless kits."""
import hashlib
import io
from pathlib import Path
import sys
import tarfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.release.headless_sources import SourceError, replacements

ALIAS = "engine/fledge/move.fdg"
BODY = "engine/compute/shaders/move.fdg"
BUILDER = "tools/fledge/build_battle.py"
DATA = b"fn move() {}\n"


def manifest(sources):
    return {"inputs": {name: hashlib.sha256(data).hexdigest() for name, data in sources.items()}}


def snapshot(entries):
    buf = io.BytesIO()
    with tarfile.open(fileobj=buf, mode="w") as archive:
        for name, content in entries:
            member = tarfile.TarInfo(name)
            if isinstance(content, tuple):
                member.type, member.linkname = content
                archive.addfile(member)
            elif isinstance(content, str):
                member.type, member.linkname = tarfile.SYMTYPE, content
                archive.addfile(member)
            else:
                member.size = len(content)
                archive.addfile(member, io.BytesIO(content))
    buf.seek(0)
    return tarfile.open(fileobj=buf)


class HeadlessSources(unittest.TestCase):
    def check(self, entries, sources, excluded=()):
        with snapshot(entries) as archive:
            return replacements(archive, manifest(sources), excluded)

    def rejected(self, entries, sources, excluded=()):
        with self.assertRaises(SourceError) as caught:
            self.check(entries, sources, excluded)
        self.assertNotIn("private-name", str(caught.exception))
        self.assertNotIn("/", str(caught.exception))

    def test_chained_forward_links_and_ordinary_files(self):
        entries = [(ALIAS, "../compute/link"), ("engine/compute/link", "./shaders/move.fdg"),
                   (BODY, DATA), (BUILDER, b"raise RuntimeError()\n")]
        expected = {ALIAS: DATA, BUILDER: entries[-1][1]}
        for order in (entries, entries[::-1]):
            self.assertEqual(self.check(order, expected), {ALIAS: DATA})
        self.rejected(entries, {**expected, ALIAS: b"../compute/link"})
        self.rejected(entries, expected, ("engine/compute/shaders/",))
        self.rejected(entries, expected, ("tools/",))
        self.rejected([(ALIAS, DATA)], {ALIAS: DATA, BUILDER: DATA})

    def test_text_replacements_require_exact_digests(self):
        lf = b"a\nb\n"
        crlf = b"a\r\nb\r\n"
        for raw, wanted in ((lf, crlf), (crlf, lf)):
            self.assertEqual(self.check([(BUILDER, raw)], {BUILDER: wanted}), {BUILDER: wanted})
            self.assertEqual(self.check([(BUILDER, raw)], {BUILDER: raw}), {})
            self.rejected([(BUILDER, raw)], {BUILDER: wanted+b"!"})
            self.rejected([(ALIAS, raw)], {ALIAS: wanted})
            for prefix in (b"\x00", b"\x01", b"\xff"):
                self.rejected([(BUILDER, prefix+raw)], {BUILDER: prefix+wanted})

    def test_discovered_files_cannot_be_omitted(self):
        for name in ("engine/fledge/game/deep/data", "engine/fledge/game/extra_test.fdg",
                     "engine/fledge/other.fdg", "engine/fledge/codec.c"):
            self.rejected([(name, DATA), (ALIAS, DATA)], {ALIAS: DATA})
        other = ["engine/fledge/probe_test.fdg", "engine/fledge/test_process_earth.fdg",
                 "engine/fledge/exports/apps.fdg", "engine/fledge/generated/code.c"]
        entries = [(ALIAS, DATA)] + [(name, DATA) for name in other]
        self.assertEqual(self.check(entries, {ALIAS: DATA}), {})

    def test_links_never_escape_or_follow_unknown_entries(self):
        for target in ("", "private-name", "../../../private-name", "/private-name",
                       "C:/private-name", "..\\private-name", "private-name/../move.fdg"):
            self.rejected([(ALIAS, target)], {ALIAS: DATA})
        self.rejected([(ALIAS, DATA), ("other", "../private-name")], {ALIAS: DATA})
        self.rejected([(ALIAS, DATA), ("engine/fledge/game", "move.fdg")], {ALIAS: DATA})
        self.rejected([(ALIAS, "move.fdg")], {ALIAS: DATA})
        self.rejected([(ALIAS, "../private-name"), ("engine/private-name", "fledge/move.fdg")], {ALIAS: DATA})
        for kind in (tarfile.DIRTYPE, tarfile.LNKTYPE, tarfile.FIFOTYPE, tarfile.CHRTYPE):
            self.rejected([(ALIAS, (kind, "private-name"))], {ALIAS: DATA})

    def test_duplicate_and_ambiguous_names(self):
        for name in (ALIAS, ALIAS.upper(), "engine/fledge/./move.fdg", "engine/fledge//move.fdg",
                     "engine/fledge/private-name/../move.fdg", "../private-name", "engine/fledge"):
            self.rejected([(ALIAS, DATA), (name, DATA)], {ALIAS: DATA})
        self.rejected([(ALIAS, "../compute/shaders/move.fdg"), (BODY, DATA), (BODY, DATA)], {ALIAS: DATA})
        self.rejected([(ALIAS, DATA), ("engine/fledge/game", "../private-name"),
                       ("engine/fledge/game/sub.fdg", DATA)], {ALIAS: DATA})

    def test_bad_manifest_or_closed_archive_has_no_path_diagnostics(self):
        with snapshot([(ALIAS, DATA)]) as archive:
            for doc in (None, {}, {"inputs": []}, {"inputs": {}}, {"inputs": {ALIAS: "private-name"}}):
                with self.assertRaises(SourceError):
                    replacements(archive, doc)
        with self.assertRaises(SourceError):
            replacements(archive, manifest({ALIAS: DATA}))


if __name__ == "__main__":
    unittest.main()
