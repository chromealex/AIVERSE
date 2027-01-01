// The server and the browser of network.cpp. Usage: node run.mjs <build-dir> [--print] [--calls: calls.fdg, only the
// calls of gRPC, built by build_calls.sh]
import http from 'node:http';
import crypto from 'node:crypto';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
const { chromium } = createRequire(import.meta.url)('playwright');
const dir = path.resolve(process.argv[2] ?? '.');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const big = Buffer.alloc(300000, 'the quick brown fox ');

const frameOf = (flag, body) => { const head = Buffer.alloc(5); head[0] = flag; head.writeUInt32BE(body.length, 1); return Buffer.concat([head, body]); };
const framesIn = (all) => { const out = []; for (let at = 0; at + 5 <= all.length;) { const n = all.readUInt32BE(at + 1); out.push([all[at], all.subarray(at + 5, at + 5 + n)]); at += 5 + n; } return out; };

const server = http.createServer((req, res) => {
  const chunks = [];
  req.on('data', (c) => chunks.push(c));
  req.on('end', () => {
    const body = Buffer.concat(chunks), at = req.url.split('?')[0];
    const send = (status, heads, text) => { res.writeHead(status, heads); res.end(text); };
    if (at === '/text') return send(200, { 'content-type': 'text/x-test', 'X-Two': 'one, two' }, 'hello');
    if (at === '/nothing') return send(204, {}, undefined);
    if (at === '/missing') return send(404, { 'content-type': 'text/plain' }, 'not here');
    if (at === '/moved') return send(302, { location: '/text' }, '');
    if (at === '/big') return send(200, { 'content-length': big.length }, big);
    if (at === '/slow') return void setTimeout(() => send(200, {}, 'late'), 3000);
    if (at === '/dead') return req.socket.destroy();
    if (at === '/echo') return send(200, { 'content-type': req.headers['content-type'] ?? 'none', 'x-echo': req.headers['x-echo'] ?? 'no', 'x-two': req.method }, body);
    if (at === '/pieces') {
      res.writeHead(200, {});
      let left = 6;
      const next = () => { if (!left--) return res.end(); res.write(big.subarray(0, 10000)); setTimeout(next, 10); };
      return next();
    }
    if (at === '/rpc/echo') {
      const parts = framesIn(body).map(([f, m]) => frameOf(f, m));
      parts.push(frameOf(0x80, Buffer.from(`grpc-status: 0\r\nx-heard: ${req.headers['x-token']}\r\n`)));
      return send(200, { 'content-type': 'application/grpc-web', 'x-first': 'yes' }, Buffer.concat(parts));
    }
    try { send(200, { 'content-type': types[path.extname(at)] ?? 'text/html' }, readFileSync(path.join(dir, path.basename(at) || 'index.html'))); } catch { send(404, {}, ''); }
  });
});

// Enough of RFC 6455 for whole messages of the browser.
server.on('upgrade', (req, socket) => {
  const accept = crypto.createHash('sha1').update(req.headers['sec-websocket-key'] + '258EAFA5-E914-47DA-95CA-C5AB0DC85B11').digest('base64');
  const protocol = req.headers['sec-websocket-protocol'];
  socket.write(`HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ${accept}\r\n${protocol ? `Sec-WebSocket-Protocol: ${protocol}\r\n` : ''}\r\n`);
  socket.on('error', () => {});
  const say = (op, body) => {
    const n = body.length, head = n < 126 ? Buffer.from([0x80 | op, n]) : n < 65536 ? Buffer.from([0x80 | op, 126, n >> 8, n & 255]) : Buffer.alloc(10);
    if (n >= 65536) { head[0] = 0x80 | op; head[1] = 127; head.writeBigUInt64BE(BigInt(n), 2); }
    socket.write(Buffer.concat([head, body]));
  };
  let room = Buffer.alloc(0), parts = [];
  const heard = (body) => {
    if (req.url === '/talk' || req.url === '/') {
      if (body.toString() === 'bye') { say(1, Buffer.from('a text is not for the engine')); say(8, Buffer.alloc(0)); return socket.end(); }
      return say(2, body);
    }
    if (req.url === '/rpc/cut') return socket.destroy();
    for (const [flag, m] of framesIn(body)) {
      if (flag === 0x80 && m.length) say(2, frameOf(0x80, Buffer.from(`x-heard: ${/x-token: ?(\w+)/.exec(m)?.[1]}\r\n`)));
      else if (flag === 0x80) say(2, frameOf(0x80, Buffer.from('grpc-status: 5\r\ngrpc-message: all%20said\r\n')));
      else say(2, frameOf(0, m));
    }
  };
  socket.on('data', (d) => {
    room = Buffer.concat([room, d]);
    for (;;) {
      if (room.length < 2) return;
      let n = room[1] & 127, at = 2;
      if (n === 126) { if (room.length < 4) return; n = room.readUInt16BE(2); at = 4; }
      else if (n === 127) { if (room.length < 10) return; n = Number(room.readBigUInt64BE(2)); at = 10; }
      if (room.length < at + 4 + n) return;
      const mask = room.subarray(at, at + 4), body = Buffer.from(room.subarray(at + 4, at + 4 + n)), op = room[0] & 15, last = room[0] & 128;
      for (let i = 0; i < n; i++) body[i] ^= mask[i & 3];
      room = room.subarray(at + 4 + n);
      if (op === 8) return socket.end();
      parts.push(body);
      if (last) { heard(Buffer.concat(parts)); parts = []; }
    }
  });
});

await new Promise((r) => server.listen(0, '127.0.0.1', r));
const browser = await chromium.launch();
const page = await browser.newPage();
const loud = process.argv.includes('--print');
page.on('console', (m) => { if (loud || m.text().startsWith('[web]')) console.error(m.text()); });
page.on('pageerror', (e) => console.error('page error: ' + e.message));
await page.goto(`http://127.0.0.1:${server.address().port}/index.html`);
const result = await page.waitForFunction(() => window.nemiResult, null, { timeout: 40000 }).then((h) => h.jsonValue());
await browser.close();
server.close();
server.closeAllConnections();
if (loud) { process.stdout.write(result); process.exit(0); }
let wanted = readFileSync(new URL('./wanted.txt', import.meta.url), 'utf8');
if (process.argv.includes('--calls')) wanted = ['dropped: ', ...wanted.split('\n').filter((l) => /^(rpc|stream|one over)/.test(l))].sort().join('\n') + '\n';
const [a, b] = [wanted, result].map((t) => t.split('\n'));
let wrong = 0;
for (let i = 0; i < Math.max(a.length, b.length); i++) if (a[i] !== b[i]) { wrong++; console.error(`wanted ${a[i]}\n   got ${b[i]}`); }
console.log(`network of the web: ${a.length - 1} cases, ${wrong} wrong`);
process.exit(wrong ? 1 : 0);
