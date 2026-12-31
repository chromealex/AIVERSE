"""Package an exported Nobody live directory for StudioFacialGpuPreview."""
import argparse
import json
from pathlib import Path
import shutil
import tempfile

LIMIT = 128 * 1024 * 1024


def partition(doc, limit=LIMIT):
    """Split contiguous VIVID buffers without renumbering glTF views."""
    outputs = []
    views = doc['bufferViews']
    if any(not 0 <= v['buffer'] < len(doc['buffers']) for v in views):
        raise ValueError('Invalid buffer reference')
    by_buffer = [[] for _ in doc['buffers']]
    for view in views:
        by_buffer[view['buffer']].append(view)
    for index, src in enumerate(doc['buffers']):
        name = src['uri']
        if Path(name).name != name or not name.endswith('.bin'):
            raise ValueError('Expected a local VIVID binary')
        ordered = sorted(by_buffer[index],
                         key=lambda v: v.get('byteOffset', 0))
        start = end = 0
        for view in ordered:
            size = view['byteLength']
            if view.get('byteOffset', 0) != end or not 0 < size <= limit:
                raise ValueError('Expected contiguous VIVID views fitting the Studio file limit')
            if end+size-start > limit:
                outputs.append((name, start, end))
                start = end
            view['buffer'] = len(outputs)
            view['byteOffset'] = end-start
            end += size
        if not end or end != src['byteLength']:
            raise ValueError('Buffer length does not match views')
        outputs.append((name, start, end))
    doc['buffers'] = [dict(uri=name if start == 0 else f'{Path(name).stem}-{start}.bin',
                           byteLength=end-start) for name, start, end in outputs]
    return outputs


def pack(source, output):
    if output.exists() or output.is_relative_to(source) or not (source/'appearance.json').is_file():
        raise ValueError('Expected a live portrait and a fresh destination outside it')
    files = list(source.iterdir())
    if any(f.is_symlink() or not f.is_file() for f in files):
        raise ValueError('Expected a flat export without symbolic links')
    doc = json.loads((source/'head.gltf').read_bytes())
    for item in doc['images']+doc['buffers']:
        if source/item['uri'] not in files or Path(item['uri']).name != item['uri']:
            raise ValueError('Expected a local portrait resource')
    for item in doc['buffers']:
        if (source/item['uri']).stat().st_size != item['byteLength']:
            raise ValueError('Truncated or extended buffer')
    spans = partition(doc)
    inputs = {name for name, _, _ in spans}
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as temp:
        dest = Path(temp)/'portrait'
        dest.mkdir()
        for f in files:
            if f.name not in inputs and f.name != 'head.gltf':
                if f.stat().st_size > LIMIT:
                    raise ValueError('Non-geometry resource exceeds Studio file limit')
                shutil.copyfile(f, dest/f.name)
        for item, (name, start, end) in zip(doc['buffers'], spans, strict=True):
            with (source/name).open('rb') as src, (dest/item['uri']).open('xb') as out:
                src.seek(start)
                count = out.write(src.read(end-start))
                if count != end-start:
                    raise ValueError('Incomplete buffer slice')
        (dest/'head.gltf').write_text(json.dumps(doc, separators=(',', ':')))
        dest.rename(output)
    print('Studio buffer sizes', [b['byteLength'] for b in doc['buffers']])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    pack(args.source.resolve(), args.output.resolve())
