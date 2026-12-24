"""gpu_preference (docs/gpu-choice.md): report and change the GPU a project asks for through the native MCP server."""
from pathlib import Path
import shutil
import sys
import tempfile

from workspace_stdio import root, run


def main(binary):
    with tempfile.TemporaryDirectory() as tmp:
        project = Path(tmp) / 'test-game'
        shutil.copytree(root / 'tests/checksums/games/triggerlab', project)
        initial, one, bad, phone, stale, info = run(binary, project, [
            ('gpu_preference', {}), ('gpu_preference', {'mode': 'low-power', 'platform': 'macos'}),
            ('gpu_preference', {'mode': 'fastest'}), ('gpu_preference', {'mode': 'system', 'platform': 'android'}),
            ('gpu_preference', {'mode': 'system', 'expectedManifest': '{}'}), ('game_info', {}),
        ])
        assert set(initial['modes'].values()) == {'high-performance'} and len(initial['modes']) == 4, initial
        assert one['modes']['macos'] == 'low-power' and one['modes']['windows'] == 'high-performance', one
        for refused in (bad, phone, stale):
            assert 'failure' in refused or 'error' in refused, refused
        assert info['manifest']['gpu'] == {'macos': 'low-power'}, info['manifest']['gpu']
        every, info, back, clean = run(binary, project, [
            ('gpu_preference', {'mode': 'system'}), ('game_info', {}),
            ('gpu_preference', {'mode': 'high-performance'}), ('game_info', {}),
        ])
        assert set(every['modes'].values()) == {'system'} and info['manifest']['gpu'] == 'system', every
        assert set(back['modes'].values()) == {'high-performance'} and 'gpu' not in clean['manifest'], clean
    print('PASS: gpu_preference MCP report, one platform, all platforms, default removed, refusals, stale guard')


if __name__ == '__main__':
    main(sys.argv[1])
