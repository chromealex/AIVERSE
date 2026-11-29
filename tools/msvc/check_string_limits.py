#!/usr/bin/env python3
"""MSVC string literal size guard (CTest msvc_string_limits).

MSVC rejects a single string literal piece longer than 16380 bytes (documented limit; MSVC 14.44 fails
a raw string piece at 16385) with C2026 "string too big". Long shaders
are written as several adjacent raw string pieces joined by `)" R"(` at a line boundary; this check fails
when one piece under engine/, apps/, libraries/ or tools/ grows past the limit, so it is caught on every host.

Usage: check_string_limits.py [REPO_ROOT]"""
import os
import re
import sys

ROOT = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIMIT = 16380
SOURCES = (".h", ".hpp", ".inl", ".inc", ".c", ".cc", ".cpp", ".m", ".mm")
# Comment, char literal, raw string (group 1 = prefix, 2 = delimiter), or plain string (group 3 = body).
TOKEN = re.compile(rb'//[^\n]*|/\*.*?\*/|(?<![\w\'])\'(?:\\.|[^\'\\\n])*\'|'
                   rb'((?<!\w)(?:u8|u|U|L)?R)"([^()\\\s]{0,16})\(|"((?:\\.|[^"\\])*)"', re.S)
ESCAPE = re.compile(rb'\\(?:x[0-9a-fA-F]+|[0-7]{1,3}|u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}|.)', re.S)


def oversized(src):
    """Yield (line, bytes) for each string literal piece longer than LIMIT."""
    pos = 0
    while True:
        m = TOKEN.search(src, pos)
        if not m:
            return
        if m.group(1):
            close = src.find(b")" + m.group(2) + b'"', m.end())
            if close < 0:  # unterminated raw string: the rest of the file is the piece
                if len(src) - m.end() > LIMIT:
                    yield src.count(b"\n", 0, m.start()) + 1, len(src) - m.end()
                return
            size, pos = close - m.end(), close + len(m.group(2)) + 2
        elif m.group(3) is not None:
            body = m.group(3).replace(b"\\\r\n", b"").replace(b"\\\n", b"")
            size, pos = len(ESCAPE.sub(b"x", body)), m.end()
        else:
            pos = m.end()
            continue
        if size > LIMIT:
            yield src.count(b"\n", 0, m.start()) + 1, size


def self_test():
    piece = b"x" * (LIMIT + 1)
    src = (b'// "' + piece + b'"\nint n = 1\'000; char q = \'"\';\nauto a = R"(' + piece + b')";\n'
           b'auto b = R"(' + b"y" * LIMIT + b')" R"x(' + b"y" * LIMIT + b')x" "' + b"\\n" * (LIMIT + 1) + b'";\n')
    found = list(oversized(src))
    assert found == [(3, LIMIT + 1), (4, LIMIT + 1)], found
    found = list(oversized(b'auto c = R"(ok)";\nauto d = R"x(' + piece))  # unterminated: must stop
    assert found == [(2, LIMIT + 1)], found
    assert list(oversized(b'auto e = R"x(short')) == []


self_test()
errors = []
for top in ("engine", "apps", "libraries", "tools"):
    for base, dirs, files in os.walk(os.path.join(ROOT, top)):
        dirs[:] = [d for d in dirs if d not in ("third_party", "node_modules")]
        for name in files:
            if name.endswith(SOURCES):
                path = os.path.join(base, name)
                with open(path, "rb") as f:
                    # The compiler sees CRLF as one newline, so a CRLF checkout counts like LF.
                    for line, size in oversized(f.read().replace(b"\r\n", b"\n")):
                        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
                        errors.append(f'{rel}:{line}: string literal piece is {size} bytes, MSVC limit {LIMIT}: '
                                      f'split it with )" R"( at a line boundary')
for e in errors:
    print("FAIL:", e)
print(f"msvc string limits: {len(errors)} oversized pieces")
sys.exit(1 if errors else 0)
