#!/usr/bin/env python3
"""Switch the address of the engine repository after it is renamed on GitHub.

    python3 tools/rename/repo_address.py chromealex/NEW-NAME            rewrite the tracked files
    python3 tools/rename/repo_address.py chromealex/NEW-NAME --dry-run  only list them

Run it once, after the rename and before the release commit. docs/nemi-migration.md has the whole order and
what stops working. Records of finished work keep the old address: GitHub redirects its links. The package
catalog and the SDK repositories (AIVERSE-PACKAGES, AIVERSE-SDK-*) are other repositories and are not touched.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OLD = re.compile(r'(?<![\w-])chromealex/AIVERSE(?![\w-])')
SKIP = re.compile(
    r'^(docs/(evidence|agent-handoffs|handoffs|handoff|devlog|branding|features|qa|terrain)/|docs/nereid/(stage-|HANDOFF)'
    r'|docs/.*(handoff|stage-\d+)[^/]*\.md$|docs/(aiverse|nemi)-migration\.md$|tools/rename/'
    r'|demos/museum/'                       # links to the runs that built the published museum
    r'|tests/project_migrate_test\.cpp$|tests/site_web_demos\.py$)')   # check the old address on purpose


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('repository', help='owner/name after the rename')
    ap.add_argument('--dry-run', action='store_true')
    args = ap.parse_args()
    if not re.fullmatch(r'[\w-]+/[\w.-]+', args.repository) or args.repository.endswith('.git'):
        sys.exit('expected owner/name')
    names = subprocess.run(['git', 'ls-files', '-z'], cwd=ROOT, check=True, capture_output=True).stdout.decode().split('\0')
    changed = 0
    for name in filter(None, names):
        path = ROOT / name
        if SKIP.match(name) or path.is_symlink() or not path.is_file():
            continue
        try:
            text = path.read_bytes().decode('utf-8')    # bytes: line endings stay as they are
        except UnicodeDecodeError:
            continue
        text, count = OLD.subn(lambda _: args.repository, text)
        if count:
            changed += 1
            print(f'{count:4} {name}')
            if not args.dry_run:
                path.write_bytes(text.encode('utf-8'))
    print(f'{changed} files' + (' would change' if args.dry_run else ' changed'))
    if changed and not args.dry_run:
        print('Next: python3 tools/skills/catalog.py generate; python3 tools/site/build.py feed; commit')


if __name__ == '__main__':
    main()
