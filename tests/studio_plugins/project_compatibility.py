"""Isolated Studio 5.0 acceptance with real stdio MCP. Use --studio for the native WebView run."""
import argparse
import base64
import errno
import hashlib
import json
import os
from pathlib import Path
import shutil
import socket
import subprocess
import tempfile
import time
from contextlib import ExitStack

ROOT = Path(__file__).resolve().parents[2]

# Only loaded by the temporary profile. Use the actual Studio controls, with
# test code restricted to the test dialog, without synthesizing device input.
WIDGETS = """
  const q = s => document.querySelector(s);
  if (args.action === 'inspect') q('.tour__close')?.click();
  const dialog = q('dialog.project-migration[open]');
  const check = dialog?.querySelector('input[type=checkbox]');
  const apply = dialog?.querySelector('.au-button--primary');
  const review = [...(dialog?.querySelectorAll('button') ?? [])].find(b =>
    ['Review again','Проверить заново'].includes(b.textContent.trim()));
  if (args.action === 'later') dialog?.querySelector('[data-dialog-autofocus]')?.click();
  if (args.action === 'reopen') q('[data-project-migration]')?.click();
  if (args.action === 'confirm') check?.click();
  // Let the test operation return its ticket before the native reopen suspends page RPC.
  if (args.action === 'apply') setTimeout(() => apply?.click(), 800);
  if (args.action === 'review') review?.click();
  return {visible: !!dialog, canReopen: !!q('[data-project-migration]'),
    checkbox: !!check, confirmed: !!check?.checked, disabled: !!apply?.disabled,
    conflict: !!dialog?.querySelector('[role=alert]')};
"""


def package(home, key, trust, minimum):
    folder = home / key
    folder.mkdir(parents=True)
    name = key.replace('-', '_') + '_version'
    operations = [{'name': name, 'description': 'Read negotiated API version'}]
    script = """export function activate(studio) {
  studio.ops.register('%s', () => ({api:studio.apiVersion, engine:studio.engineApiVersion}));
""" % name
    if key == 'reviewer':
        operations.append({'name': 'reviewer_controls', 'description': 'Exercise migration controls'})
        script += '  studio.ops.register("reviewer_controls", args => {' + WIDGETS + '});\n'
    data = (script + '}\n').encode()
    (folder / 'index.js').write_bytes(data)
    manifest = dict(id=key, version='1.0.0', abi='aiverse-studio-plugin-1', trust=trust,
                    permissions=[], entry={'ui': 'index.js'}, contributes={'ops': operations},
                    files={'index.js': hashlib.sha256(data).hexdigest()})
    if minimum is not None:
        manifest['minApiVersion'] = minimum
    (folder / 'plugin.json').write_text(json.dumps(manifest), encoding='utf-8')


def stop(process):
    if process.poll() is None:
        process.terminate()
        try:
            process.wait(timeout=8)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()


def until(check, label, timeout=70):
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if check():
            return
        time.sleep(.35)
    raise RuntimeError('Timed out waiting for ' + label)


