// The page of video.cpp: it plays the codecs and the cameras of a browser and tells what it was asked. Usage: node run.mjs <build-dir> [--print]
import http from 'node:http';
import { readFileSync } from 'node:fs';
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
  window.refuse = window.bad = window.trouble = false;
  const log = (s) => nemiLog.push(s);
  const sum = (bytes) => { let h = 2166136261; for (const b of new Uint8Array(bytes.buffer ?? bytes, bytes.byteOffset ?? 0, bytes.byteLength)) h = Math.imul(h ^ b, 16777619) >>> 0; return h.toString(16); };
  const plain = (o) => JSON.stringify(o, (k, v) => v instanceof ArrayBuffer || ArrayBuffer.isView(v) ? `${v.constructor.name} ${v.byteLength} ${sum(v)}` : v);
  console.warn = (...a) => log('warn ' + a.join(' '));
  const played = (name, answer) => class {
    static isConfigSupported(c) {
      log(`${name} can ${plain(c)}`);
      if (how.never) return new Promise(() => {});
      if (how.no?.includes(name)) return Promise.reject(new TypeError('no'));
      return Promise.resolve({ supported: !how.not?.includes(name) });
    }
    constructor(ends) { this.ends = ends; this.state = 'unconfigured'; this.work = []; log(`new ${name} ${Object.keys(ends)}`); window.last = this; (window.all ??= {})[name] = this; }
    configure(c) { log(`${name} configure ${plain(c)}`); if (window.refuse) throw new DOMException('no such thing', 'NotSupportedError'); this.setup = c; this.state = 'configured'; this.first = true; }
    out(n = 1) { for (; n > 0 && this.work.length; n--) answer(this, this.work.shift()); }
    fall() { this.state = 'closed'; this.ends.error(new DOMException('it broke', 'EncodingError')); }
    flush() { log(`${name} flush ${this.work.length}`); if (window.bad) return Promise.reject(new Error('bad')); return new Promise((r) => { this.done = () => { this.out(1e9); r(); }; }); }
    reset() { log(`${name} reset`); if (window.refuse) throw new Error('closed'); this.work = []; this.state = 'unconfigured'; }
    close() { log(`${name} close`); if (this.state === 'closed') throw new DOMException('closed', 'InvalidStateError'); this.state = 'closed'; }
  };
  const chunk = (data, timestamp, duration, type) => ({ byteLength: data.length, copyTo: (to) => to.set(data), timestamp, duration, type });
  const about = (one) => {
    if (!one.first) return how.bare ? undefined : {};
    one.first = false;
    const record = new Uint8Array([9, 1, 2, 3, 4, 5, 9]);
    return { decoderConfig: { description: how.view ? record : record.slice(1, 6).buffer } };
  };
  class Encoder extends played('VideoEncoder', (one, w) => one.ends.output(chunk(Uint8Array.from({ length: 5 + w.n }, (_, i) => i * 3 + w.n), w.timestamp, w.duration, w.key ? 'key' : 'delta'), about(one))) {
    encode(frame, o) {
      log(`picture ${frame.format} ${frame.codedWidth}x${frame.codedHeight} at ${frame.timestamp} for ${frame.duration} ${plain(frame.colorSpace.toJSON())} ${plain(o)}`);
      if (window.refuse) throw new TypeError('no more');
      this.n = (this.n ?? 0) + 1;
      const w = { n: this.n, timestamp: frame.timestamp, duration: frame.duration, key: o.keyFrame }, to = new Uint8Array(frame.allocationSize()), at = nemiLog.push('') - 1;
      const copy = frame.clone(); copy.copyTo(to).then(() => { nemiLog[at] = 'bytes ' + sum(to); copy.close(); });
      this.work.push(w);
    }
  }
  class Sound extends played('AudioEncoder', (one, w) => one.ends.output(chunk(Uint8Array.from({ length: 7 }, (_, i) => i + w.n), w.timestamp, how.bare ? null : 21333, 'key'), about(one))) {
    encode(data) {
      const to = new Float32Array(data.numberOfFrames * data.numberOfChannels); data.copyTo(to, { planeIndex: 0 });
      log(`sound ${data.format} ${data.sampleRate} ${data.numberOfChannels} x ${data.numberOfFrames} at ${data.timestamp} ${sum(to)}`);
      if (window.refuse) throw new TypeError('no more');
      this.n = (this.n ?? 0) + 1;
      this.work.push({ n: this.n, timestamp: data.timestamp });
    }
  }
  const paint = (w, h, seed) => Uint8ClampedArray.from({ length: w * h * 4 }, (_, i) => i % 4 === 3 ? 255 : (i * 37 + seed * 11) & 255);
  class Decoder extends played('VideoDecoder', (one, w) => {
    const width = w.data[5] % 2 ? 24 : 16, height = 10;
    one.ends.output(new VideoFrame(paint(width, height, w.data[6]), { format: 'RGBA', codedWidth: width, codedHeight: height, timestamp: w.timestamp, ...(how.bare ? {} : { duration: w.duration }) }));
  }) {
    decode(c) {
      const data = new Uint8Array(c.byteLength); c.copyTo(data);
      log(`chunk ${c.type} ${c.byteLength} bytes ${sum(data)} at ${c.timestamp} for ${c.duration}`);
      if (window.refuse) throw new TypeError('no more');
      this.work.push({ data, timestamp: c.timestamp, duration: c.duration });
    }
  }
  window.VideoEncoder = how.old ? undefined : Encoder;
  window.AudioEncoder = how.old ? undefined : Sound;
  window.VideoDecoder = how.old ? undefined : Decoder;
  if (how.old) delete window.OffscreenCanvas;

  // cameras: a canvas that streams
  const track = MediaStreamTrack.prototype.stop;
  MediaStreamTrack.prototype.stop = function () { log(`track stops`); return track.call(this); };
  const make = document.createElement;
  document.createElement = function (kind) { const e = make.call(this, kind); if (kind === 'video') { window.video = e; if (how.old) Object.defineProperty(e, 'requestVideoFrameCallback', { value: undefined }); } return e; };
  if (how.old) delete HTMLVideoElement.prototype.requestVideoFrameCallback;
  const device = (deviceId, kind, label, faces) => ({ deviceId, kind, label, ...(faces === undefined ? {} : { getCapabilities: () => { if (faces === null) throw new Error('no'); return { facingMode: faces }; } }) });
  const media = {
    getUserMedia(what) {
      log(`camera wish ${plain(what)}`);
      if (window.trouble) return Promise.reject(window.trouble === 'nothing' ? undefined : new DOMException('no', window.trouble));
      return new Promise((r) => { window.give = () => { window.tv = make.call(document, 'canvas'); tv.width = 32; tv.height = 20; window.pen = tv.getContext('2d'); pen.fillStyle = '#204060'; pen.fillRect(0, 0, 32, 20); r(tv.captureStream(0)); }; });
    },
    enumerateDevices() {
      log('cameras asked');
      if (window.trouble) return Promise.reject(new Error('no'));
      return Promise.resolve([device('mic', 'audioinput', 'Mic'), device('a1', 'videoinput', 'Лицо', ['user']), device('b2', 'videoinput', '', ['environment', 'user']), device('c3', 'videoinput', 'Plain'), device('d4', 'videoinput', 'Broken', null), device('e5', 'videoinput', 'Empty', [])]);
    },
  };
  Object.defineProperty(navigator, 'mediaDevices', { value: how.old ? undefined : media });
  window.Module = { print: log, printErr: (s) => log('error ' + s) };
};

