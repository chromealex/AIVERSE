// The player of page.cpp. Usage: node run.mjs <build-dir> [--print]
import http from 'node:http';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
const { chromium } = createRequire(import.meta.url)('playwright');
const dir = path.resolve(process.argv[2] ?? '.');
const loud = process.argv.includes('--print');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const server = http.createServer((req, res) => {
  const at = req.url.split('?')[0];
  try { const body = readFileSync(path.join(dir, path.basename(at) || 'index.html')); res.writeHead(200, { 'content-type': types[path.extname(at)] ?? 'text/html' }); res.end(body); } catch { res.writeHead(404); res.end(); }
});
await new Promise((r) => server.listen(0, '127.0.0.1', r));
const url = `http://127.0.0.1:${server.address().port}/index.html`;
const browser = await chromium.launch();
let result = '';

async function visit(name, options, steps) {
  const context = options.context ?? await browser.newContext({ viewport: { width: 800, height: 600 }, ...options });
  const page = await context.newPage();
  const warnings = [];
  page.on('console', (m) => warnings.push(m.text().replace(/127\.0\.0\.1:\d+/g, 'host')));
  page.on('pageerror', (e) => warnings.push('page error: ' + e.message));
  await page.goto(url + (options.query ?? ''));
  await page.waitForFunction(() => window.nemiReady, null, { timeout: 20000 });
  const log = [];
  const pause = (ms = 60) => page.waitForTimeout(ms);
  const tell = async (what, wait) => {
    await pause(wait);
    const lines = await page.evaluate(() => nemiLog.splice(0));
    log.push(`-- ${what}`, ...lines);
  };
  const ask = async (what, wait) => { await page.evaluate((w) => Module.ccall('nemiTest', null, ['string'], [w]), what); await tell(what, wait); };
  await tell('start');
  await steps({ page, ask, tell, pause, context });
  if (loud) console.error(`${name}: ${warnings.join('\n')}`);
  result += `==== ${name}\n${log.join('\n')}\nwarnings ${warnings.filter((w) => /page error|\[web\]|plugin|saving|IDBFS/.test(w)).length}\n`;
  if (!options.keep) await context.close();
  return context;
}

const kept = await visit('computer', { keep: true }, async ({ page, ask, tell }) => {
  await ask('size');
  await page.mouse.move(100, 100); await page.mouse.move(130.7, 90.2); await tell('move');
  for (const button of ['left', 'right', 'middle']) { await page.mouse.down({ button }); await page.mouse.up({ button }); }
  await tell('buttons');
  await page.keyboard.down('Shift'); await page.mouse.down(); await page.mouse.move(700, 500); await page.mouse.up(); await page.keyboard.up('Shift');
  await tell('drag out');
  await page.mouse.move(100, 100); await page.mouse.wheel(30, -120); await tell('wheel');
  await page.evaluate(() => { const e = new WheelEvent('wheel', { deltaX: 1, deltaY: 3, deltaMode: 1, clientX: 60, clientY: 70, cancelable: true }); document.querySelector('#canvas').dispatchEvent(e); nemiLog.push('stopped ' + e.defaultPrevented); });
  await tell('wheel of lines');
  for (const key of ['a', 'Z', 'Digit5', 'Space', 'Enter', 'Tab', 'Backspace', 'ArrowLeft', 'F5', 'Escape', 'Shift+Slash']) { await page.keyboard.press(key); await tell(key, 20); }
  const press = (init) => page.evaluate((i) => { for (const t of ['keydown', 'keyup']) { const e = new KeyboardEvent(t, { cancelable: true, ...i }); window.dispatchEvent(e); nemiLog.push(`${t} stopped ${e.defaultPrevented}`); } }, init);
  await press({ code: 'KeyF', key: 'ф', repeat: true }); await tell('russian letter');
  await press({ code: 'KeyF', key: '😀' }); await tell('picture letter');
  await press({ code: 'KeyE', key: 'Dead' }); await tell('dead key');
  await press({ code: 'KeyR', key: 'r', ctrlKey: true }); await tell('command');
  await press({ code: 'KeyV', key: 'v', metaKey: true, shiftKey: true }); await tell('paste key');
  const paste = (text) => page.evaluate((t) => { const d = new DataTransfer(); d.setData('text', t); const e = new ClipboardEvent('paste', { clipboardData: d, cancelable: true, bubbles: true }); document.dispatchEvent(e); nemiLog.push('stopped ' + e.defaultPrevented); }, text);
  await paste('буфер €😀'); await tell('paste'); await ask('clip');
  await press({ code: 'NumpadAdd', key: '+' }); await tell('unknown code');
  for (const what of ['copy', 'clip', 'open', 'title', 'pointer']) await ask(what);
  await page.evaluate(() => nemiLog.push(document.title, Module.canvas.style.cursor)); await tell('page');
  await ask('no pointer'); await page.evaluate(() => nemiLog.push('[' + Module.canvas.style.cursor + ']')); await tell('page');
  await ask('locked'); await page.mouse.click(100, 100); await tell('click'); await ask('lock', 200); await ask('locked'); await ask('unlock', 200); await ask('locked');
  await ask('plugins', 200);
  await page.evaluate(() => { NemiPlugins.emit('shop', 'bought', { id: 7 }); NemiPlugins.emit('shop', 'bare'); }); await tell('news');
  for (const what of ['pads', 'haptics', 'speech']) await ask(what);
  await page.setViewportSize({ width: 900, height: 700 }); await tell('resize');
  await page.evaluate(() => { Module.canvas.style.width = '300px'; }); await tell('canvas changes', 120); await ask('size');
  for (const what of ['small', 'budget', 'free']) { await ask(what); await page.evaluate((w) => { Module.canvas.style.width = w; }, { small: '310px', budget: '320px', free: '330px' }[what]); await tell('again', 120); await ask('size'); }
  await ask('type'); await page.evaluate(() => nemiLog.push(document.activeElement.tagName)); await tell('focus');
  await ask('save', 300);
});
await visit('computer again', { context: kept }, async ({ ask }) => { await ask('size'); });

