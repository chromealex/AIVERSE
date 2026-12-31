"""Verify lossless Studio packing of every live VIVID glTF view."""
from pathlib import Path
import filecmp
import json
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]/'tools/vivid-creator'))
from pack_studio import LIMIT, partition


def boundaries():
    def model(sizes):
        total = 0
        views = []
        for n in sizes:
            views.append(dict(buffer=0, byteLength=n, byteOffset=total))
            total += n
        return dict(buffers=[dict(uri='head.bin', byteLength=total)], bufferViews=views)

    assert partition(model([4, 4]), 8) == [('head.bin', 0, 8)]
    assert partition(model([4, 8, 4]), 8) == [
        ('head.bin', 0, 4), ('head.bin', 4, 12), ('head.bin', 12, 16)]
    invalid = model([4])
    invalid['bufferViews'][0]['buffer'] = 1
    gap = model([4, 4])
    gap['bufferViews'][1]['byteOffset'] = 5
    for doc in (invalid, gap, model([12])):
        try:
            partition(doc, 8)
        except ValueError:
            continue
        raise AssertionError('Expected invalid view rejection')


def verify(source, output):
    old, new = [json.loads((folder/'head.gltf').read_bytes()) for folder in (source, output)]
    original, packed = [doc.pop('buffers') for doc in (old, new)]
    a, b = [doc.pop('bufferViews') for doc in (old, new)]
    assert old == new
    assert all(f.stat().st_size <= LIMIT for f in output.iterdir())
    assert max(x['byteLength'] for x in original) > LIMIT
    assert sum(x['byteLength'] for x in original) == sum(x['byteLength'] for x in packed)
    for f in source.iterdir():
        if f.name != 'head.gltf' and f.name not in {x['uri'] for x in original}:
            assert filecmp.cmp(f, output/f.name, shallow=False)
    for left, right in zip(a, b, strict=True):
        def read(root, items, v):
            item = items[v.pop('buffer')]
            with (root/item['uri']).open('rb') as f:
                f.seek(v.pop('byteOffset', 0))
                block = f.read(v['byteLength'])
            assert len(block) == v['byteLength']
            return block
        assert read(source, original, left) == read(output, packed, right)
        assert left == right
    print('PASS Studio pack', len(a), 'views and', len(old['accessors']), 'accessors',
          'largest resource', max(f.stat().st_size for f in output.iterdir()))


if __name__ == '__main__':
    boundaries()
    verify(*map(Path, sys.argv[1:]))