const browser = await chromium.launch({ args: ['--autoplay-policy=no-user-gesture-required'] });
const visits = [];
const visit = (...what) => visits.push(turn(...what));    // all at the same time
const turn = async (name, how, steps) => {
  let result = '';
  const page = await browser.newPage();
  page.on('pageerror', (e) => { result += `page error ${e.message}\n`; });
  await page.addInitScript(play, how);
  result += `==== ${name}\n`;
  await page.goto(`http://127.0.0.1:${server.address().port}/`);
  await page.waitForFunction(() => nemiLog.includes('ready'));
  const tell = async () => { await page.waitForTimeout(30); result += (await page.evaluate(() => nemiLog.splice(0))).map((l) => l + '\n').join(''); };
  await tell();
  for (const step of steps) {
    result += `-- ${step}\n`;
    if (typeof step === 'function') await page.evaluate(step);
    else if (step.startsWith('trouble')) await page.evaluate((s) => { trouble = s; }, step.slice(8));
    else await page.evaluate((s) => Module.ccall('videoTest', null, ['string'], [s]), step);
    await tell();
  }
  await page.close();
  return result;
};

const recording = [
  'pictures 16 12 30 1 500 4', 'state', 'picture 0 33333', 'picture 33333 33333', () => all.VideoEncoder.out(), 'state', 'picture 66666 33333', 'picture 99999 33333', 'picture 133333 33333',
  () => all.VideoEncoder.out(2), 'picture 400000 33333', 'state', 'picture 420000 1000 8 8', 'sound 48000 2', 'state', 'samples 2048', 'samples 2048', 'samples 3', 'samples 0', 'state', () => all.AudioEncoder.out(), 'state',
  'finish', 'state', () => { all.VideoEncoder.done(); all.AudioEncoder.done(); }, 'state', 'drop',
];
visit('recording', {}, recording);
visit('recording, other browser', { bare: true, view: true }, recording);
visit('sizes', {}, ['pictures 1280 720 30 1 8000 60', 'pictures 1920 1080 30 1 8000 60', 'pictures 1920 1080 60 1 50 0', 'pictures 1280 720 60000 1001 8000 60', 'pictures 320 180 0 0 8000 1', 'sound 44100 1', 'samples 441', 'samples 441', 'samples 441', 'state', 'drop']);
visit('no codecs', { old: true }, ['pictures 16 12 30 1 500 4', 'sound 48000 2', 'movie 16 10', 'camera 640 480 30', 'look', 'look', 'cameras', 'cameras', 'away']);
visit('not supported', { not: ['VideoEncoder'], no: ['AudioEncoder'] }, ['pictures 16 12 30 1 500 4', 'sound 48000 2']);
visit('no answer', { never: true }, ['pictures 16 12 30 1 500 4', 'sound 48000 2', 'picture 0 33333', () => all.VideoEncoder.fall(), 'state', 'picture 1 2', 'finish', 'samples 20', () => all.AudioEncoder.fall(), 'state', 'samples 20', 'finish', 'drop']);
visit('refusals', {}, [() => { refuse = true; }, 'pictures 16 12 30 1 500 4', 'sound 48000 2', 'movie 16 10', () => { refuse = false; }, 'pictures 16 12 30 1 500 4', 'sound 48000 2', () => { refuse = true; }, 'picture 0 5', 'samples 20', 'state', 'finish', 'drop',
  () => { refuse = false; bad = true; }, 'pictures 16 12 30 1 500 4', 'sound 48000 2', 'picture 0 5', 'samples 8', 'finish', 'state', 'drop']);
