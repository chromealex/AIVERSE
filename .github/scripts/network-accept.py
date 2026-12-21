"""Branch-only checks for Place and Studio using the packaged runner."""
import os
from pathlib import Path
import re
import subprocess
import sys

windows = os.name == 'nt'
root = Path.cwd()
build = Path('build') / os.environ['PRESET']
config = Path('Release') if windows else Path()
dist = build / 'apps/studio-native' / config
player = dist / ('aiverse_place.exe' if windows else 'aiverse_place')
host = dist / ('aiversemcp.exe' if windows else 'aiversemcp')
errors = []


def run(label, cmd, expected=(), timeout=480):
    try:
        p = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           encoding='utf-8', errors='replace', timeout=timeout)
        hits = [s for s in expected if s in p.stdout]
        for s in hits:
            print(s, flush=True)
        for line in p.stdout.splitlines():
            if re.search(r'Test +#\d+: \w+ +\.+|^PASS |^\w+Error:|^Traceback', line):
                print(line[:200], flush=True)
        if p.returncode == 0 and len(hits) == len(expected):
            print('PASS', label, flush=True)
            return
        print('FAIL', label, p.returncode, 'missing', sorted(set(expected)-set(hits)), flush=True)
    except subprocess.TimeoutExpired:
        print('TIMEOUT', label, flush=True)
    errors.append(label)


for name in 'place place_input place_secure place_studio_group studio_session aiverse_replica_tests mp_execution ecs_cow_rollback_session_test physis_remote_edit aiverse_net_tests'.split():
    required = ['0 tests failed out of 1', 'Passed']
    if name == 'place':
        required.extend(['PASS typed_entity_replication_tracks_native_components',
                         'PASS ecs_field_policy_validates_and_filters_player_data'])
        required.extend('PASS '+x for x in ('ecs_owner_prediction_under_asymmetric_load','owner_prediction_replays_assignments_and_retires_lease','place_snapshot_delivery_policy','visual_range_owner_rpc_and_reentry','visual_interest_policy_validation','owner_rpc_server_tick_limits','prefab_playback_late_join'))
    if name == 'aiverse_replica_tests':
        required.extend(['peer_snapshot_cap_splits_large_removal_batches','simulated_port_udp_loopback_and_live_disable'])
    run(name, ['ctest', '--test-dir', build, '-C', 'Release', '--no-tests=error', '-V', '-R', '^'+name+'$'], required)

for source, packaged in [(build/config/player.name, player), (Path('examples/place/scene.json'), dist/'scene.json'),
                          (Path('apps/studio-web/dist/index.html'), dist/'studio-web/index.html'),
                          (Path('engine/assets/lang/en.json'), dist/'engine/assets/lang/en.json')]:
    if not packaged.exists() or source.read_bytes() != packaged.read_bytes():
        errors.append(str(packaged))
for text in ['Reconnect client 2', 'Place · Bundled sample', 'studio.placeGroup']:
    if not any(text.encode() in p.read_bytes() for p in (dist/'studio-web/assets').glob('*.js')):
        errors.append(text)
run('replica MCP', [sys.executable, 'tests/editor/replica_fields_mcp.py', host, root, player],
    ['PASS MCP policy save, stale write rejection, reopen and launch'])
for scene in [dist/'scene.json', Path('examples/place/arena.json'), Path('examples/place/prefabs.json')]:
    for flags in [[], ['--windows']]:
        run(scene.name + (' graphical' if flags else ' headless'),
            [sys.executable, 'tests/place/studio_group.py', player, scene, *flags],
            ['PASS two clients, same character after reconnect, server port released'])
if windows:
    for trial in range(1,11):
        for scene in [dist/'scene.json', Path('examples/place/arena.json')]:
            run('repeat '+str(trial)+' '+scene.name,
                [sys.executable, 'tests/place/studio_group.py', player, scene],
                ['PASS independent client loss','PASS two clients, same character after reconnect, server port released'])
if errors:
    sys.exit('Failed checks: ' + ', '.join(errors))
print('PASS staged assets and all required checks')
