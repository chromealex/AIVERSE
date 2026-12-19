#!/usr/bin/env node
// Reports what headless Chromium offers as a WebGPU adapter with the flags of chrome_flags.mjs, and fails with a
// readable reason when there is none. Used by CI before recording a pack (a page that silently falls back to
// WebGL2 records "misses this run: 0" and an empty pack) and to compare flag sets:
//
//   node tools/webgpu/probe_adapter.mjs [--platform linux|darwin|win32] [--chrome <a,b>] [--channel chrome]
//                                       [--require-device 1] [--allow-fallback 1]
//
// --platform: flag set to use (default: this machine). --chrome: extra flags without dashes (later flags win).
// Exit 0: an adapter and a device were obtained. Exit 1: none. A fallback (software) adapter counts only
// with --allow-fallback 1 or when it is the only one the page can get through the plain requestAdapter().
import http from 'node:http';
import { createRequire } from 'node:module';
import { chromeFlags } from './chrome_flags.mjs';

const args = Object.fromEntries(process.argv.slice(2).reduce((acc, v, i, a) => {
    if (v.startsWith('--')) acc.push([v.slice(2), a[i + 1] && !a[i + 1].startsWith('--') ? a[i + 1] : true]);
    return acc;
}, []));
const server = http.createServer((req, res) => {
    res.writeHead(200, { 'content-type': 'text/html' });
    res.end('<!doctype html><title>probe</title>');
}).listen(0);
await new Promise(r => server.once('listening', r));
const { chromium } = createRequire(import.meta.url)('playwright');
const flags = chromeFlags(args.platform || process.platform, args.chrome);
const browser = await chromium.launch({ channel: args.channel, args: flags });
console.log('browser:', browser.version(), '| flags:', flags.join(' '));
const tab = await browser.newPage();
const logs = [];
tab.on('console', m => logs.push(m.text()));
await tab.goto(`http://localhost:${server.address().port}/`);
const report = await tab.evaluate(async () => {
    const out = { gpu: !!navigator.gpu, secure: window.isSecureContext };
    if (!navigator.gpu) return out;
    const describe = async (opts) => {
        const r = {};
        try {
            const a = await navigator.gpu.requestAdapter(opts);
            if (!a) { r.adapter = null; return r; }
            const i = a.info || (a.requestAdapterInfo ? await a.requestAdapterInfo() : {});
            r.adapter = { vendor: i.vendor, architecture: i.architecture, device: i.device, description: i.description,
                          fallback: a.isFallbackAdapter === undefined ? (i.isFallbackAdapter ?? null) : a.isFallbackAdapter };
            try { const d = await a.requestDevice(); r.device = true; d.destroy(); } catch (e) { r.device = String(e); }
        } catch (e) { r.error = String(e); }
        return r;
    };
    out.default = await describe({ powerPreference: 'high-performance' });
    out.forced = await describe({ forceFallbackAdapter: true });
    return out;
}).catch(e => ({ error: String(e) }));
console.log(JSON.stringify(report, null, 1));
for (const l of logs.slice(0, 10)) console.log('  console:', l.slice(0, 300));
await browser.close().catch(() => {});
server.close();
const ok = report.default && report.default.adapter && report.default.device === true;
if (!ok) {
    console.error('probe_adapter: requestAdapter() returned no usable WebGPU adapter with these flags; the game page would fall back to WebGL2 ' +
                  '(forced fallback adapter: ' + (report.forced && report.forced.adapter ? 'available' : 'none') + ')');
    process.exit(1);
}
console.log('probe_adapter: ok (' + (report.default.adapter.description || report.default.adapter.architecture || report.default.adapter.vendor || 'adapter') + ')');