const film = ['movie 16 10 1', 'movie 16 10', 'sample 101 20 0 40000', 'sample 65 21 40000 40000', 'state', () => all.VideoDecoder.out(), 'state', 'sample 65 30 80000 40000', () => all.VideoDecoder.out(5), 'state', 'sample 1 9 120000 40000', 'flush', 'state', () => all.VideoDecoder.done(), 'state',
  'sample 101 20 0 40000', 'sample 1 21 1 40000', () => all.VideoDecoder.out(), 'reset', 'state', 'sample 101 20 7 40000', () => all.VideoDecoder.out(), 'state', () => { bad = true; }, 'sample 1 5 3 4', 'flush', 'state', () => { refuse = true; }, 'sample 1 5 3 4', 'sample 1 5 3 4', 'state', 'flush', 'reset', 'state', () => { refuse = false; }, 'reset', 'sample 101 20 7 40000', () => all.VideoDecoder.out(), 'drop',
  'movie 16 10', 'sample 101 20 7 40000', () => all.VideoDecoder.fall(), 'state', 'sample 101 20 7 40000', 'drop'];
visit('movie', {}, film);
visit('movie without lengths', { bare: true }, film);
const shoot = () => new Promise((r) => { pen.fillStyle = '#a0c0e0'; pen.fillRect(4, 4, 9, 9); video.srcObject.getVideoTracks()[0].requestFrame(); setTimeout(r, 300); });
visit('camera', {}, ['cameras', 'cameras', 'camera 640 480 30', 'look', () => { give(); return new Promise((r) => setTimeout(r, 300)); }, shoot, () => { nemiLog.push(`video ${video.muted} ${video.playsInline} ${video.autoplay} ${video.srcObject.constructor.name}`); }, 'look', 'look', shoot, 'look', 'look', 'away', () => { nemiLog.push(`video ${video.srcObject}`); },
  'camera 320 240 0 b2', 'away', () => give(), 'cameras', () => { trouble = 'x'; }, 'cameras', () => { trouble = ''; }, 'cameras', 'cameras',
  ...['NotAllowedError', 'SecurityError', 'NotFoundError', 'OverconstrainedError', 'AbortError', 'nothing'].flatMap((t) => [t, 'camera 640 480 30', 'look', 'look', 'away']).map((t) => /Error|nothing/.test(t) ? `trouble ${t}` : t)]);
const result = (await Promise.all(visits)).join('');
await browser.close();
server.close();
if (process.argv.includes('--print')) { process.stdout.write(result); process.exit(0); }
const wanted = readFileSync(new URL('./wanted.txt', import.meta.url), 'utf8').split('\n'), got = result.split('\n');
let wrong = 0;
for (let i = 0; i < Math.max(wanted.length, got.length); i++) if (wanted[i] !== got[i] && ++wrong < 20) console.error(`line ${i + 1}: wanted ${wanted[i]}\n        got ${got[i]}`);
console.log(`codecs and cameras of the web: ${wanted.length - 1} lines, ${wrong} wrong`);
process.exit(wrong ? 1 : 0);
