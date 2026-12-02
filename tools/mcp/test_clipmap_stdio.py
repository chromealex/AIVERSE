"""Round-trip WorldScene clipmap topology through the native editor operations."""
from pathlib import Path
import shutil
import sys
import tempfile

from workspace_stdio import root, run


def main(binary):
    get = 'terraweave_clipmap_get'
    edit = 'terraweave_clipmap_set'
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp) / 'test-game'
        shutil.copytree(root / 'tests/checksums/games/triggerlab', project)
        initial, changed, bad, unchanged, _, undone, _, redone, _ = run(binary, project, [
            (get, {}), (edit, dict(mode='preferClipmap', levels=3, quarterCells=8, baseSpacingCm=25)),
            (edit, dict(quarterCells=5)), (get, {}), ('undo', {}), (get, {}),
            ('redo', {}), (get, {}), ('map_save', {}),
        ])
        assert not initial['authored'] and initial['mode'] == 'disabled', initial
        assert changed['authored'] and changed['mode'] == 'preferClipmap' and changed['levels'] == 3
        assert changed['baseSpacingCm'] == 25 and changed['quarterCells'] == 8
        assert ('failure' in bad or 'error' in bad) and changed == unchanged
        assert undone == initial and redone == changed
        loaded, wrong_map, preserved, cleared, _ = run(binary, project, [
            (get, {}), (edit, dict(expectedMap='another.json', clear=True)), (get, {}),
            (edit, dict(expectedMap=initial['map'], clear=True)), ('map_save', {}),
        ])
        assert loaded == changed and preserved == changed and ('failure' in wrong_map or 'error' in wrong_map)
        assert cleared == initial and run(binary, project, [(get, {})])[0] == initial
        tuned = run(binary, project, [(edit, dict(levels=2))])[0]
        assert tuned["levels"] == 2 and tuned["mode"] == "disabled"
    print('PASS: native clipmap MCP, validation, undo/redo, save, reopen, stale map and removal')


if __name__ == '__main__':
    main(sys.argv[1])
