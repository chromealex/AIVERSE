"""Linked Studio + signed Human Creator. Supply an unpacked Iris head and its appearance v1."""
import argparse
import base64
from contextlib import ExitStack
import hashlib
import json
import os
from pathlib import Path
import re
import statistics
import shutil
import socket
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tests/studio_plugins'))
sys.path.insert(0, str(ROOT / 'tools/studio-plugins'))
from editor_tool_ports import start_mcp, stop, until
import manager

PANEL = 'plugin:human-creator/appearance'

# Test-only observer. MCP opens the dock and selects the saved profile.
# React handles field changes and commands in the installed plugin.
SCRIPT = """
export function activate(studio) {
  studio.ops.register('portrait_probe', async ({action,sculpt}) => {
    document.querySelector('.tour__close')?.click();
    const invoke=(m,p={})=>studio.invoke("studio."+m,p);
    if(["face","full","torso"].includes(action))return invoke("humanCamera",{view:action});
    if(["smile","surprise","idle"].includes(action)){
      const settings=await invoke("humanPreviewAnimation");
      settings.expression=action;
      settings.playing=action==="idle";
      return invoke("humanPreviewAnimation",{settings});
    }
    if(action==="lighting"){
      const settings={preset:"nobody",rotation:0,gain:1,backdrop:true};
      const response=await invoke("humanStudioLighting",{settings});
      return {preset:response.settings.preset,available:response.presets.some(p=>p.id==="nobody")};
    }
    if(action==="bind"){
      const assets=await invoke("assets");
      const entry=assets.files.find(f=>f.path.endsWith("head.gltf"));
      if(!entry?.guid)return {missing:true,count:assets.files.length};
      const {look}=await invoke('humanAppearanceFromAsset',{guid:entry.guid});
      const {preview}=await invoke("humanAppearanceInfo");
      const result=await invoke("humanAppearanceApply",{guid:entry.guid,revision:preview.revision,look,
        face:sculpt??{version:1,meshes:["VividHead"],values:{},identities:look.materials.VIVID_AGE_Skin?{}:{iris:1},landmarks:[]}});
      return {bound:result.preview.bound};
    }
    const age=document.querySelector('#human-portrait-age');
    const panel=age?.closest('.studio-panel-human_appearance')??document;
    const field=(id,v)=>{
      const el=panel.querySelector('#human-'+id);
      Object.getOwnPropertyDescriptor(HTMLInputElement.prototype,"value").set.call(el,String(v));
      el.dispatchEvent(new Event('input',{bubbles:true}));
    };
    const btn=name=>Array.from(panel.querySelectorAll('button')).find(b=>b.textContent.trim()===name);
    const group=age?.closest("details");
    if(group) group.open=true;
    if(action==="edit"){field("portrait-age",8);age.scrollIntoView({block:"center"})}
    if(action==="pressure")field("portrait-pressLeft",.8);
    if(action==="right")field("portrait-wind",35);
    if(action==="left")field("portrait-wind",-35);
    if(action==="adult")field("portrait-age",58);
    if(action==="wet")field("skin-wetness",.875);
    // The host suspends hidden preview surfaces. Reveal Apply before submitting.
    if(action==="reveal")btn("Apply to preview").scrollIntoView({block:"center"});
    if(action==="apply")btn("Apply to preview").click();
    if(action==="save")btn("Save profile").click();
    if(action==="reset")btn("Reset values").click();
    if(action==="load")btn("Load profile").click();
    const {preview,look,face}=await invoke("humanAppearanceInfo");
    const rect=btn("Apply to preview")?.getBoundingClientRect();
    const draft=id=>Number(panel.querySelector('#human-'+id)?.value);
    return {landmarks:face?.landmarks??[],identities:face?.identities??{},
      inView:!!rect && rect.height>0 && rect.bottom>0 && rect.top<innerHeight,
      wind:look.values["portrait.wind"]??0,draftWind:draft("portrait-wind"),
      draftWet:draft("skin-wetness"),draftPressure:draft("portrait-pressLeft"),
      transferred:look.materials.VIVID_TRANSFER_Skin==="skin",measured:look.materials.VIVID_AGE_Skin==="skin",revision:preview.revision,visible:!!age,age:age?.value,ready:preview.runtimeReady,bound:preview.bound,
      applied:look.values["portrait.age"],pressure:look.values["portrait.pressLeft"],wet:look.values["skin.wetness"],
      canApply:!!btn('Apply to preview')&&!btn('Apply to preview').disabled,
      canLoad:!!btn('Load profile')&&!btn('Load profile').disabled,
      saved:!!document.querySelector('#human-look-saved option:nth-child(2)')};
  });
}
"""

