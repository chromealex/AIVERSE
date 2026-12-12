import * as React from 'react';
import type { Disposable } from './contributions.ts';
import { methodAllowed } from './pluginPermissions.ts';

/**
 * Sandboxed plugins (P3). A sandboxed aiverse-studio-plugin-1 module runs in an opaque-origin frame
 * (`sandbox="allow-scripts"`): no access to Studio's page, storage or the native bridge. It talks to Studio only by
 * postMessage RPC, and every bridge call is checked against the permissions accepted at installation.
 *
 * Module contract:
 *   export function activate(studio)            // hidden background frame: menus, window registration
 *   export function mount(window, element, studio)  // one visible frame per open plugin window
 * `studio` in the frame: apiVersion, plugin, locale(), invoke(method, params), menus.add/override (background),
 * windows.register(id) (background), storage.get/set/remove, log. Calls return promises.
 */
export const SANDBOX_ATTR = 'allow-scripts';

/** The frame document: receives the module once, then runs it. Kept self-contained (no Studio code inside). */
export const FRAME_BOOTSTRAP = `<!DOCTYPE html><html><head><meta charset="utf-8"><style>html,body{margin:0;height:100%;font:13px system-ui,sans-serif;color:#dfe6f3;background:transparent}</style></head><body><script type="module">
let token = null, seq = 0;
const pending = new Map(), commands = new Map();
const send = message => parent.postMessage(Object.assign({ token }, message), '*');
const call = (op, args) => new Promise((resolve, reject) => { const id = ++seq; pending.set(id, { resolve, reject }); send({ type: 'aiverse-plugin-rpc', id, op, args }); });
const handle = promise => ({ dispose() { promise.then(h => call('dispose', { handle: h })).catch(() => {}); } });
addEventListener('message', async event => {
  const m = event.data;
  if (event.source !== parent || !m || typeof m !== 'object') return;
  if (m.type === 'aiverse-plugin-init' && token === null) {
    token = m.token;
    const studio = Object.freeze({
      apiVersion: 1, plugin: Object.freeze(m.plugin), locale: () => m.locale,
      invoke: (method, params) => call('invoke', { method, params: params ?? {} }),
      menus: Object.freeze({
        add(menu, item) {
          commands.set(item.id, item.run);
          const { run, ...plain } = item;
          return handle(call('menu.add', { menu, item: plain }));
        },
        override: (path, patch) => handle(call('menu.override', { path, patch })),
      }),
      windows: Object.freeze({ register: window => handle(call('window.register', { window })) }),
      storage: Object.freeze({ get: key => call('storage.get', { key }), set: (key, value) => call('storage.set', { key, value: String(value) }), remove: key => call('storage.remove', { key }) }),
      log: Object.freeze({ info: (...a) => console.info('[' + m.plugin.id + ']', ...a), warn: (...a) => console.warn('[' + m.plugin.id + ']', ...a), error: (...a) => console.error('[' + m.plugin.id + ']', ...a) }),
    });
    try {
      const url = URL.createObjectURL(new Blob([m.script], { type: 'text/javascript' }));
      const module = await import(url);
      URL.revokeObjectURL(url);
      if (m.mode === 'window') {
        if (typeof module.mount !== 'function') throw new Error('The module does not export mount(window, element, studio).');
        await module.mount(m.window, document.body, studio);
      } else {
        if (typeof module.activate !== 'function') throw new Error('The module does not export activate(studio).');
        await module.activate(studio);
      }
      send({ type: 'aiverse-plugin-ready' });
    } catch (e) { send({ type: 'aiverse-plugin-error', error: e && e.message ? e.message : String(e) }); }
    return;
  }
  if (m.token !== token) return;
  if (m.type === 'aiverse-plugin-reply') {
    const p = pending.get(m.id); if (!p) return; pending.delete(m.id);
    if ('error' in m) p.reject(new Error(m.error)); else p.resolve(m.result);
  } else if (m.type === 'aiverse-plugin-command') {
    try { await commands.get(m.id)?.(); } catch (e) { console.error(e); }
  }
});
</script></body></html>`;

export interface SandboxPlugin { id: string; version: string; title: string; permissions: readonly string[] }
/** What the RPC handler may use on Studio's side; `api` is the owner-bound trusted API (P2) of this plugin. */
export interface SandboxContext {
  plugin: SandboxPlugin;
  mode: 'background' | 'window';
  invoke(method: string, params: unknown): Promise<unknown>;
  menus: { add(menu: string, item: { id: string; label: string; run: () => void } & Record<string, unknown>): Disposable;
    override(path: string, patch: Record<string, unknown>): Disposable };
  registerWindow(window: string): Disposable;
  storage: { get(key: string): string | null; set(key: string, value: string): void; remove(key: string): void };
  /** Sends a message into the frame. */
  post(message: Record<string, unknown>): void;
}

const MENU_FIELDS = ['id', 'label', 'shortcut', 'separator', 'danger', 'before', 'after'] as const;
const PATCH_FIELDS = ['label', 'hidden', 'disabled'] as const;
const pick = (value: unknown, fields: readonly string[]) => {
  const out: Record<string, unknown> = {};
  if (value && typeof value === 'object') for (const f of fields) if (f in value) out[f] = (value as Record<string, unknown>)[f];
  return out;
};

