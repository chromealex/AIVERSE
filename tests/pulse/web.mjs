// Real HTML5 game built with -DAIVERSE_WEB_PRE_JS="$PWD/tests/pulse/web-pre.js".
// node tests/pulse/web.mjs build/web web-pulse-smoke
import {chromium} from 'playwright';
import {execFileSync} from 'node:child_process';
import fs from 'node:fs';
import http from 'node:http';
import path from 'node:path';
import {fileURLToPath} from 'node:url';

const analyzer = fileURLToPath(new URL('../../tools/pulse/analyze.py', import.meta.url));
const root = path.resolve(process.argv[2] || 'build/web');
const out = path.resolve(process.argv[3] || 'web-pulse-smoke');
const resources = new Map([
  ['/index.html', 'text/html'], ['/index.js', 'text/javascript'],
  ['/index.wasm', 'application/wasm'], ['/index.data', 'application/octet-stream'],
]);
const server = http.createServer((req, res) => {
  const name = new URL(req.url, 'http://localhost').pathname;
  if (name === '/favicon.ico') return res.writeHead(204).end();
  if (!resources.has(name)) return res.writeHead(404).end();
  const file = path.join(root, name.slice(1));
  if (!fs.existsSync(file) || !fs.lstatSync(file).isFile()) return res.writeHead(404).end();
  res.writeHead(200, {'Content-Type': resources.get(name)});
  fs.createReadStream(file).on('error', () => res.destroy()).pipe(res);
});

let stage = 'setup';
let browser;
try {
  fs.mkdirSync(out, {mode: 0o700});
  await new Promise((resolve, reject) => {
    server.once('error', reject);
    server.listen(0, '127.0.0.1', resolve);
  });
  const url = 'http://127.0.0.1:' + server.address().port + '/index.html?map=0&spectate';
  stage = 'launch';
  browser = await chromium.launch({args: [
    '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist',
  ]});
  const context = await browser.newContext({viewport: {width: 640, height: 380}});
  let identity;
  for (const visit of ['cold', 'repeat']) {
    stage = visit + ' startup';
    const page = await context.newPage();
    let ready = false;
    let failed = false;
    page.on('pageerror', () => { failed = true; });
    page.on('requestfailed', () => { failed = true; });
    page.on('console', message => {
      const text = message.text();
      if (text.includes('[pulse] web capture ready')) ready = true;
      // Emscripten forwards routine engine stderr messages to console.error.
      if (message.type() === 'error' && !ready &&
          (!/^\[[\w./:-]+\]\s|^warning:\s/i.test(text) ||
           /error|fail|abort|exception|assert|panic|fatal|crash|invalid/i.test(text))) failed = true;
    });
    await page.goto(url, {waitUntil: 'domcontentloaded', timeout: 90000});
    stage = visit + ' capture completion';
    const deadline = Date.now() + 240000;
    while (!ready && !failed && Date.now() < deadline) await page.waitForTimeout(250);
    if (!ready || failed) throw new Error();
    stage = visit + ' WebGL2 and MEMFS';
    const trace = await page.evaluate(() => {
      const gl = document.getElementById('canvas').getContext('webgl2');
      if (!gl || gl.isContextLost() || getComputedStyle(document.getElementById('status')).display !== 'none')
        throw new Error();
      return window.readPulseTestCapture();
    });
    if (!trace.endsWith('\n')) throw new Error();
    stage = visit + ' measured map frames';
    const rows = trace.trimEnd().split('\n').map(line => JSON.parse(line));
    const frames = rows.filter(f => 'f' in f && !f.startup);
    if (frames.length !== 16 || frames.some((f, index) =>
      f.f !== frames[0].f + index || !(f.ms > 0) || f.ctx.region !== 'map.0' ||
      !Number.isInteger(f.ctx.tick) || f.ctx.events.includes('first_view') !== (index === 0) ||
      !Number.isFinite(f.s['platform.begin']) || !Number.isFinite(f.s['platform.end']))) throw new Error();
    stage = visit + ' analyzer';
    const report = JSON.parse(execFileSync('python3', ['-I', '-B', analyzer, '-'],
      {input: trace, encoding: 'utf8', timeout: 30000, stdio: ['pipe', 'pipe', 'pipe']}));
    if (report.summary.frames !== 16 || report.coverage.positionedFrames !== 16 ||
        report.mapRegion !== 'map.0' || !report.projectIdentity || !report.mapIdentity ||
        !report.hotspots.length || report.summary.peakMs !== Math.max(...frames.map(f => f.ms))) throw new Error();
    const key = report.projectIdentity + ':' + report.mapIdentity;
    if (identity && identity !== key) throw new Error();
    identity = key;
    stage = visit + ' rendered frame';
    const png = await page.screenshot({timeout: 90000});
    const colours = await page.evaluate(async encoded => {
      const img = new Image();
      img.src = 'data:image/png;base64,' + encoded;
      await img.decode();
      const canvas = document.createElement('canvas');
      canvas.width = canvas.height = 64;
      const ctx = canvas.getContext('2d');
      ctx.drawImage(img, 0, 0, 64, 64);
      return new Set(new Uint32Array(ctx.getImageData(0, 0, 64, 64).data.buffer)).size;
    }, png.toString('base64'));
    if (colours < 32 || failed) throw new Error();
    fs.writeFileSync(path.join(out, visit + '.jsonl'), trace, {flag: 'wx'});
    fs.writeFileSync(path.join(out, visit + '.png'), png, {flag: 'wx'});
    fs.writeFileSync(path.join(out, visit + '.json'), JSON.stringify(report) + '\n', {flag: 'wx'});
    console.log(JSON.stringify({visit, frames: frames.length, colours, worstFrame: report.summary.worstFrame}));
    await page.close();
  }
} catch {
  console.error('PULSE browser check failed during ' + stage);
  process.exitCode = 1;
} finally {
  if (browser) await browser.close();
  server.close();
}