await visit('phone', { viewport: { width: 390, height: 700 }, hasTouch: true, isMobile: true, deviceScaleFactor: 3 }, async ({ page, ask, tell }) => {
  await ask('size');
  await page.touchscreen.tap(100.6, 120.4); await tell('tap');
  await page.evaluate(() => {
    const c = document.querySelector('#canvas'), t = (identifier, clientX, clientY) => new Touch({ identifier, target: c, clientX, clientY });
    const a = t(7, 50, 60), b = t(3, 80.9, 90.9);
    for (const [type, now, changed] of [['touchstart', [a, b], [a, b]], ['touchmove', [a, b], [b]], ['touchcancel', [a], [b]], ['touchend', [], [a]]]) {
      const e = new TouchEvent(type, { touches: now, targetTouches: now, changedTouches: changed, cancelable: true }); c.dispatchEvent(e); nemiLog.push(type + ' stopped ' + e.defaultPrevented);
    }
  });
  await tell('two fingers');
  await ask('size');
  await ask('type'); 
  const field = () => page.evaluate(() => { const f = document.activeElement, r = f.getBoundingClientRect(); nemiLog.push(`${f.tagName} ${[r.left, r.top, r.width, r.height]} '${f.value}' ${f.selectionStart} ${[...f.attributes].map((a) => a.name).filter((n) => n !== 'id' && n !== 'style').join()}`); });
  await field(); await tell('field');
  await page.keyboard.press('b'); await page.keyboard.press('Backspace'); await page.keyboard.press('ArrowLeft'); await page.keyboard.press('Enter'); await field(); await tell('typed');
  await page.keyboard.insertText('слово 😀'); await field(); await tell('word');
  await page.evaluate(() => { const f = document.activeElement; const e = (t, i) => f.dispatchEvent(new InputEvent(t, i));
    f.value = ' かな'; e('input', { isComposing: true }); nemiLog.push('composing ' + f.value); f.dispatchEvent(new CompositionEvent('compositionend')); nemiLog.push('after ' + f.value); });
  await tell('composition');
  await page.evaluate(() => { Object.defineProperty(visualViewport, 'height', { value: innerHeight - 250, configurable: true }); visualViewport.dispatchEvent(new Event('resize')); }); await tell('keyboard up');
  await ask('type'); await field(); await tell('again');
  await ask('stop typing'); await page.evaluate(() => nemiLog.push(document.activeElement.tagName)); await tell('focus');
  await ask('type'); await page.evaluate(() => document.activeElement.blur()); await tell('closed by the player');
  await page.touchscreen.tap(100, 120); await tell('tap');
  await ask('full', 300); await ask('is full'); await ask('window', 300); await ask('is full');
  await page.keyboard.press('F11'); await tell('F11', 300); await ask('is full');
});

for (const locale of ['ru-RU', 'en-US']) await visit('graphics lost ' + locale, { locale }, async ({ page, tell }) => {
  await page.evaluate(() => { window.lose = Module.canvas.getContext('webgl2').getExtension('WEBGL_lose_context'); lose.loseContext(); }); await tell('lost', 500);
  await tell('nothing yet', 1000);
  const notice = () => page.evaluate(() => { const d = document.querySelector('[role=alert]'); nemiLog.push(d ? d.id + ' ' + d.innerText.replace(/\n+/g, '|') + ' ' + d.style.cssText + ' ' + [...d.querySelectorAll('*')].map((e) => e.tagName + e.style.cssText).join() : 'no notice'); });
  await notice(); await tell('notice');
  await page.waitForSelector('[role=alert]', { timeout: 8000 }); await notice(); await tell('notice');
  await page.evaluate(() => lose.restoreContext()); await tell('back', 300); await notice(); await tell('notice');
});

await visit('WebGPU', { query: '?gfx=WebGPU&map=3' }, async ({ page, ask, tell }) => {
  await ask('size');
  await Promise.all([page.waitForURL(/webgl2/), page.evaluate(() => Module.ccall('nemiTest', null, ['string'], ['lose']))]);
  await page.waitForFunction(() => window.nemiReady); await page.evaluate(() => nemiLog.push(location.search)); await tell('again');
});

await browser.close();
server.close();
server.closeAllConnections();
if (loud) { process.stdout.write(result); process.exit(0); }
const wanted = readFileSync(new URL('./wanted.txt', import.meta.url), 'utf8').split('\n'), got = result.split('\n');
let wrong = 0;
for (let i = 0; i < Math.max(wanted.length, got.length); i++) if (wanted[i] !== got[i] && ++wrong < 20) console.error(`line ${i + 1}: wanted ${wanted[i]}\n        got ${got[i]}`);
console.log(`page of a web game: ${wanted.length - 1} lines, ${wrong} wrong`);
process.exit(wrong ? 1 : 0);
