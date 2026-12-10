"""Offline panels remain optional and replaceable across host launches."""
import json
import hashlib
import os
from pathlib import Path
import subprocess
import sys
import tempfile

tools = Path(__file__).resolve().parents[1] / 'tools' / 'medical-sdk'
with tempfile.TemporaryDirectory() as temp:
    home = Path(temp) / 'plugins'
    env = dict(os.environ, AIVERSE_STUDIO_PLUGIN_HOME=str(home), AIVERSE_PACKAGES_OFFLINE='1',
               AIVERSE_STUDIO_PLUGIN_CATALOG=str(tools / 'catalog.json'))

    def run(action='status', ok=True):
        p = subprocess.run([sys.executable, '-B', str(tools / 'manager.py'), '--json', action],
                           capture_output=True, env=env, timeout=15)
        assert (p.returncode == 0) == ok, (action, p.stdout[:200], p.stderr[:200])
        return json.loads(p.stdout).get('result', {})

    assert run()['panels'] == []
    app = home / 'sample-clock'
    app.mkdir(parents=True)
    (home / 'broken').mkdir()
    (home / 'broken' / 'panel.json').write_text('[')
    page = app / 'panel.html'
    for version in ('1.0', '2.0'):
        page.write_text('<p>' + version + '</p>')
        meta = dict(id=app.name, title='Clock', version=version, description='Show local time',
                    abi='aiverse-panel-1', sha256=hashlib.sha256(page.read_bytes()).hexdigest())
        (app / 'panel.json').write_text(json.dumps(meta))
        entries = run()['panels']
        assert len(entries) == 1 and entries[0]['version'] == version and 'html' not in entries[0]
        assert run('openPanel:sample-clock')['panel']['html'] == page.read_text()
    page.write_text('changed')
    run('openPanel:sample-clock', False)
    run('openPanel:../sample-clock', False)
    page.write_bytes(b'a' * (2**20 + 1))
    run('openPanel:sample-clock', False)
    if os.name != 'nt':
        page.unlink()
        page.symlink_to(app / 'panel.json')
        run('openPanel:sample-clock', False)
    (app / 'panel.json').unlink()
    assert run()['panels'] == []
print('PASS empty, two versions, malformed neighbor, traversal, tamper, size, removal')
