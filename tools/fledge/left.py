#!/usr/bin/env python3
"""What C++ of a folder has no line in a "Ready, waits for its callers" list yet: `tools/fledge/left.py FOLDER...`.

Lines of each file; a star after the name means that it already calls Fledge (its rules may be done, its states, saves and readers not).
"""
import collections
import glob
import os
import re
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
ready = set()
for page in glob.glob('docs/fledge/*.md'):
    ready |= set(re.findall(r'^- `([^`]+)`:', open(page, encoding='utf-8').read(), re.M))
for folder in sys.argv[1:] or ['engine/mechanics', 'engine/physis', 'engine/toolkit', 'libraries/include/nemilib']:
    found = collections.defaultdict(list)
    for path in sorted(glob.glob(folder.rstrip('/') + '/**/*.*', recursive=True)):
        if not path.endswith(('.h', '.cpp', '.mm')) or '/fledge/' in path or path in ready:
            continue
        text = open(path, encoding='utf-8', errors='replace').read()
        calls = 'nemi_fdg' in text or re.search(r'#include "[^"]*fledge/', text)
        found[os.path.dirname(path)].append((os.path.basename(path) + ('*' if calls else ''), text.count('\n')))
    for where, files in found.items():
        print(f'{where}: {len(files)} files, {sum(n for _, n in files)} lines')
        print('   ' + ' '.join(f'{name}:{n}' for name, n in files))
