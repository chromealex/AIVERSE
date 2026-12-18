"""Studio workflows that the ImGui editor removal requires on Windows (studio/imgui-editor-removal).

Runs in the packaged Studio of the Windows MSVC main job (and on macOS through the same harness):
Console build output, native Unicode overlay text in Scene, Materials GPU preview, Actors & Cameras capture,
Animation Graph skinned playback. Each check asserts measured state, never a screenshot alone, and fails with
a message that names the workflow. Pixel checks use tolerances so a software rasterizer (llvmpipe) passes.
"""
import base64
import json
import os
from pathlib import Path
import re
import shutil
import struct
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/visual'))
from compare import read_png  # noqa: E402

LABEL_OK = 'ЖБЯЩШ'     # five distinct Cyrillic glyphs
LABEL_FALLBACK = '?????'  # what a font without Cyrillic would draw instead


def templates():
    return Path(os.environ.get('AIVERSE_TEMPLATES_DIR') or Path.home() / '.aiverse/packages/templates')


def prepare(project):
    """Only checks the inputs: the fixtures are added after the migration review ("Later" must not change files,
    while Studio indexes new content and extensions as soon as they appear)."""
    assert (templates() / 'showcase/models/golem.glb').is_file(), \
        'showcase template with models/golem.glb is required for the skinned playback check'
    assert not (project / 'editor/extensions.lua').exists(), 'fixture already has editor/extensions.lua'


def fixtures(project):
    """Scene labels from the project's Lua extension and a skinned model for the Animation Graph."""
    ext = project / 'editor/extensions.lua'
    ext.parent.mkdir(parents=True, exist_ok=True)
    ext.write_text(
        'function scene_gizmos(ctx)\n'
        '  local x, z = ctx.map_width / 2, ctx.map_height / 2\n'
        f"  return {{{{kind='label', x=x-3, y=1, z=z, text='{LABEL_OK}', r=1, g=0.25, b=0.86}},\n"
        f"          {{kind='label', x=x+3, y=1, z=z, text='{LABEL_FALLBACK}', r=0.25, g=0.86, b=1}}}}\n"
        'end\n', encoding='utf-8')
    golem = templates() / 'showcase/models/golem.glb'
    target = project / 'content/parity/golem.glb'
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(golem, target)


def moving_clip(glb):
    data = glb.read_bytes()
    length = struct.unpack('<I', data[12:16])[0]
    document = json.loads(data[20:20 + length])
    assert document.get('skins') and document.get('animations'), 'golem.glb lost its skin or animations'
    names = [a.get('name') for a in document['animations']]
    # A locomotion clip moves the whole skin; Idle and Breathe can be too subtle for a frame difference.
    return next((n for n in ('Walk', 'Run') if n in names), names[0])


WIDGETS = r"""
if (args.action === 'parity') {
  const root = args.panel ? document.querySelector('[data-panel="' + args.panel + '"]') : document;
  if (!root) return {ready:false};
  const shown = el => el.getClientRects().length && !el.closest('[inert]') && !el.closest('[hidden]');
  const nodes = css => [...root.querySelectorAll(css)].filter(shown);
  const name = el => (el.getAttribute('aria-label') || el.innerText || el.title || '').trim();
  if (args.command === 'click') {
    const target = nodes('button,summary,[role="tab"]').find(el => name(el) === args.label ||
      (el.innerText || '').trim() === args.label);
    if (!target || target.matches(':disabled')) return {ready:true, accepted:false};
    target.click();
    return {ready:true, accepted:true, pressed:target.getAttribute('aria-pressed')};
  }
  if (args.command === 'rect') {
    const el = nodes(args.css)[0];
    const r = el?.getBoundingClientRect();
    return {ready:true, present:!!el, x:r?.x, y:r?.y, width:r?.width, height:r?.height,
            view:{width:innerWidth, height:innerHeight, dpr:devicePixelRatio}};
  }
  if (args.command === 'levels') return {ready:true, levels:nodes('.transcript-line[data-level]').map(el => el.dataset.level)};
  if (args.command === 'pose') return {ready:true, pose:nodes('[aria-label="Evaluated skeleton"] line')
    .map(l => ['x1','y1','x2','y2'].map(k => (+l.getAttribute(k)).toFixed(4)).join(',')).join(' ')};
  if (args.command === 'texts') return {ready:true, texts:nodes(args.css).map(el => el.innerText.trim()).slice(0, 64)};
  const labels = nodes('button,summary,[role="tab"]').map(el => ({name:name(el), pressed:el.getAttribute('aria-pressed'),
    enabled:!el.matches(':disabled')}));
  return {ready:true, buttons:labels.slice(0, 200), text:(root.innerText || '').slice(0, 4000)};
}
"""