/** Studio's side of one frame's RPC: checks each request and keeps the handles of what the frame added. */
export function createSandboxRpc(ctx: SandboxContext) {
  const handles = new Map<number, Disposable>();
  let next = 0;
  const keep = (d: Disposable) => { handles.set(++next, d); return next; };
  const background = () => { if (ctx.mode !== 'background') throw new Error('Only activate(studio) may add menus and windows.'); };

  async function run(op: string, args: Record<string, unknown>): Promise<unknown> {
    switch (op) {
      case 'invoke': {
        const method = String(args.method ?? '');
        if (!methodAllowed(ctx.plugin.permissions, method, args.params))
          throw new Error('Permission denied: ' + method + ' is not allowed for ' + ctx.plugin.id + '.');
        return ctx.invoke(method, args.params ?? {});
      }
      case 'menu.add': {
        background();
        const item = pick(args.item, MENU_FIELDS) as { id: string; label: string };
        const id = String(item.id);
        return keep(ctx.menus.add(String(args.menu ?? ''), { ...item, id, label: String(item.label ?? ''),
          run: () => ctx.post({ type: 'aiverse-plugin-command', id }) }));
      }
      case 'menu.override': background(); return keep(ctx.menus.override(String(args.path ?? ''), pick(args.patch, PATCH_FIELDS)));
      case 'window.register': background(); return keep(ctx.registerWindow(String(args.window ?? '')));
      case 'dispose': { const h = handles.get(Number(args.handle)); handles.delete(Number(args.handle)); h?.dispose(); return null; }
      case 'storage.get': return ctx.storage.get(String(args.key ?? ''));
      case 'storage.set': ctx.storage.set(String(args.key ?? ''), String(args.value ?? '')); return null;
      case 'storage.remove': ctx.storage.remove(String(args.key ?? '')); return null;
      default: throw new Error('Unknown plugin request: ' + op);
    }
  }

  return {
    /** Answers one `aiverse-plugin-rpc` message from the frame. */
    async handle(message: { id?: unknown; op?: unknown; args?: unknown }) {
      const id = message.id;
      try {
        const result = await run(String(message.op ?? ''), (message.args && typeof message.args === 'object' ? message.args : {}) as Record<string, unknown>);
        ctx.post({ type: 'aiverse-plugin-reply', id, result });
      } catch (e) {
        ctx.post({ type: 'aiverse-plugin-reply', id, error: e instanceof Error ? e.message : String(e) });
      }
    },
    /** Removes everything the frame added. */
    dispose() { for (const h of handles.values()) h.dispose(); handles.clear(); },
  };
}

/**
 * Creates one plugin frame, sends it the module and wires its RPC. `ready` settles when activate/mount finished.
 * `parent` receives the frame element (hidden for background frames).
 */
export function openSandboxFrame(options: {
  parent: HTMLElement; hidden: boolean; script: string; locale: string; window?: string;
  context: Omit<SandboxContext, 'post'>;
}) {
  const frame = document.createElement('iframe');
  frame.setAttribute('sandbox', SANDBOX_ATTR);
  frame.title = options.context.plugin.title;
  frame.className = 'plugin-window__frame';
  if (options.hidden) { frame.hidden = true; frame.setAttribute('aria-hidden', 'true'); frame.tabIndex = -1; }
  frame.srcdoc = FRAME_BOOTSTRAP;
  const token = (globalThis.crypto?.randomUUID?.() ?? String(Math.random()).slice(2)) + '';
  const post = (message: Record<string, unknown>) => frame.contentWindow?.postMessage({ ...message, token }, '*');
  const rpc = createSandboxRpc({ ...options.context, post });
  let settle: { resolve: () => void; reject: (e: Error) => void } | undefined;
  const ready = new Promise<void>((resolve, reject) => { settle = { resolve, reject }; });
  const listen = (event: MessageEvent) => {
    const m = event.data;
    if (event.source !== frame.contentWindow || !m || typeof m !== 'object' || m.token !== token) return;
    if (m.type === 'aiverse-plugin-rpc') void rpc.handle(m);
    else if (m.type === 'aiverse-plugin-ready') settle?.resolve();
    else if (m.type === 'aiverse-plugin-error') settle?.reject(new Error(String(m.error)));
  };
  window.addEventListener('message', listen);
  frame.addEventListener('load', () => {
    const { plugin } = options.context;
    frame.contentWindow?.postMessage({ type: 'aiverse-plugin-init', token, mode: options.context.mode, window: options.window,
      script: options.script, locale: options.locale, plugin: { id: plugin.id, version: plugin.version, title: plugin.title } }, '*');
  }, { once: true });
  options.parent.appendChild(frame);
  return {
    frame, ready,
    close() { window.removeEventListener('message', listen); rpc.dispose(); frame.remove(); },
  };
}

/** A visible frame for one window of a sandboxed plugin; the module's mount(window, element, studio) draws it. */
export function SandboxWindow(props: { plugin: SandboxPlugin; window: string; script: () => Promise<string>; locale: string;
  context: Omit<SandboxContext, 'post' | 'mode' | 'plugin'> }) {
  const host = React.useRef<HTMLDivElement>(null);
  const [error, setError] = React.useState('');
  React.useEffect(() => {
    let opened: ReturnType<typeof openSandboxFrame> | undefined;
    let live = true;
    props.script().then(script => {
      if (!live || !host.current) return;
      opened = openSandboxFrame({ parent: host.current, hidden: false, script, locale: props.locale, window: props.window,
        context: { ...props.context, plugin: props.plugin, mode: 'window' } });
      opened.ready.catch(e => { if (live) setError(e.message); });
    }).catch(e => { if (live) setError(e instanceof Error ? e.message : String(e)); });
    return () => { live = false; opened?.close(); };
  }, [props.plugin.id, props.plugin.version, props.window, props.locale]);
  return React.createElement('div', { ref: host, className: 'plugin-window__sandbox' },
    error ? React.createElement('div', { role: 'alert', className: 'plugin-window__loading' }, error) : null);
}
