#!/usr/bin/env python3
"""Build a bounded LPIMG1 Texture proposal from local PNG/JPEG files.
The resulting bytes are the payload, not a file path for the device.
"""
import argparse
import base64
import hashlib
import json
import pathlib
import re
import struct
import sys

MAX_BYTES=8*1024*1024
OUTPUTS={"color","normal","metallicRoughness","ao","emissive"}

def identity(s):
    if not isinstance(s,str) or not re.fullmatch(r"[1-9][0-9]{0,19}",s) or int(s)>2**64-3:
        raise ValueError("invalid publication/version identity")
    return s

def packet(publication, version, maps):
    identity(publication)
    identity(version)
    if not 1<=len(maps)<=5 or not set(maps)<=OUTPUTS:
        raise ValueError("invalid map set")
    chunks=[]
    manifest=[]
    total=0
    for output,raw in sorted(maps.items()):
        if not isinstance(raw,bytes) or len(raw)<8 or len(raw)>MAX_BYTES-total:
            raise ValueError("invalid encoded size")
        png=raw.startswith(b"\x89PNG\r\n\x1a\n")
        jpeg=raw.startswith(b"\xff\xd8")
        if not png and not (jpeg and output in ("color","emissive")):
            raise ValueError("expected PNG (or JPEG for color/emissive)")
        total+=len(raw)
        chunks.append(raw)
        manifest.append({"output":output,"bytes":len(raw)})
    header=json.dumps({"publication":publication,"version":version,"maps":manifest},
                      separators=(",",":"),ensure_ascii=True).encode("ascii")
    if len(header)>4096:
        raise ValueError("header exceeds limit")
    return b"LPIMG1\n"+struct.pack("<I",len(header))+header+b"".join(chunks)

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--publication",required=True)
    parser.add_argument("--version",required=True)
    parser.add_argument("--map",action="append",required=True,metavar="OUTPUT=FILE")
    parser.add_argument("--out",required=True,type=pathlib.Path)
    parser.add_argument("--base64",action="store_true",help="Write outer MCP payload_base64 text instead of packet bytes")
    args=parser.parse_args()
    maps={}
    try:
        remaining=MAX_BYTES
        for spec in args.map:
            output,sep,name=spec.partition("=")
            if not sep or output not in OUTPUTS or output in maps:
                raise ValueError("invalid or duplicate output")
            with pathlib.Path(name).open("rb") as f:
                raw=f.read(remaining+1)
            if len(raw)>remaining:
                raise ValueError("encoded budget exceeded")
            remaining-=len(raw)
            maps[output]=raw
        data=packet(args.publication,args.version,maps)
        with args.out.open("xb") as f:
            f.write(base64.b64encode(data) if args.base64 else data)
        print(json.dumps({"bytes":len(data),"sha256":hashlib.sha256(data).hexdigest(),
                          "kind":"Texture","format":"LPIMG1"}))
    except (OSError,ValueError) as e:
        print(str(e),file=sys.stderr)
        return 2
    return 0
if __name__=="__main__":
    sys.exit(main())
