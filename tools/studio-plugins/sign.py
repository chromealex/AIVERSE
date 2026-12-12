"""Signs the Studio plugin catalog (publisher side). See manager.py for what Studio checks.

  python3 tools/studio-plugins/sign.py keygen KEY_FILE        new private key (base64, owner-only file); prints the public key
  python3 tools/studio-plugins/sign.py public KEY_FILE        prints the public key of a private key
  python3 tools/studio-plugins/sign.py builds INDEX AUTHOR    signs every build of AUTHOR's plugins (repository owner) in INDEX
  python3 tools/studio-plugins/sign.py index INDEX            writes INDEX.sig, the signature of the exact INDEX bytes

The private key comes from KEY_FILE for keygen/public and from the AIVERSE_SIGNING_KEY environment variable (base64,
for a CI secret) or --key KEY_FILE for builds/index. Sign builds first, then the index, because signing builds changes
the index. Put public keys in verified-authors.json: an author's under its "keys", the catalog's under "catalogKeys".
Never commit a private key.
"""
import argparse
import base64
import json
import os
from pathlib import Path
import sys

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "pkg"))
import aiverse_signing as signing  # noqa: E402
import manager  # noqa: E402


def read_key(path):
    seed = signing.unb64(Path(path).read_text().strip(), 32)
    if seed is None:
        raise SystemExit("Not a private key file")
    return seed


def key_from(args):
    if args.key:
        return read_key(args.key)
    seed = signing.unb64(os.environ.get("AIVERSE_SIGNING_KEY", ""), 32)
    if seed is None:
        raise SystemExit("Set AIVERSE_SIGNING_KEY or pass --key KEY_FILE")
    return seed


def keygen(path):
    path = Path(path)
    if path.exists():
        raise SystemExit("Refusing to overwrite an existing key file")
    seed = os.urandom(32)
    fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
    with os.fdopen(fd, "w") as f:
        f.write(base64.b64encode(seed).decode() + "\n")
    return signing.b64(signing.public_key(seed))


def sign_builds(index_path, author, seed):
    path = Path(index_path)
    index = json.loads(path.read_bytes())
    count = 0
    for entry in index.get("plugins") or []:
        if not isinstance(entry, dict) or manager.github_owner(entry.get("repository")) != author.lower():
            continue
        for build in entry.get("builds") or []:
            if not isinstance(build, dict) or not isinstance(build.get("size"), int):
                continue
            message = signing.build_message(entry["id"], build["version"], build["target"], build["sha256"], build["size"])
            build["signature"] = signing.b64(signing.sign(seed, message))
            count += 1
    path.write_text(json.dumps(index, indent=2, ensure_ascii=False) + "\n")
    return count


def sign_index(index_path, seed):
    path = Path(index_path)
    signature = signing.b64(signing.sign(seed, path.read_bytes()))
    Path(str(path) + ".sig").write_text(signature + "\n")
    return signature


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("keygen", "public", "builds", "index"))
    parser.add_argument("path")
    parser.add_argument("author", nargs="?")
    parser.add_argument("--key")
    args = parser.parse_args(argv)
    if args.command == "keygen":
        print(keygen(args.path))
    elif args.command == "public":
        print(signing.b64(signing.public_key(read_key(args.path))))
    elif args.command == "builds":
        if not args.author:
            raise SystemExit("builds needs the author's GitHub account")
        print(sign_builds(args.path, args.author, key_from(args)), "builds signed")
    else:
        sign_index(args.path, key_from(args))
        print("signed", Path(args.path).name)


if __name__ == "__main__":
    main()
