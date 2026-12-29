// The page of xr.cpp: it plays headsets, hands and phones. Usage: node run.mjs <build-dir> [--print | --write]
// --write keeps the first two frames in tests/xr/fixtures/webxr_frames.json for the test of the reader (xr_webxr_protocol).
import http from 'node:http';
import { readFileSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
const { chromium } = createRequire(import.meta.url)('playwright');
const dir = path.resolve(process.argv[2] ?? '.');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = http.createServer((req, res) => {
  try { const at = path.basename(req.url.split('?')[0]) || 'index.html'; const body = readFileSync(path.join(dir, at)); res.writeHead(200, { 'content-type': types[path.extname(at)] ?? 'text/html' }); res.end(body); } catch { res.writeHead(404); res.end(); }
});
await new Promise((r) => server.listen(0, '127.0.0.1', r));

// Runs in the page before its scripts. `how`: what this browser has.
const play = (how) => {
  window.nemiLog = [];
  const log = (s) => nemiLog.push(s);
  console.warn = (...a) => log('warn ' + a.join(' '));
  window.Module = { print: log, printErr: (s) => log('error ' + s) };
  window.pose = (x, y, z, q = [0, 0, 0, 1], more = {}) => ({ transform: { position: { x, y, z }, orientation: { x: q[0], y: q[1], z: q[2], w: q[3] } }, ...more });
  const finger = (f) => ['metacarpal', 'phalanx-proximal', 'phalanx-intermediate', 'phalanx-distal', 'tip'].map((p) => `${f}-finger-${p}`);
  const joints = ['wrist', 'thumb-metacarpal', 'thumb-phalanx-proximal', 'thumb-phalanx-distal', 'thumb-tip', ...['index', 'middle', 'ring', 'pinky'].flatMap(finger)];
  // Joint i of a hand at x: a straight hand along -Z, 2 cm for each joint, 8 mm thick.
  window.makeHand = (x, missing) => new Map(joints.filter((n) => n !== missing).map((n) => [n, { joint: joints.indexOf(n), x }]));
  class Session extends EventTarget {
    constructor(mode) {
      super(); this.mode = mode; this.renderState = {}; this.inputSources = [];
      if (!how.plain) this.environmentBlendMode = mode === 'immersive-ar' ? 'alpha-blend' : 'opaque';
      if (mode === 'immersive-ar' && how.probe !== undefined) this.requestLightProbe = () => { log('probe'); return how.probe ? Promise.resolve({ probe: 1 }) : Promise.reject(new DOMException('no', 'NotSupportedError')); };
    }
    updateRenderState(s) { log(`state ${Object.keys(s)}`); Object.assign(this.renderState, s); }
    requestReferenceSpace(type) { log(`space ${type}`); return type === how.space ? Promise.resolve({ type }) : Promise.reject(new Error('no ' + type)); }
    requestAnimationFrame(f) { log('asks for a frame'); this.next = f; }
    end() { log('end'); this.dispatchEvent(new Event('end')); return Promise.resolve(); }
    hold(event, source) { const e = new Event(event); e.inputSource = source; this.dispatchEvent(e); }
    show(poses, more = {}) {
      const f = this.next; this.next = null;
      f(1, { session: this, predictedDisplayTime: 1000, getViewerPose: (s) => { if (!s.type) log('no space'); return poses.viewer; }, getPose: (space) => poses.spaces.get(space) ?? null,
        getJointPose: (j) => j.x === undefined ? null : pose(j.x, 1.2, -0.3 - j.joint * 0.02, [0, 0, 0, 1], { radius: 0.008 }), ...more });
    }
  }
  window.XRWebGLLayer = class {
    constructor(session, gl, o) { log(`layer ${gl.constructor.name} ${JSON.stringify(o)}`); if (how.noLayer) throw new DOMException('no layer', 'InvalidStateError'); this.framebuffer = how.page ? null : gl.createFramebuffer(); }
    getViewport(v) { return { x: v.at, y: 0, width: 800 + v.at, height: 900 }; }
  };
  WebGL2RenderingContext.prototype.makeXRCompatible = how.compatible === null ? undefined : () => { log('compatible'); return how.compatible === false ? Promise.reject(new Error('another card')) : Promise.resolve(); };
  const xr = {
    isSessionSupported: how.silent ? undefined : (m) => { log(`can ${m}`); return m === 'immersive-ar' && how.vrOnly ? Promise.reject(new Error('no')) : Promise.resolve(m !== how.not); },
    requestSession: (m, o) => { log(`session ${m} ${JSON.stringify(o)}`); return how.refuse ? Promise.reject(new DOMException('the player said no', 'NotAllowedError')) : Promise.resolve(window.session = new Session(m)); },
  };
  Object.defineProperty(navigator, 'xr', { value: how.none ? undefined : xr });
  const proj = [1.5, 0, 0, 0, 0, 1.25, 0, 0, 0.125, -0.0625, -1.0002, -1, 0, 0, -0.20002, 0];
  window.eyes = [Object.assign(pose(-0.03, 1.6, 0), { projectionMatrix: proj, at: 0 }), Object.assign(pose(0.03, 1.6, 0), { projectionMatrix: new Float32Array(proj), at: 800 })];
};

const browser = await chromium.launch({ args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
const visits = [];
const visit = (...what) => visits.push(turn(...what));    // all at the same time
const turn = async (name, how, steps) => {
  const page = await browser.newPage();
  let result = `==== ${name}\n`;
  page.on('pageerror', (e) => { result += `page error ${e.message}\n`; });
  await page.addInitScript(play, { space: 'local-floor', ...how });
  await page.goto(`http://127.0.0.1:${server.address().port}/`);
  await page.waitForFunction(() => nemiLog.includes('ready'));
  for (const step of steps) {
    if (typeof step === 'function') await page.evaluate(step);
    else await page.evaluate((s) => Module.ccall('xrTest', null, ['string'], [s]), step);
    await page.waitForTimeout(step === 'loop' ? 300 : 30);
    result += `-- ${typeof step === 'string' ? step : ''}\n` + (await page.evaluate(() => nemiLog.splice(0))).map((l) => l + '\n').join('');
  }
  await page.close();
  return result;
};

const controllers = () => {
  const right = { handedness: 'right', targetRayMode: 'tracked-pointer', gripSpace: { g: 'R' }, targetRaySpace: { a: 'R' }, gamepad: { mapping: 'xr-standard', axes: [0, 0, 0.5, -0.8],
    buttons: [{ value: 0.7, pressed: false, touched: true }, { value: 1, pressed: true, touched: true }, { value: 0, pressed: false, touched: false }, { value: 0, pressed: true, touched: true }, { value: 1, pressed: true, touched: true }] } };
  const left = { handedness: 'left', targetRayMode: 'tracked-pointer', gripSpace: { g: 'L' }, targetRaySpace: { a: 'L' }, hand: makeHand(-0.2) };
  const gaze = { handedness: 'none', targetRayMode: 'gaze', targetRaySpace: { a: 'G' } };
  session.inputSources = [right, left, gaze];
  session.hold('selectstart', gaze);
  window.spaces = new Map([[right.gripSpace, pose(0.2, 1.1, -0.3)], [right.targetRaySpace, pose(0.2, 1.1, -0.35, [0, 0.38268343, 0, 0.92387953])], [left.gripSpace, pose(-0.2, 1.2, -0.3)],
    [left.targetRaySpace, pose(-0.2, 1.2, -0.3)], [gaze.targetRaySpace, pose(0, 1.6, 0)]]);
  session.show({ viewer: pose(0, 1.6, 0, [0, 0, 0, 1], { views: eyes }), spaces });
};
const room = () => {
  const tap = { handedness: 'none', targetRayMode: 'screen', targetRaySpace: { a: 'T' } };
  const square = (a, b, d) => [{ x: -a, y: 0, z: b }, { x: a, y: 0, z: b }, { x: a, y: 0, z: d }, { x: -a, y: 0, z: d }];
  window.floor = { orientation: 'horizontal', planeSpace: { p: 'F' }, polygon: square(1, -1, 1) };
  window.wall = { orientation: 'vertical', planeSpace: { p: 'W' }, polygon: square(0.5, 0.5, -0.5) };
  session.inputSources = [tap];
  session.hold('selectstart', tap);
  window.spaces = new Map([[tap.targetRaySpace, pose(0, 1.4, 0, [-0.38268343, 0, 0, 0.92387953])], [floor.planeSpace, pose(0, 0, -1)], [wall.planeSpace, pose(0, 1, -3, [0.70710678, 0, 0, 0.70710678])]]);
  window.light = { primaryLightIntensity: { x: 2, y: 1.8, z: 1.6 }, primaryLightDirection: { x: 0, y: 1, z: 0 } };
  session.show({ viewer: pose(0, 1.4, 0, [0, 0, 0, 1], { views: eyes.slice(0, 1) }), spaces }, { predictedDisplayTime: 5000, detectedPlanes: new Set([floor, wall]), getLightEstimate: () => light });
};
const odd = () => {    // what browsers leave out, and more of everything than there is a place for
  const [right, left] = session.inputSources;
  session.hold('squeezestart', right); session.hold('selectstart', right); session.hold('selectend', session.inputSources[2]);
  const many = { handedness: 'right', targetRayMode: 'transient-pointer', gripSpace: { g: 'far' }, targetRaySpace: null, gamepad: { mapping: 'xr-standard', axes: [1, 2, 3, 4, 5, 6], buttons: Array.from({ length: 12 }, (_, i) => ({ value: i / 12, pressed: i % 2 === 0, touched: i % 3 === 0 })) } };
  const old = { handedness: 'left', targetRayMode: 'new-one', targetRaySpace: left.targetRaySpace, gamepad: { mapping: '', axes: [1], buttons: [] }, hand: makeHand(0.4, 'ring-finger-tip') };
  session.inputSources = [right, left, many, old, many, many, many, many, many];
  session.show({ viewer: null, spaces }, { predictedDisplayTime: 1016.5 });
  session.hold('squeezeend', right); session.hold('selectend', right);
  session.show({ viewer: pose(1, 2, 3, [0.5, 0.5, 0.5, 0.5], { views: [...eyes, ...eyes, ...eyes] }), spaces }, { predictedDisplayTime: undefined, getJointPose: undefined });
};
const more = () => {
  const p = { viewer: pose(0, 1.4, 0, [0, 0, 0, 1], { views: [], emulatedPosition: true }), spaces };
  const big = { orientation: 'horizontal', planeSpace: { p: 'B' }, polygon: Array.from({ length: 90 }, (_, i) => ({ x: i, y: 0, z: -i })) }, bare = { planeSpace: { p: 'N' } }, lost = { planeSpace: { p: 'lost' }, polygon: [] };
  spaces.set(big.planeSpace, pose(1, 2, 3)); spaces.set(bare.planeSpace, pose(3, 2, 1));
  session.show(p, { detectedPlanes: new Set([lost, wall, big, bare, floor]), getLightEstimate: () => ({}) });
  session.show({ ...p, viewer: null }, { getLightEstimate: () => null });
  session.show(p, { getLightEstimate: () => ({ primaryLightIntensity: { x: 0, y: 0, z: 0 }, primaryLightDirection: { x: 0.1, y: -0.5, z: 0.25 } }) });
  session.show(p, {});
};
visit('headset', {}, ['vr', 'open', 'open', 'loop', 'vr', 'loop', controllers, odd, 'end', 'loop', 'end', 'vr', () => session.show({ viewer: null, spaces: new Map() }), 'end', () => session.show({ viewer: null, spaces: new Map() })]);
visit('phone', { probe: true }, ['open', 'ar', room, more, () => session.end(), 'open', 'ar', room, 'end']);
visit('phone without light', { probe: false, not: 'immersive-vr' }, ['open', 'vr', 'ar', room]);
visit('no floor', { space: 'local', vrOnly: true }, ['open', 'ar', 'vr', controllers]);
visit('no place at all', { space: 'none' }, ['open', 'vr', 'open']);
visit('old browser', { plain: true, compatible: null, page: true }, ['open', 'vr', controllers]);
visit('another card', { compatible: false }, ['open', 'vr', 'open']);
visit('no layer', { noLayer: true }, ['open', 'vr', 'open']);
visit('refused', { refuse: true }, ['open', 'vr', 'open', 'ar']);
visit('silent', { silent: true }, ['open', 'open', 'vr']);
visit('no WebXR', { none: true }, ['open', 'vr', 'end']);
const result = (await Promise.all(visits)).join('');
await browser.close();
server.close();
if (process.argv.includes('--print')) { process.stdout.write(result); process.exit(0); }
const rows = [...result.matchAll(/^frame \d+: (.*)$/gm)].map((m) => m[1].split(' ').map((x) => Math.fround(Number(x))));
const kept = JSON.stringify({ generator: 'tests/web/xr/run.mjs', vr: rows[0], ar: rows.find((r) => r[3] === 2) }) + '\n';
const file = new URL('../../xr/fixtures/webxr_frames.json', import.meta.url);
if (process.argv.includes('--write')) writeFileSync(file, kept);
const wanted = readFileSync(new URL('./wanted.txt', import.meta.url), 'utf8').split('\n'), got = result.split('\n');
let wrong = readFileSync(file, 'utf8').replace(/\r\n/g, '\n') === kept ? 0 : (console.error('tests/xr/fixtures/webxr_frames.json is out of date: run with --write'), 1);
for (let i = 0; i < Math.max(wanted.length, got.length); i++) if (wanted[i] !== got[i] && ++wrong < 20) console.error(`line ${i + 1}: wanted ${wanted[i]?.slice(0, 300)}\n        got ${got[i]?.slice(0, 300)}`);
console.log(`WebXR: ${wanted.length - 1} lines, ${wrong} wrong`);
process.exit(wrong ? 1 : 0);