def image(request, **arguments):
    reply = request('tools/call', name='view_screenshot', arguments=arguments)
    content = reply.get('content') or [{}]
    if reply.get('isError') or content[0].get('type') != 'image':
        raise AssertionError('view_screenshot failed: ' + str(content[0].get('text', ''))[:300])
    return read_png(base64.b64decode(content[0]['data']))


def count(img, test, step=1):
    w, h, rgb = img
    n = 0
    for i in range(0, w * h * 3, 3 * step):
        if test(rgb[i], rgb[i + 1], rgb[i + 2]):
            n += 1
    return n


def region(img, rect):
    """Inner half of a DOM rectangle, mapped from CSS pixels to a whole-window capture (title bar and borders
    are outside the web view: equal side borders, the remaining height on top)."""
    w, h, rgb = img
    view = rect['view']
    dpr = view['dpr'] or 1
    side = max(0.0, (w - view['width'] * dpr) / 2)
    top = max(0.0, h - view['height'] * dpr - side)
    x0 = side + (rect['x'] + rect['width'] * .25) * dpr
    x1 = side + (rect['x'] + rect['width'] * .75) * dpr
    y0 = top + (rect['y'] + rect['height'] * .25) * dpr
    y1 = top + (rect['y'] + rect['height'] * .75) * dpr
    box = [int(max(0, min(w - 1, v))) for v in (x0, y0, x1, y1)]
    assert box[2] - box[0] >= 8 and box[3] - box[1] >= 8, f'preview region too small in capture: {box}'
    return box


def pixels(img, box):
    w, _, rgb = img
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        row = y * w * 3
        for x in range(x0, x1):
            i = row + x * 3
            yield rgb[i], rgb[i + 1], rgb[i + 2]


def mean(img, box):
    total, n = [0, 0, 0], 0
    for p in pixels(img, box):
        total[0] += p[0]; total[1] += p[1]; total[2] += p[2]; n += 1
    return [v / n for v in total]


def changed(a, b, box, threshold=24):
    moved = n = 0
    for p, q in zip(pixels(a, box), pixels(b, box)):
        n += 1
        if max(abs(p[0] - q[0]), abs(p[1] - q[1]), abs(p[2] - q[2])) > threshold:
            moved += 1
    return moved / max(1, n)