def install(plugins, archive):
    os.environ.pop('NEMI_STUDIO_TRUST_FILE', None)
    os.environ['NEMI_STUDIO_PLUGIN_CATALOG'] = str(ROOT / 'tools/studio-plugins/catalog.json')
    catalog, _, resolve, _ = manager.read_catalog(plugins, False)
    entry = catalog['human-creator']
    trust = manager.trust_config()
    if not manager.signing_enforced(trust) or not manager.full_access_allowed(entry, resolve, trust):
        raise RuntimeError('Human Creator signature missing or invalid')
    digest = entry['build']['sha256']
    if manager.pkg.sha256_file(archive) != digest:
        raise ValueError('Expected the Human Creator archive pinned in the Studio catalog')
    cache = plugins / '.downloads'
    cache.mkdir(parents=True)
    shutil.copyfile(archive, cache / (digest + '.zip'))
    manager.install(plugins, catalog, resolve, 'human-creator')
    print('Signed Human Creator', entry['build']['version'], flush=True)
    package = plugins / 'portrait'
    package.mkdir()
    (package / 'index.js').write_bytes(SCRIPT.encode())
    (package / 'plugin.json').write_text(json.dumps(dict(
        id=package.name, version='1.0.0', abi='aiverse-studio-plugin-1', trust='trusted',
        permissions=[], entry={'ui': 'index.js'}, files={'index.js': hashlib.sha256(SCRIPT.encode()).hexdigest()},
        contributes={'ops': [{'name': 'portrait_probe', 'description': 'Check VIVID Appearance'}]})))


def buffer_hash(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024*1024), b''):
            digest.update(chunk)
    return digest.digest()


def verify_buffers(files):
    for path, digest in files.items():
        assert buffer_hash(path) == digest, 'Studio modified a shared mesh buffer'
    print('PASS unchanged geometry buffers', len(files), flush=True)


def fixture(project, head, look, shared=None):
    measured = json.loads(look.read_text())['materials'].get('VIVID_AGE_Skin') == 'skin'
    target = project / 'content' / ('Nobody' if measured else look.stem.capitalize())
    target.mkdir(parents=True)
    (project / 'game.json').write_text('{"name":"Portrait","module":"game","rules":"rules.json"}')
    (project / 'rules.json').write_text('{"types":{"unit":{"health":{"max":100}}}}')
    (project / 'Portrait.nemi').write_text('{"name":"Portrait","manifest":"game.json","format":5}')
    model = json.loads(head.read_text())
    for item in model['images'] + model['buffers']:
        name = item['uri']
        if not name or Path(name).name != name or (head.parent / name).is_symlink():
            raise ValueError('Expected local catalog textures and geometry')
        source = head.parent / name
        if shared is not None and item in model['buffers'] and source.suffix == '.bin':
            # Only for disposable generated test packs on the same volume.
            # The signed preview reads mesh buffers. Profiles stay private.
            if not source.resolve().is_relative_to((ROOT/'build').resolve()):
                raise ValueError('Only generated mesh buffers under build may be linked')
            shared[source] = buffer_hash(source)
            (target / name).hardlink_to(source)
        else:
            shutil.copyfile(source, target / name)
    shutil.copyfile(head, target / 'head.gltf')
    if measured:
        assert look == head.with_name('appearance.json'), 'Studio needs the neighbouring profile'
        assert look.read_bytes() == head.with_name('34.json').read_bytes()
    shutil.copyfile(look, target / 'appearance.json')
    return measured


