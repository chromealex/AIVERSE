#!/usr/bin/env python3
"""Build a LivePatch Model or Sound payload (docs/livepatch.md, Stage 32) for livepatch_propose.

  pack_asset.py model --target model:crate crate.glb          -> LPMDL1 packet
  pack_asset.py sound --target sound:shot shot1.wav shot2.ogg -> LPSND1 packet

Single-file model formats only (glb obj fbx ply stl vox), matching the extension of the authored model source on
the device. Sounds: 1..8 WAV/OGG/MP3/FLAC files, 8 MiB total. The packet carries bytes only, never paths.
Prints {"kind","target","payload_base64"}; --out FILE writes the raw packet instead.
"""
import argparse
import base64
import json
import pathlib
import re
import struct
import sys

MODEL_MAGIC = b"LPMDL1\n"
SOUND_MAGIC = b"LPSND1\n"
MAX_MODEL = 16 * 1024 * 1024 - 8192
MAX_SOUND = 8 * 1024 * 1024
MAX_CLIPS = 8
MODEL_FORMATS = {"glb", "obj", "fbx", "ply", "stl", "vox"}
TARGET = re.compile(r"[A-Za-z0-9_\-][A-Za-z0-9_.:\-]{0,191}")


class PackError(ValueError):
    pass


def frame(magic, header, body):
    h = json.dumps(header, separators=(",", ":")).encode()
    if len(h) > 4096:
        raise PackError("header too large")
    return magic + struct.pack("<I", len(h)) + h + body


def audio_magic(data):
    return data[:4] in (b"RIFF", b"OggS", b"fLaC") or data[:3] == b"ID3" or (
        len(data) >= 2 and data[0] == 0xFF and data[1] & 0xE0 == 0xE0)


def model_packet(target, name, data):
    if not target.startswith("model:") or not TARGET.fullmatch(target) or ".." in target:
        raise PackError("target must be model:TYPE_ID[:INDEX]")
    fmt = pathlib.PurePath(name).suffix.lower().lstrip(".")
    if fmt not in MODEL_FORMATS:
        raise PackError(f"single-file model formats only: {sorted(MODEL_FORMATS)}")
    if len(data) < 12 or len(data) > MAX_MODEL:
        raise PackError("model size")
    if fmt == "glb" and data[:4] != b"glTF":
        raise PackError("not a GLB file")
    return frame(MODEL_MAGIC, {"format": fmt, "bytes": len(data)}, data)


def sound_packet(target, clips):
    if not target.startswith("sound:") or len(target) == 6 or not TARGET.fullmatch(target) or ".." in target:
        raise PackError("target must be sound:NAME")
    if not clips or len(clips) > MAX_CLIPS:
        raise PackError(f"1..{MAX_CLIPS} clips")
    if sum(len(c) for c in clips) > MAX_SOUND:
        raise PackError("sound payload over 8 MiB")
    for c in clips:
        if len(c) < 12 or not audio_magic(c):
            raise PackError("clips must be WAV, OGG, MP3 or FLAC files")
    return frame(SOUND_MAGIC, {"clips": [len(c) for c in clips]}, b"".join(clips))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("kind", choices=["model", "sound"])
    ap.add_argument("--target", required=True)
    ap.add_argument("--out")
    ap.add_argument("files", nargs="+")
    a = ap.parse_args(argv)
    try:
        blobs = [pathlib.Path(f).read_bytes() for f in a.files]
        if a.kind == "model":
            if len(blobs) != 1:
                raise PackError("one model file")
            data = model_packet(a.target, a.files[0], blobs[0])
        else:
            data = sound_packet(a.target, blobs)
    except (PackError, OSError) as e:
        print(f"pack_asset: {e}", file=sys.stderr)
        return 2
    if a.out:
        pathlib.Path(a.out).write_bytes(data)
    else:
        print(json.dumps({"kind": a.kind.capitalize(), "target": a.target,
                          "payload_base64": base64.b64encode(data).decode()}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