def check(call, until, frame, project, request):
    def tool(name, **arguments):
        """A tool call that reports the host's error text (call() cannot pass a 'name' argument)."""
        reply = request('tools/call', name=name, arguments=arguments)
        text = (reply.get('content') or [{}])[0].get('text', '')
        if reply.get('isError'):
            raise AssertionError(f'{name} failed: {text[:300]}')
        return json.loads(text)

    def ui(panel='', **params):
        return call('reviewer_controls', action='parity', panel=panel, **params)

    def outcome(state, label, timeout=60):
        def done():
            s = call('editor_ui_state')
            return s if s.get('request') == state['request'] and s.get('done') else None
        result = until(done, label, timeout)
        assert result.get('ok'), f'{label}: {result.get("error")}'
        return result

    def show(panel):
        outcome(call('editor_ui', panel=panel), panel + ' panel')
        until(lambda: ui(panel)['ready'], panel + ' panel content')

    def click(panel, label, timeout=60):
        until(lambda: ui(panel, command='click', label=label).get('accepted'),
              f'{panel}: enabled control "{label}"', timeout)

    def rect(panel, css, label):
        def present():
            r = ui(panel, command='rect', css=css)
            return r if r.get('present') and r['width'] > 16 and r['height'] > 16 else None
        return until(present, label, 60)

    fixtures(project)

    # 1. Console: the build transcript and its error filter, from a build that fails fast on every host
    # (aiversebuild ends an unknown platform with "ОШИБКА: неизвестная платформа", exit 1).
    target = 'parity-unknown'
    tool('build_start', target=target)
    status = until(lambda: (s := tool('build_status', tail=200000)) and not s['running'] and s,
                   f'{target} build to finish', 120)
    assert status['exitCode'] != 0, f'build of unknown target {target} did not fail (exit {status["exitCode"]})'
    show('console')
    click('console', 'Build output')

    def transcript():
        found = {m.group(1): int(m.group(2)) for t in ui('console', command='texts', css='.console__level')['texts']
                 if (m := re.match(r'(All|Errors|Warnings) \((\d+)\)', t))}
        phase = ui('console', command='texts', css='.transcript-status span[data-phase]')['texts']
        return found if found.get('All', 0) > 0 and phase[:1] == ['Failed'] else None
    found = until(transcript, 'Console build output with phase Failed', 60)
    assert found.get('Errors', 0) >= 1, f'Console classified no error line in the failed {target} build ({found})'
    click('console', f'Errors ({found["Errors"]})')
    levels = until(lambda: (r := ui('console', command='levels'))['levels'] and r['levels'], 'Errors filter rows', 30)
    assert set(levels) == {'Errors'}, f'Console Errors filter shows other levels: {sorted(set(levels))}'
    click('console', f'All ({found["All"]})')
    print(f'PASS Console build output: {found["All"]} lines, {found["Errors"]} errors, phase Failed, Errors filter', flush=True)

    # 2. Native Unicode overlay text: Lua labels drawn by the Scene in the caption font.
    show('scene')
    info = tool('map_info')
    tool('view_focus', x=info['width'] / 2, z=info['height'] / 2, distance=24)
    magenta = lambda r, g, b: r > 170 and b > 140 and g < 110
    cyan = lambda r, g, b: r < 110 and g > 150 and b > 170
    clean = image(request, window='scene', clean=True, width=640, height=360)
    base_m, base_c = count(clean, magenta), count(clean, cyan)

    def labelled():
        shot = image(request, window='scene', clean=False, width=640, height=360)
        m, c = count(shot, magenta) - base_m, count(shot, cyan) - base_c
        return (m, c) if m > 20 and c > 20 else None
    m, c = until(labelled, 'Scene caption labels from editor/extensions.lua (non-clean capture)', 60)
    assert m > c * 1.15, (f'Cyrillic label drew {m} pixels against {c} for "?????": '
                          'the caption font did not render distinct Cyrillic glyphs')
    print(f'PASS native Unicode overlay text: Cyrillic {m} px, "?????" {c} px over the clean capture', flush=True)

    # 3. Materials GPU preview: a red and a blue material, measured inside the panel's native preview.
    tool('material_set', name='parity_red', material={'color': [0.9, 0.05, 0.05], 'metallic': 0, 'roughness': 0.6})
    tool('material_set', name='parity_blue', material={'color': [0.05, 0.1, 0.9], 'metallic': 0, 'roughness': 0.6})
    show('materials')
    colours = {}
    for name in ('parity_red', 'parity_blue'):
        state = outcome(tool('material_preview', material=name), 'material_preview ' + name)
        assert state['state'] == {'material': name, 'previewing': True}, f'material_preview {name}: {state.get("state")}'
        box_rect = rect('materials', '[aria-label="Material GPU preview"]', 'Material GPU preview viewport')
        last = []

        def settled():
            time.sleep(1.0)
            shot = image(request, window='all')
            colour = mean(shot, region(shot, box_rect))
            last[:] = [round(v) for v in colour]
            hot = colour[0] - colour[2] if name == 'parity_red' else colour[2] - colour[0]
            return colour if hot > 30 else None
        try:
            colours[name] = [round(v) for v in until(settled, f'{name} in the Materials GPU preview', 60)]
        except RuntimeError:
            raise AssertionError(f'Materials GPU preview of {name} has mean colour {last} (expected the material hue)')
    print(f'PASS Materials GPU preview: red mean {colours["parity_red"]}, blue mean {colours["parity_blue"]}', flush=True)

    # 4. Actors & Cameras: a camera record previewed natively and captured to captures/lens/*.png.
    show('actor')
    click('actor', 'Cameras')
    click('actor', 'New camera')
    click('actor', 'Save cameras')
    click('actor', 'Preview camera')
    rect('actor', '[aria-label="Selected camera preview"]', 'Selected camera preview viewport')
    captures = project / 'captures/lens'
    before = set(captures.glob('*.png')) if captures.is_dir() else set()
    click('actor', 'Capture PNG')
    written = until(lambda: [p for p in captures.glob('*.png') if p not in before] if captures.is_dir() else [],
                    'Actors & Cameras PNG in captures/lens', 60)
    time.sleep(.5)  # the host writes the file in one call; let a slow disk finish
    w, h, rgb = read_png(written[0].read_bytes())
    lum = [rgb[i] + rgb[i + 1] + rgb[i + 2] for i in range(0, len(rgb), 3 * 7)]
    spread = max(lum) - min(lum)
    assert w >= 64 and h >= 64 and spread > 30, f'Actors & Cameras capture {w}x{h} is blank (luminance spread {spread})'
    print(f'PASS Actors & Cameras native capture {w}x{h}, luminance spread {spread}', flush=True)

    # 5. Animation Graph: the golem's skinned clip plays in the evaluated skeleton and the native model preview.
    clip = moving_clip(project / 'content/parity/golem.glb')
    graph = {'model': 'content/parity/golem.glb', 'nodes': [{'id': 'clip', 'kind': 'clip', 'clip': clip}], 'output': 'clip'}
    tool('animation_editor_open', name='parity_golem', graph=graph)
    show('anim_graph')
    click('anim_graph', 'Skeleton preview')
    click('anim_graph', 'Model preview')
    pose = lambda: ui('anim_graph', command='pose')['pose']
    until(pose, 'evaluated golem skeleton', 60)
    click('anim_graph', 'Play skeleton preview')
    box_rect = rect('anim_graph', '[aria-label="Animated model preview"]', 'Animated model preview viewport')
    first = pose()
    time.sleep(1.0)
    assert pose() != first, f'Animation Graph skeleton did not move while playing clip "{clip}"'
    last = []

    def moving():
        time.sleep(.5)
        a = image(request, window='all')
        time.sleep(.9)
        b = image(request, window='all')
        box = region(a, box_rect)
        fraction = changed(a, b, box)
        detail = sum(1 for p in pixels(a, box) if max(p) - min(p) > 20)
        last[:] = [fraction, detail]
        return (fraction, detail) if fraction > .005 and detail > 50 else None
    try:
        fraction, detail = until(moving, 'skinned golem moving in the Animated model preview', 90)
    except RuntimeError:
        raise AssertionError(f'Animated model preview did not show the skinned golem moving: {last[0]:.2%} of the '
                             f'region changed, {last[1]} coloured pixels' if last else 'Animated model preview never captured')
    click('anim_graph', 'Pause skeleton preview')
    print(f'PASS Animation Graph skinned playback "{clip}": skeleton moves, {fraction:.1%} of the model preview changed',
          flush=True)
    frame('parity')