def exercise(mcp, frames, measured, sculpt, transferred, drip_log=None, wind=False, motion=False):
    call = mcp.call
    mcp.request('tools/list')

    def running():
        records = call('studio_plugin_runtime')['plugins']
        states = {p['id']: p.get('page', {}).get('state') for p in records}
        return all(states.get(k) == 'running' for k in ('human-creator', 'portrait'))

    def probe(action='read'):
        extra = {'sculpt': sculpt} if sculpt and action == 'bind' else {}
        return call('portrait_probe', action=action, **extra)

    def verify_sculpt():
        if not sculpt:
            return
        status = probe()
        if transferred:
            assert status['transferred'] and status['identities'] == sculpt['identities']
            print('PASS pigment and identity', next(iter(status['identities'])), flush=True)
        actual = status['landmarks']
        assert len(actual) == len(sculpt['landmarks'])
        for a, b in zip(actual, sculpt['landmarks']):
            for key in ('from', 'to'):
                assert len(a[key]) == 3 and all(abs(x-y)<1e-6 for x,y in zip(a[key], b[key]))
            for key in ('radius', 'weight'):
                assert abs(a[key]-b[key])<1e-6
        print('PASS authored landmarks', len(actual), flush=True)

    def state(**expected):
        observed = {}

        def check():
            nonlocal observed
            observed = probe()
            if all(observed.get(k) == v for k, v in expected.items()):
                return observed
        try:
            return until(check, str(expected), 150)
        except RuntimeError:
            keys = ('revision', 'ready', 'age', 'draftWet', 'draftPressure',
                    'canApply', 'inView', 'applied', 'wet', 'pressure')
            print('Last appearance state', {k: observed.get(k) for k in keys}, flush=True)
            raise

    def apply(age, wetness, pressure, speed=0):
        if wind:
            state(draftWind=speed)
        probe('reveal')
        previous = state(age=str(age), draftWet=wetness, draftPressure=pressure,
                         canApply=True, inView=True)['revision']
        probe('apply')
        current = state(applied=age, wet=wetness, ready=True)
        assert current['revision'] > previous
        if wind:
            assert current['wind'] == speed
            print('PASS signed wind', speed, flush=True)
        assert abs(current.get('pressure', 0) - pressure) < .001
        print('PASS linked draft and frame', age, wetness, pressure, flush=True)

    def ui(**options):
        request = call('editor_ui', panel=PANEL, **options)['request']

        def done():
            status = call('editor_ui_state')
            if status.get('request') != request or not status.get('done'):
                return False
            if not status.get('ok'):
                raise RuntimeError(status.get('error', 'Appearance command failed'))
            return True
        until(done, 'editor_ui')

    def frame(name):
        if frames:
            time.sleep(1)
            capture = mcp.raw('view_screenshot', window='all')['content'][0]
            assert capture['type'] == 'image'
            frames.mkdir(exist_ok=True, parents=True)
            (frames / (name + '.png')).write_bytes(base64.b64decode(capture['data']))

    until(running, 'Human Creator activation', 180)
    until(lambda: any(w['id'] == PANEL for w in call('editor_windows')['windows']), 'Appearance registration')
    bound = probe('bind')
    assert bound.get('bound'), 'catalog head not bound'
    ui()
    state(visible=True, ready=True, bound=True, canApply=True, measured=measured)
    print('PASS native appearance window and first frame', flush=True)
    if measured or transferred:
        assert probe('lighting') == {'preset': 'nobody', 'available': True}
        print('PASS linked Nobody light preset', flush=True)
    verify_sculpt()
    frame('first')
    if measured or transferred:
        for view in ('full', 'torso', 'face'):
            assert probe(view)['view'] == view
            frame(view)
        print('PASS linked full, torso and face camera commands', flush=True)
    if motion:
        assert drip_log is not None
        for action in ('smile','surprise','idle'):
            cursor = drip_log.stat().st_size
            assert probe(action)['expression'] == action
            def responded():
                with drip_log.open('rb') as log:
                    log.seek(cursor)
                    return ('[vivid-motion] ' + action + ' ready').encode() in log.read()
            until(responded, 'portrait expression ' + action, 45)
            frame(action)
        print('PASS linked smile, brow, jaw and rest weights', flush=True)
    if drip_log:
        probe('adult')
        probe('wet')
        if wind:
            probe('right')
        apply(58, .875, 0, 35)
        def draws():
            return drip_log.read_text(errors='replace').count('[vivid-drips] drawn=2')
        until(lambda: draws() >= 2, 'two native frames with a water drop', 45)
        print('PASS linked SpectraFX jaw drop', flush=True)
    if wind:
        probe('left')
    for action in ('edit', 'pressure', 'wet'):
        probe(action)
    apply(8, .875, .8, -35)
    verify_sculpt()
    frame('edited')
    probe('save')
    state(saved=True)
    probe('reset')
    apply(34, 0, 0)
    print('PASS reset and neutral frame', flush=True)
    ui(choose=[dict(label='Saved profile', value='character')])
    state(canLoad=True)
    probe('load')
    apply(8, .875, .8, -35)
    state(measured=measured)
    verify_sculpt()
    print('PASS linked age, cheek pressure, wetness, save, reset, load and apply')