def run(args, work, stack):
    home = work / 'profile'
    home.mkdir()
    plugins = work / 'plugins'
    link = work / 'link'
    env = dict(os.environ, HOME=str(home), USERPROFILE=str(home), CFFIXED_USER_HOME=str(home),
               XDG_CONFIG_HOME=str(home / 'config'), XDG_CACHE_HOME=str(home / 'cache'), XDG_DATA_HOME=str(home / 'data'),
               WEBVIEW2_USER_DATA_FOLDER=str(home / 'WebView2'), AIVERSE_PACKAGES_OFFLINE='1',
               AIVERSE_AGENT_LINK_DIR=str(link), AIVERSE_STUDIO_PLUGIN_HOME=str(plugins), AIVERSE_NO_FOCUS='1')
    env.pop('AIVERSE_STUDIO_PLUGIN_CATALOG', None)
    env.pop('AIVERSE_STUDIO_TRUST_FILE', None)
    project = work / 'Harbor'
    project.mkdir()
    (project / 'game.json').write_text('{"name":"Harbor","module":"game","rules":"rules.json"}')
    (project / 'rules.json').write_text('{"types":{"unit":{"health":{"max":100}}}}')
    file = project / 'Harbor.aiverse'
    file.write_text('{"name":"Harbor","format":1,"manifest":"game.json"}')
    cmake = project / 'CMakeLists.txt'
    original_links = 'target_link_libraries(harbor aiverse_fps AIVERSE::fps_bots AIVERSE::lib_battle_royale)'
    cmake.write_text(original_links)
    inputs = project / 'input'
    inputs.mkdir()
    actions = inputs / 'actions.json'
    bindings = inputs / 'player.json'
    actions.write_text('{"version":1,"actions":[],"contexts":[{"name":"FPS","mappings":[]}]}')
    bindings.write_text('{"version":1,"rebindings":[{"context":"FPS","id":3,"control":{"device":"keyboard","code":"A"}}]}')
    conflict = project / 'district.json'
    package(plugins, 'reviewer', 'trusted', '5.0')
    package(plugins, 'legacy', 'trusted', None)
    package(plugins, 'sandbox', 'sandboxed', '5.0')
    package(plugins, 'future', 'trusted', '99.0')
    with socket.socket() as sock:
        sock.bind(('127.0.0.1', 0))
        port = str(sock.getsockname()[1])
    log = stack.enter_context(open(args.log, 'wb')) if args.log else subprocess.DEVNULL
    if args.studio:
        host = subprocess.Popen([args.studio, '--no-focus', '--listen', port, '--project', str(project)],
                                env=env, cwd=work, stdout=log, stderr=log)
        stack.callback(stop, host)

        def listening():
            if host.poll() is not None:
                raise RuntimeError('Studio stopped before listening')
            return (link / (port + '.token')).is_file()
        until(listening, 'Studio')
    engine = ROOT
    if args.packaged:
        engine = work / 'empty-engine'
        engine.mkdir()
    cmd = [args.mcp, '--engine', str(engine), '--no-editor', '--port', port]
    if not args.studio:
        cmd.extend(['--game', str(project)])
    rpc = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=log, cwd=work, env=env)
    stack.callback(stop, rpc)
    seq = 0

    def request(method, **params):
        nonlocal seq
        seq += 1
        line = json.dumps(dict(id=seq, jsonrpc='2.0', method=method, params=params))
        rpc.stdin.write((line + '\n').encode())
        rpc.stdin.flush()
        result = json.loads(rpc.stdout.readline())
        assert result.get('id') == seq and 'result' in result, method
        return result['result']

    def call(name, **arguments):
        reply = request('tools/call', name=name, arguments=arguments)
        if reply.get('isError'):
            raise RuntimeError('MCP rejected ' + name)
        return json.loads(reply['content'][0]['text'])

    def frame(name):
        if not args.frames:
            return
        time.sleep(.6)  # let the native window present the settled dialog before capture
        reply = request('tools/call', name='view_screenshot', arguments={'window': 'all'})
        assert reply['content'][0]['type'] == 'image', 'Studio capture failed'
        args.frames.mkdir(parents=True, exist_ok=True)
        (args.frames / (name + '.png')).write_bytes(base64.b64decode(reply['content'][0]['data']))

    assert request('initialize', protocolVersion='2024-11-05', capabilities={},
                   clientInfo={'name': 'studio-acceptance', 'version': '1'})['serverInfo']['apiVersion'] == '5.0'
    operations = {tool['name'] for tool in request('tools/list')['tools']}
    assert {'project_migrate', 'studio_plugin_runtime', 'studio_plugins_status'} <= operations
    manager = call('studio_plugins_status')
    assert manager['plugins'] and manager['signing'] is True
    print('PASS offline Plugin Manager catalog and signing over MCP', flush=True)

    def plugins_by_id():
        return {p['id']: p for p in call('studio_plugin_runtime')['plugins']}

    if args.studio:
        def active():
            runtime = plugins_by_id()
            return all(runtime[key].get('page', {}).get('state') == 'running' for key in ['legacy', 'reviewer', 'sandbox'])
        until(active, 'linked Studio activation')
    listing = plugins_by_id()
    assert listing['reviewer']['engineApiVersion'] == '5.0' and listing['reviewer']['minApiVersion'] == '5.0'
    assert listing['sandbox']['ready'] and listing['legacy']['ready'] and 'minApiVersion' not in listing['legacy']
    assert not listing['future']['ready'] and '99.0' in listing['future']['reason']
    print('PASS MCP initialization, plugin admission and incompatible minimum rejection', flush=True)
    if args.studio:
        for name, api in [('reviewer', '5.0'), ('legacy', 1), ('sandbox', '5.0')]:
            assert call(name + '_version') == {'api': api, 'engine': '5.0'}, name
        print('PASS linked WebView plugin activation and negotiated APIs', flush=True)

        def controls(action='inspect'):
            return call('reviewer_controls', action=action)
        until(lambda: controls()['checkbox'], 'legacy preview')
        assert controls()['disabled'] and not controls()['confirmed']
        frame('review')
        controls('later')
        until(lambda: not controls()['visible'], 'Later')
        assert json.loads(file.read_text())['format'] == 1
        call('editor_ui', panel='project')
        until(lambda: controls()['canReopen'], 'Project panel')
        controls('reopen')
        until(lambda: controls()['checkbox'], 'reopen from Project panel')

    preview = call('project_migrate')
    assert preview['dryRun'] and not preview['applied'] and len(preview['changes']) == 6
    assert {c['file'] for c in preview['changes'] if c['step'] == 'input-context'} == {'input/actions.json', 'input/player.json'}
    assert json.loads(file.read_text())['format'] == 1
    conflict.write_text('{"royale":{},"lastStanding":{}}')
    if args.studio:
        controls('confirm')
        until(lambda: not controls()['disabled'], 'confirmation')
        controls('apply')
        until(lambda: controls()['conflict'], 'stale preview rejection')
        controls('review')
        until(lambda: controls()['conflict'] and not controls()['checkbox'], 'conflict review')
        frame('conflict')
    else:
        failed = call('project_migrate', dryRun=False)
        assert failed['errors'] and not failed['applied']
    assert cmake.read_text() == original_links and json.loads(file.read_text())['format'] == 1
    assert json.loads(actions.read_text())['contexts'][0]['name'] == 'FPS'
    assert json.loads(bindings.read_text())['rebindings'][0]['context'] == 'FPS'
    conflict.unlink()
    if args.studio:
        controls('review')
        until(lambda: controls()['checkbox'], 'clean preview')
        assert not controls()['confirmed'] and controls()['disabled']
        controls('confirm')
        until(lambda: not controls()['disabled'], 'renewed confirmation')
        frame('confirm')
        controls('apply')
        until(lambda: file.is_file() and json.loads(file.read_text())['format'] == 5, 'atomic apply')
        until(lambda: not controls()['visible'] and not controls()['canReopen'], 'close after apply')
        until(lambda: call('project_migrate')['fromFormat'] == 5, 'project reopen')
    else:
        assert call('project_migrate', dryRun=False)['applied']
    assert json.loads(file.read_text())['format'] == 5
    assert cmake.read_text() == 'target_link_libraries(harbor aiverse_actor AIVERSE::combatant_bots AIVERSE::lib_last_standing)'
    assert json.loads(actions.read_text())['contexts'][0]['name'] == 'Character'
    assert json.loads(bindings.read_text())['rebindings'][0]['context'] == 'Character'
    assert call('project_migrate')['changes'] == []
    print('PASS migration preview, conflict without writes, confirmed update and idempotence')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mcp', type=Path, required=True)
    parser.add_argument('--studio', type=Path)
    parser.add_argument('--packaged', action='store_true', help='Run MCP without a source tree fallback')
    parser.add_argument('--frames', type=Path)
    parser.add_argument('--log', type=Path)
    options = parser.parse_args()
    if not __debug__:
        parser.error('Studio compatibility tests require Python assertions')
    options.mcp = options.mcp.resolve()
    if options.studio:
        options.studio = options.studio.resolve()
    folder = Path(tempfile.mkdtemp(prefix='studio-compat-')).resolve()
    try:
        with ExitStack() as cleanup:
            run(options, folder, cleanup)
    finally:
        # WebKit can flush a last profile entry and WebView2 can briefly hold a profile file open.
        for attempt in range(30):
            try:
                shutil.rmtree(folder)
                break
            except OSError as error:
                busy = error.errno == errno.ENOTEMPTY or getattr(error, 'winerror', None) in (5, 32, 145)
                if not busy or attempt == 29:
                    raise
                time.sleep(.2)
