// Manual check: runs the real FRAME_BOOTSTRAP in a sandboxed srcdoc frame (Chromium) and checks ready + a module throw.
// node tests/studio_plugins/sandbox_frame_chromium.cjs apps/studio-web/src/pluginSandbox.ts
const { chromium } = require('playwright');
const fs = require('fs');
const src = fs.readFileSync(process.argv[2], 'utf8');
const boot = eval('`' + src.split('export const FRAME_BOOTSTRAP = `')[1].split('`;\n')[0] + '`');
(async () => {
  const b = await chromium.launch(); const p = await b.newPage();
  await p.setContent('<body></body>');
  const r = await p.evaluate(async boot => {
    const run = script => new Promise(res => {
      const f = document.createElement('iframe'); f.sandbox = 'allow-scripts'; f.srcdoc = boot;
      addEventListener('message', e => { if (e.source === f.contentWindow && /ready|error/.test(e.data.type)) res(e.data.type + ' ' + (e.data.error || '')); });
      f.onload = () => f.contentWindow.postMessage({ type: 'aiverse-plugin-init', token: 't', plugin: { id: 'x' }, locale: 'ru', mode: 'background', script }, '*');
      document.body.appendChild(f);
    });
    return [await run('export function activate(s){ s.log.info("é ✓"); }'), await run('let n=0; export function activate(){ throw new Error("boom"); }')];
  }, boot);
  console.log(JSON.stringify(r)); await b.close();
})();