def run(args, root, stack):
    home, project, plugins, links = (root / part for part in ('profile', 'Portrait', 'plugins', 'links'))
    home.mkdir()
    (root / 'templates').mkdir()
    shared = {} if args.link_buffers else None
    measured = fixture(project, args.head, args.look, shared)
    if shared is not None:
        assert shared, 'Expected generated .bin geometry'
        # ExitStack stops the preview and MCP before checking the source bytes.
        stack.callback(verify_buffers, shared)
    install(plugins, args.archive)
    env = dict(os.environ, HOME=str(home), CFFIXED_USER_HOME=str(home), USERPROFILE=str(home),
               NEMI_PACKAGES_OFFLINE='1', NEMI_NO_FOCUS='1', NEMI_AUDIO='off',
               NEMI_AGENT_LINK_DIR=str(links), NEMI_STUDIO_PLUGIN_HOME=str(plugins),
               NEMI_TEMPLATES_DIR=str(root / 'templates'))
    with socket.socket() as sock:
        sock.bind(('127.0.0.1', 0))
        port = str(sock.getsockname()[1])
    stderr = subprocess.DEVNULL
    if args.motion:
        env['NEMI_VIVID_MOTION_TRACE'] = '1'
    if args.raster or args.drips:
        env['NEMI_VIVID_TIMINGS'] = '1'
        stderr = stack.enter_context((root / 'raster.log').open('wb'))
    host = subprocess.Popen([args.studio.resolve(), '--no-focus', '--listen', port, '--project', project],
                            cwd=root, env=env, stdout=subprocess.DEVNULL, stderr=stderr)
    stack.callback(stop, host)

    def listening():
        if host.poll() is not None:
            raise RuntimeError('Studio stopped before listening')
        return (links / (port + '.token')).is_file()
    until(listening, 'Studio', 240)
    proc, mcp = start_mcp(args.mcp.resolve(), ROOT, port=port, env=env)
    stack.callback(stop, proc)
    sculpt = json.loads(args.sculpt.read_text()) if args.sculpt else None
    transferred = json.loads(args.look.read_text())['materials'].get('VIVID_TRANSFER_Skin') == 'skin'
    if transferred:
        assert args.look.stem in ('iris', 'omar') and not sculpt
        sculpt = dict(version=1, meshes=['VividHead'], identities={args.look.stem: 1}, values={}, landmarks=[])
    exercise(mcp, args.frames, measured, sculpt, transferred,
             root / 'raster.log' if args.drips else None, args.wind, args.motion)
    if args.raster:
        log = (root / 'raster.log').read_text(errors='replace')
        samples = re.findall(r'output=(\d+)x(\d+) scene=(\d+)x(\d+) axis=(\d+) resolved=(\d+)', log)
        assert samples, 'no ready portrait frame'
        for sample in set(samples):
            w, h, rw, rh, rate, resolved = map(int, sample)
            print(f'Raster {w}x{h} to {rw}x{rh}, axis {rate}, resolved {resolved}', flush=True)
            assert rw == w * rate and rh == h * rate and resolved == int(rate > 1)
            assert rate == (1 if args.raster == 'native' else 4 if w*h*16 <= 2560*1024 else 2)
        gpu = [float(t) for t in re.findall(r'completed_gpu_ms=([0-9.]+)', log) if float(t)>0]
        if gpu:
            print(f'GPU median {statistics.median(gpu):.2f} ms over {len(gpu)} ready frames')
        print('PASS portrait raster', args.raster)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for key in ('studio', 'mcp', 'head', 'look', 'archive'):
        parser.add_argument('--' + key, type=Path, required=True)
    parser.add_argument('--frames', type=Path)
    parser.add_argument('--motion', action='store_true', help='Trace portrait poses with --drips')
    parser.add_argument('--wind', action='store_true')
    parser.add_argument('--drips', action='store_true')
    parser.add_argument('--link-buffers', action='store_true',
                        help='Share immutable test geometry under build and verify it after shutdown')
    parser.add_argument('--raster', choices=('sampled','native'))
    parser.add_argument('--sculpt', type=Path)
    with tempfile.TemporaryDirectory(prefix='vivid-studio-') as tmp, ExitStack() as cleanup:
        run(parser.parse_args(), Path(tmp).resolve(), cleanup)
