"""Verify headless kit sources against a Git tar before writing the release ZIP."""
from __future__ import annotations

import hashlib
import re
import tarfile
import unicodedata


class SourceError(ValueError):
    """Fixed diagnostics only. Archive names and link targets may be private."""


def _key(name):
    return unicodedata.normalize("NFC", name.casefold())


def _parts(name):
    if not isinstance(name, str) or not name or not name.isprintable() or "\\" in name or ":" in name:
        raise SourceError("invalid source path")
    parts = name.split("/")
    if any(not p or p.endswith((" ", ".")) for p in parts if p not in (".", "..")):
        raise SourceError("invalid source path")
    return parts


def _index(archive):
    members, names, parents = {}, set(), set()
    for entry in archive.getmembers():
        name = entry.name
        parts = _parts(name)
        if "." in parts or ".." in parts or _key(name) in names:
            raise SourceError("ambiguous source path")
        if entry.type not in (tarfile.REGTYPE, tarfile.AREGTYPE, tarfile.DIRTYPE, tarfile.SYMTYPE) or entry.issparse():
            raise SourceError("unsupported source member")
        names.add(_key(name))
        members[name] = entry
        for i in range(1, len(parts)):
            parents.add("/".join(parts[:i]))
    directories = parents | {name for name, entry in members.items() if entry.isdir()}
    folded = {_key(name) for name in directories}
    if any(not entry.isdir() and _key(name) in folded for name, entry in members.items()):
        raise SourceError("source member shadows a directory")
    return members, directories


def _resolve(name, members, directories, exclude):
    seen = set()
    while True:
        if name in seen:
            raise SourceError("cyclic source link")
        seen.add(name)
        entry = members.get(name)
        if entry is None or entry.isdir() or name.startswith(exclude):
            raise SourceError("missing source file")
        if not entry.issym():
            return entry
        # Resolve against the link's own parent. Never let extractfile
        # follow a link, including links inside an intermediate directory.
        base = name.split("/")[:-1]
        for part in _parts(entry.linkname):
            if base and "/".join(base) not in directories:
                raise SourceError("invalid source link parent")
            if part == "..":
                if not base:
                    raise SourceError("source link escapes archive")
                base.pop()
            elif part != ".":
                base.append(part)
        name = "/".join(base)


def _discovered(name):
    # Same discovery rules as tools/fledge/headless_kit.py metadata().
    if not name.startswith("engine/fledge/"):
        return False
    tail = name[len("engine/fledge/"):]
    if "/" in tail:
        return tail.startswith("game/")
    return tail.endswith(".c") or (tail.endswith(".fdg") and not tail.endswith("_test.fdg")
                                   and not tail.startswith("test_process_"))


def _matching(name, raw, expected):
    if hashlib.sha256(raw).hexdigest() == expected:
        return raw
    # Git checkout settings may change line endings. Fledge modules have
    # an explicit LF contract. Never approximate a binary input or its hash.
    if not name.endswith(".fdg") and b"\x00" not in raw and b"\n" in raw:
        try:
            raw.decode("utf-8")
        except UnicodeDecodeError:
            raise SourceError("source digest mismatch") from None
        lf = raw.replace(b"\r\n", b"\n")
        if b"\r" not in lf and all(c >= 32 or c in b"\n\t\f" for c in lf):
            for candidate in (lf, lf.replace(b"\n", b"\r\n")):
                if hashlib.sha256(candidate).hexdigest() == expected:
                    return candidate
    raise SourceError("source digest mismatch")


def replacements(archive: tarfile.TarFile, manifest: dict, exclude: tuple[str, ...] = ()) -> dict[str, bytes]:
    """Return repository-relative regular-file overrides for verified kit inputs.

    The caller verifies the kit itself. Read only the seekable git archive,
    without unpacking it, consulting the worktree or executing its contents.
    """
    inputs = manifest.get("inputs") if isinstance(manifest, dict) else None
    if not isinstance(inputs, dict) or not inputs:
        raise SourceError("missing source manifest inputs")
    try:
        members, directories = _index(archive)
        for name, entry in members.items():
            if name.startswith(exclude) or entry.isdir():
                continue
            if name == "engine/fledge/game" or (_discovered(name) and name not in inputs):
                raise SourceError("unlisted headless source")
            # The ZIP also preserves links unrelated to the kit. Do not let
            # those escape the source tree or shadow materialized inputs.
            if entry.issym() and name not in inputs:
                _resolve(name, members, directories, exclude)
        overrides = {}
        for name, expected in inputs.items():
            if not isinstance(name, str) or not isinstance(expected, str) or not re.fullmatch("[0-9a-f]{64}", expected):
                raise SourceError("invalid source manifest input")
            entry = _resolve(name, members, directories, exclude)
            with archive.extractfile(entry) as stream:
                raw = stream.read()
            if len(raw) != entry.size:
                raise SourceError("incomplete source member")
            content = _matching(name, raw, expected)
            if name != entry.name or content != raw:
                overrides[name] = content
        return overrides
    except SourceError:
        raise
    except (OSError, EOFError, ValueError, tarfile.TarError):
        raise SourceError("cannot read source archive") from None
