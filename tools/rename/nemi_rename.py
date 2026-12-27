#!/usr/bin/env python3
"""Rename the engine AIVERSE -> Nemi in the source tree (6.0.0).

    python3 tools/rename/nemi_rename.py            apply to the tracked files of this repository
    python3 tools/rename/nemi_rename.py --check    list old names that are not on the keep list; exit 1 if any

The rename is a pure function of the tree. docs/nemi-migration.md says how to move a branch with the old names
onto 6.0.0. The script refuses to run over a tree that has the hand-written follow-up (readers of old projects
and user folders), because it would rename the old names they look for.
The keep list holds what must stay readable for projects, saves, packages and services made before 6.0
(docs/nemi-migration.md). History is not rewritten.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

# Records of finished work, published release data and the files that describe this rename.
HISTORY = re.compile(
    r'^(docs/(evidence|agent-handoffs|handoffs|handoff|devlog|branding)/'
    r'|docs/(aiverse|nemi)-migration\.md$|docs/.*handoff[^/]*\.md$|tools/rename/'
    # the published brand pack and demo pages built before the rename carry the old name
    r'|tests/site_brandbook\.py$|tests/site_web_demos\.py$|tools/site/web_demos\.py$)')
# Asset bytes and vendored brand art: the old name inside is a generator note or a drawn wordmark.
ASSETS = re.compile(r'(^museum/|^site/brand/|\.(gltf|glb|svg|onnx|pdf|zip|ttf|woff2?|png|jpe?g|webp|ico|bin|wasm)$)', re.I)
# Follow-up code that looks for the old names on purpose: only --check may meet these files after the rename.
FOLLOW_UP = 'docs/nemi-migration.md'
LEGACY_LINE = re.compile(r'(?i)[."]nemi\b.*aiverse|\(\?:Nemi\|AIVERSE|"Nemi"[^\n]*"AIVERSE"')
LEGACY_READERS = {
    'engine/core/UserData.h', 'apps/editor/core/FileAssoc.cpp', 'apps/editor/core/NativeBuildOps.cpp',
    'apps/editor/core/ProjectFile.cpp', 'apps/editor/core/ProjectFile.h', 'apps/editor/core/Projects.cpp',
    'apps/studio-native/mac/StudioInfo.plist.in', 'tests/project_migrate_test.cpp', 'tests/release_index.py',
    'tools/agent_bridge/start-bridge.command', 'tools/agent_bridge/start-bridge.cmd',
    'libraries/modeling/AssetPack.cpp', 'tools/cloudbuild/cloud_build.py', 'tools/migrate/ProjectMigrate.cpp',
    'tools/migrate/ProjectMigrate.h',
    'tools/nemibuild/Toolchains.cpp', 'tools/nemibuild/main.cpp', 'tools/perf/android-bench.sh',
    'tools/site/build.py',   # brand files answer at the addresses published before 6.0
    'tools/release/publish_builds.py', 'tools/release/test_release.py',
}
MANIFEST = re.compile(r'^docs/features/')   # file names are published roadmap ids
FONT = re.compile(r'^(tools/branding/font/)')

# Text that keeps the old name. Order does not matter: every match is protected before renaming.
KEEP = [
    # published addresses, accounts, repositories, npm package, runner label, repository variables
    r'(?:chromealex|VirtualMaestro|\{CATALOG_REPO_OWNER\})/AIVERSE(?:-[A-Za-z]+)*',
    r'(?:chromealex|VirtualMaestro|\{CATALOG_REPO_OWNER\})/aiverse(?:-[a-z]+)*',
    r'chromealex\.github\.io/AIVERSE(?:-[A-Z]+)*',
    r'\bAIVERSE-PACKAGES\b', r'\bAIVERSE-SDK-\w+', r'\bAIVERSE-(?:Vision|Simulation)-SDK\b', r'\baiverse-packages\b(?!/)',
    r'aiverseengine', r'\baiverse-play\b(?!-)', r'\baiverse-mac\b', r'\bvars\.AIVERSE_\w+',
    r'\bAIVERSE-(?:(?:EN|RU)\.pdf|\{\{)', r'\bAIVERSE\.zip',
    # progress of players of artifact games
    r'Item\("aiverse\."(?= \+ key)',
    # a published web demo, named with its checksum in site/manifest.json
    r'"aiverse\.js"(?=: "[0-9a-f]{64}")',
    # shared build disk of the maintainers' machines
    r'\bAIVERSE-builds\b', r'\.config/aiverse\b', r'\baiverse/build-volume\b',
    # releases before 6.0 carried the old name
    r'\bAIVERSE(?= [1-5](?:\.\d+|\.x|\b))',
    r'\bAIVERSE-(?=\d+\.\d+\.\d+-)',
    # application and module ids of existing games: storage on the player's device is keyed by them
    r'\bcom\.aiverse\.(?!platform\b|plugins?\b|editor\b|studio\b|project\b|")[A-Za-z_]\w*(?:\.\w+)*', r'"com\.aiverse\."',
    r'\borg\.aiverse\.(?!render\b)[\w.-]+',
    # stored and transmitted identifiers: save components, asset formats, hash domains
    r'(?<![\w.])aiverse\.(?:actor|ai|building|category|data|destruction|ecs|evolve|face|id|import|landmarks|lock|mechanics|metal|'
    r'motion|native|package|physics|playtest|plugin|plugins|projectile|push|reel|scene|site|spectrafx|splat|streamed-world|'
    r'studio|tag|test|trace|transparency|twin|universal_ai|vehicles|video|vt|warcraft3|waves|world|world_processes|xr)\b(?:[.\w-]*)',
    r'(?<![\w/-])aiverse-(?:ar-recording|backup|build-1|cache|capture|character|clips|collab|collab-journal|commit-sha256-v1|crash|'
    r'feedback|game-mod-1|grant|humanoid-v1|lift-collision-layout|lift-motion-layout|lightbake-1|markup-repro|material-showcase-v1|'
    r'medical-1|meta-update|mod-1|modset-1|museum-v1|pack-toc-nonce-v1|package|panel-1|physis-admin-v1|place-gate-v1|'
    r'plugin-(?:command|error|init|op|props|ready|reply|rpc|scripts|theme)|protect-(?:activation|(?:grant|kcv|layout|mask|toc)-v1)|'
    r'protected-keys|raw|root-motion-v1|save|secret-zone-(?:salt-)?v1|shatter-street-v1|slots|streamed-world|studio-1|'
    r'studio-plugin-1|studio-preview-1|telemetry|tmp|voice|write-lock)(?![\w]|-[a-z])',
    r'\becs\.persistent\.aiverse\.\w+',
    r'\baiverse\\\.plugin\b',
    r'\baiverse-(?:asset|type|panel):',
    r'\baiverse:(?=wind-|ground-)',
    # glTF extras and other JSON keys
    r'\baiverse(?:Macro|MacroParticleMix|Lods|Subsurface|SurfaceProxy|ShadowDiffusion|ThinTransmission|Blend|Eye|Relay|Grant|'
    r'GrantError)\b',
    # header of the telemetry server, signed text of the agent bridge
    r'X-Aiverse-Telemetry-Key', r'\bAIVERSE-BRIDGE-PROPOSAL-1\b',
    r'\bAIVERSE-WGSL\b',
    # entry points of installed Studio plugins
    r'\baiverse(?:StudioV1|StudioPluginV1|MedicalV1|BindV1)\b', r'\baiverse_native_module_abi_v1\b',
    # font family stored inside the font files: 6.0.0 has renamed files (tools/branding/font), a branch keeps the old ones
    # until it merges 6.0.0
    r"(?<=glob\(')aiverse_\*\.\*",
    r'\baiverse_(?:core|cyr|digits|full|lat|mono)(?!\w)(?:-[a-z-]+)?', r'\bAIVERSE (?:Display|Mono)\b',
]

RULES = [
    (re.compile(r'\b([Aa])n(\s+[`*"\']?)(?=(?:AIVERSE|Aiverse|aiverse)\b)'), r'\1\2'),
    # reverse domain of nemi.software
    (re.compile(r'(?<![A-Za-z0-9])(?:com|org)([./_\\])aiverse(?![A-Za-z0-9])'), r'software\1nemi'),
    (re.compile(r'\bproject(\\?)\(AIVERSE\b'), r'project\1(NEMI'),
    (re.compile(r'AIVERSE(?=\.(?:xcodeproj|xcworkspace|play|game|errors|opened|wasm|args)\b)'), 'NEMI'),
    (re.compile(r'((?:const|let|var|window\.|globalThis\.|self\.)\s*)AIVERSE\b'), r'\1NEMI'),
    (re.compile(r'AIVERSE(?=_|::|[A-Z0-9])'), 'NEMI'),
    (re.compile(r'AIVERSE|AIVerse|Aiverse'), 'Nemi'),
    (re.compile(r'aiverse'), 'nemi'),
]
OLD = re.compile(r'aiverse', re.I)
MARK = '\ue000%d\ue001'
MARKED = re.compile('\ue000(\\d+)\ue001')


def tracked() -> list[str]:
    out = subprocess.run(['git', 'ls-files', '-z'], cwd=ROOT, check=True, capture_output=True).stdout.decode()
    return [p for p in out.split('\0') if p]


def keep_pattern(files: list[str]) -> re.Pattern:
    # Links to records and art that keep their file names.
    skills = {f.split('/')[2] for f in files if f.startswith('skills/') and f.count('/') > 2}
    names = {part for f in files if HISTORY.match(f) or ASSETS.search(f) or FONT.match(f) or MANIFEST.match(f)
             if not f.endswith('.ico')
             for part in (f.split('/') if HISTORY.match(f) or FONT.match(f) else [f.split('/')[-1]]) if OLD.search(part) and len(part) > 8}
    names |= {n.rsplit('.', 1)[0] for n in names if n.startswith('aiverse') and n.endswith(('.json', '.md'))}
    names -= skills
    literal = [r'(?:(?<![\w-])|(?<=\baccept-))' + re.escape(n) + r'(?![\w-])' for n in sorted(names, key=len, reverse=True) if n not in ('aiverselib',)]
    # A skill id wins over a stored identifier of the same spelling, except in its own syntax (aiverse-collab:1:...).
    current = sorted({s.replace('nemi-', 'aiverse-', 1) for s in skills})
    skill = r'(?!(?<![\w-])(?:' + '|'.join(map(re.escape, current)) + r')(?![\w-]|:\d))'
    return re.compile(skill + '(?:' + '|'.join(f'(?:{p})' for p in KEEP + literal) + ')')


def convert(text: str, keep: re.Pattern) -> str:
    # No rule crosses a line, and most lines do not hold the name at all.
    return '\n'.join(convert_line(line, keep) if OLD.search(line) else line for line in text.split('\n'))


def convert_line(text: str, keep: re.Pattern) -> str:
    kept: list[str] = []

    def hide(m: re.Match) -> str:
        kept.append(m.group())
        return MARK % (len(kept) - 1)

    if len(text) > 4000:   # packed data: look only around the name
        out, last = [], 0
        spans: list[list[int]] = []
        for m in OLD.finditer(text):
            lo, hi = max(0, m.start() - 200), min(len(text), m.end() + 200)
            if spans and lo <= spans[-1][1]:
                spans[-1][1] = hi
            else:
                spans.append([lo, hi])
        if sum(hi - lo for lo, hi in spans) < len(text) // 2:
            for lo, hi in spans:
                out += [text[last:lo], convert_line(text[lo:hi], keep)]
                last = hi
            return ''.join(out) + text[last:]
    text = keep.sub(hide, text)
    for rule, repl in RULES:
        text = rule.sub(repl, text)
    return MARKED.sub(lambda m: kept[int(m.group(1))], text)


def convert_path(path: str) -> str:
    if HISTORY.match(path) or FONT.match(path) or path.startswith(('museum/', 'site/brand/')):
        return path
    head, _, name = path.rpartition('/')
    if name == 'aiverse.package.json' or MANIFEST.match(path) or ASSETS.search(path) and not name.endswith('.ico'):
        return (convert_path(head) + '/' if head else '') + name
    path = path.replace('com/aiverse/', 'software/nemi/').replace('org/aiverse/', 'software/nemi/')
    return path.replace('AIVERSE', 'Nemi').replace('Aiverse', 'Nemi').replace('aiverse', 'nemi')


def read(path: Path) -> tuple[bytes, str] | None:
    if path.is_symlink() or not path.is_file():
        return None
    raw = path.read_bytes()
    if b'\0' in raw[:8000]:
        return None
    try:
        return raw, raw.decode('utf-8')
    except UnicodeDecodeError:
        return None


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    files = tracked()
    if not a.check and FOLLOW_UP in files:
        ap.error(f'{FOLLOW_UP} exists: the tree is already renamed; it says how to move a branch that is not')
    keep = keep_pattern(files)
    left = changed = 0
    digests: dict[str, tuple[bytes, bytes]] = {}
    for f in files:
        if HISTORY.match(f) or ASSETS.search(f) or FONT.match(f):
            continue
        got = read(ROOT / f)
        if a.check:
            if convert_path(f) != f:
                print(f'{f}: file name'); left += 1
            if got and f not in LEGACY_READERS:
                for n, line in enumerate(got[1].split('\n'), 1):
                    if OLD.search(line) and not LEGACY_LINE.search(line) and convert(line, keep) != line:
                        print(f'{f}:{n}: {line.strip()[:160]}'); left += 1
            continue
        if not got or not OLD.search(got[1]):
            continue
        new = convert(got[1], keep).encode()
        if new != got[0]:
            digests[hashlib.sha256(got[0]).hexdigest()] = (got[0], new)
            (ROOT / f).write_bytes(new)
            changed += 1
    if a.check:
        print(f'{left} old names left')
        return 1 if left else 0
    moved = 0
    # Published devlog entries link to files of the repository: only those paths follow the rename.
    paths = {f: convert_path(f) for f in files if convert_path(f) != f}
    link = re.compile('|'.join(re.escape(p) for p in sorted(paths, key=len, reverse=True)) or r'(?!)')
    for f in files:
        if f.startswith('docs/devlog/') and (got := read(ROOT / f)) and OLD.search(got[1]):
            new = link.sub(lambda m: paths[m.group()], got[1]).encode()
            if new != got[0]:
                (ROOT / f).write_bytes(new)
                changed += 1
    for f in files:
        to = convert_path(f)
        if to != f:
            (ROOT / to).parent.mkdir(parents=True, exist_ok=True)
            os.rename(ROOT / f, ROOT / to)
            moved += 1
            parent = (ROOT / f).parent
            while parent != ROOT and not any(parent.iterdir()):
                parent.rmdir(); parent = parent.parent
    refresh_digests(digests)
    # The catalog is sorted by skill id.
    subprocess.run([sys.executable, str(ROOT / 'tools/skills/catalog.py'), 'generate'], cwd=ROOT, check=True)
    print(f'{changed} files changed, {moved} renamed')
    return 0


def refresh_digests(first: dict[str, tuple[bytes, bytes]]) -> None:
    """Manifests pin some of the renamed text files by SHA-256; follow the new bytes until nothing changes."""
    hexes = re.compile(rb'(?<![0-9a-f])[0-9a-f]{64}(?![0-9a-f])')
    pending = {old: hashlib.sha256(new).hexdigest() for old, (_, new) in first.items()}
    rounds = 0
    names = subprocess.run(['git', 'ls-files', '-z', '-co', '--exclude-standard'], cwd=ROOT, check=True,
                           capture_output=True).stdout.decode().split('\0')
    while pending and rounds < 8:
        rounds += 1
        following: dict[str, str] = {}
        for f in dict.fromkeys(names):
            p = ROOT / f
            if not f or HISTORY.match(f) or p.is_symlink() or not p.is_file():
                continue
            raw = p.read_bytes()
            if b'\0' in raw[:8000]:
                continue
            new = hexes.sub(lambda m: pending.get(m.group().decode(), m.group().decode()).encode(), raw)
            if new != raw:
                following[hashlib.sha256(raw).hexdigest()] = hashlib.sha256(new).hexdigest()
                p.write_bytes(new)
                print(f'digests: {f}')
        pending = following


if __name__ == '__main__':
    sys.exit(main())
