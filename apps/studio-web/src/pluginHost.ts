import * as React from 'react';
import { invoke, nativeConnected, onNativeEvent } from './bridge';
import { contributeMenuItem, contributeSlot, overrideMenuItem, type Disposable, type MenuItemContribution,
  type MenuItemOverride, type SlotContribution } from './contributions';
import { createPluginRuntime, type PluginInfo, type PluginRuntime } from './pluginRuntime';
import * as ui from './ui';
import { openSandboxFrame, SandboxWindow } from './pluginSandbox';

/**
 * Browser side of the trusted plugin runtime: loads module text from the native host, gives each plugin its
 * `studio` API (apiVersion 1) and keeps the windows plugins register. Started once per page from App.
 */
export interface PluginWindowProps { projectPath: string }

/** The object a trusted plugin's activate(studio) receives. Everything it adds is removed when it stops. */
export interface StudioPluginApi {
  apiVersion: 1;
  plugin: { id: string; version: string; title: string };
  /** Studio's own React and UI library: plugins use these instead of bundling their own. */
  React: typeof React;
  ui: typeof ui;
  menus: {
    add(menu: string, item: MenuItemContribution): Disposable;
    override(path: string, patch: MenuItemOverride): Disposable;
  };
  slots: { add<P>(slot: string, content: SlotContribution<P>): Disposable };
  windows: { register(window: string, render: (props: PluginWindowProps) => React.ReactNode): Disposable };
  /** The full Studio bridge (trusted plugins only). */
  invoke: typeof invoke;
  events: { on(listener: (event: string, payload: unknown) => void): Disposable };
  locale(): string;
  /** Per-plugin key/value storage in this user's Studio profile. */
  storage: { get(key: string): string | null; set(key: string, value: string): void; remove(key: string): void };
  /** Adds anything with dispose() (or a function) to what is cleaned up when the plugin stops. */
  onStop(d: Disposable | (() => void)): void;
  log: { info(...a: unknown[]): void; warn(...a: unknown[]): void; error(...a: unknown[]): void };
}

type WindowRender = (props: PluginWindowProps) => React.ReactNode;
const windowRenders = new Map<string, WindowRender>();
const windowListeners = new Set<() => void>();
const windowsChanged = () => { for (const l of [...windowListeners]) l(); };

export function pluginWindowRender(plugin: string, window: string): WindowRender | undefined {
  return windowRenders.get(plugin + '/' + window);
}
export function usePluginWindowRender(plugin: string, window: string): WindowRender | undefined {
  const [, bump] = React.useReducer((n: number) => n + 1, 0);
  React.useEffect(() => { windowListeners.add(bump); return () => { windowListeners.delete(bump); }; }, []);
  return pluginWindowRender(plugin, window);
}

const WINDOW_ID = /^[a-z0-9][a-z0-9_-]{0,31}$/;
function makeApi(plugin: PluginInfo, track: (d: Disposable | (() => void)) => void): StudioPluginApi {
  const owner = plugin.id;
  const keep = <T extends Disposable>(d: T): T => { track(d); return d; };
  const prefix = 'aiverse.plugin.' + owner + '.';
  const tag = '[' + owner + ']';
  return Object.freeze({
    apiVersion: 1 as const,
    plugin: Object.freeze({ id: plugin.id, version: plugin.version, title: plugin.title }),
    React, ui,
    menus: Object.freeze({
      add: (menu: string, item: MenuItemContribution) => keep(contributeMenuItem(owner, menu, item)),
      override: (path: string, patch: MenuItemOverride) => keep(overrideMenuItem(owner, path, patch)),
    }),
    slots: Object.freeze({ add: <P,>(slot: string, content: SlotContribution<P>) => keep(contributeSlot(owner, slot, content)) }),
    windows: Object.freeze({
      register(window: string, render: WindowRender) {
        if (!WINDOW_ID.test(window)) throw new Error('Invalid window id: ' + window);
        const key = owner + '/' + window;
        if (windowRenders.has(key)) throw new Error('Window already registered: ' + window);
        windowRenders.set(key, render);
        windowsChanged();
        let live = true;
        return keep({ dispose() { if (live && windowRenders.get(key) === render) { live = false; windowRenders.delete(key); windowsChanged(); } } });
      },
    }),
    invoke,
    events: Object.freeze({ on: (listener: (event: string, payload: unknown) => void) => { const off = onNativeEvent(listener); return keep({ dispose: () => { off(); } }); } }),
    locale: () => document.documentElement.lang || 'en',
    storage: Object.freeze({
      get: (key: string) => { try { return localStorage.getItem(prefix + key); } catch { return null; } },
      set: (key: string, value: string) => { try { localStorage.setItem(prefix + key, value); } catch { /* full */ } },
      remove: (key: string) => { try { localStorage.removeItem(prefix + key); } catch { /* blocked */ } },
    }),
    onStop: (d: Disposable | (() => void)) => track(d),
    log: Object.freeze({
      info: (...a: unknown[]) => console.info(tag, ...a),
      warn: (...a: unknown[]) => console.warn(tag, ...a),
      error: (...a: unknown[]) => console.error(tag, ...a),
    }),
  });
}

function setStyle(id: string, css: string | null) {
  const selector = 'style[data-studio-plugin="' + id + '"]';
  document.head.querySelector(selector)?.remove();
  if (css === null) return;
  const el = document.createElement('style');
  el.dataset.studioPlugin = id;
  el.textContent = css;
  document.head.appendChild(el);
}

async function loadModule(script: string) {
  const url = URL.createObjectURL(new Blob([script], { type: 'text/javascript' }));
  try { return await import(/* @vite-ignore */ url); }
  finally { URL.revokeObjectURL(url); }
}

/** A sandboxed plugin as a runtime module: activate opens its hidden frame, deactivate closes it. The frame acts
 * through the plugin's own owner-bound API, so everything it adds is removed with it (see pluginSandbox.ts). */
function sandboxModule(script: string, plugin: PluginInfo) {
  let opened: ReturnType<typeof openSandboxFrame> | undefined;
  const sandboxPlugin = { id: plugin.id, version: plugin.version, title: plugin.title, permissions: plugin.permissions ?? [] };
  return {
    async activate(studio: unknown) {
      const api = studio as StudioPluginApi;
      const context = {
        invoke: (method: string, params: unknown) => invoke(method as never, params as never) as Promise<unknown>,
        menus: { add: (menu: string, item: never) => api.menus.add(menu, item), override: (path: string, patch: MenuItemOverride) => api.menus.override(path, patch) },
        storage: api.storage,
      };
      opened = openSandboxFrame({ parent: document.body, hidden: true, script, locale: api.locale(), context: {
        ...context, plugin: sandboxPlugin, mode: 'background',
        registerWindow: (window: string) => api.windows.register(window, () => React.createElement(SandboxWindow, {
          plugin: sandboxPlugin, window, locale: api.locale(), context: { ...context, registerWindow: () => { throw new Error('Windows register from activate'); } },
          script: () => invoke('studio.pluginModule', { plugin: plugin.id }).then(m => m.script) })),
      } });
      await opened.ready;
    },
    deactivate() { opened?.close(); opened = undefined; },
  };
}

let runtime: PluginRuntime | undefined;
/** The page's plugin runtime, created on first use. */
export function pluginRuntime(): PluginRuntime {
  runtime ??= createPluginRuntime({
    list: () => invoke('studio.pluginRuntime', {}),
    module: id => invoke('studio.pluginModule', { plugin: id }),
    load: (script, plugin) => plugin.trust === 'sandboxed' ? Promise.resolve(sandboxModule(script, plugin)) : loadModule(script),
    api: (plugin, track) => makeApi(plugin, track),
    style: setStyle,
    storage: window.localStorage,
    now: () => Date.now(),
    log: (message, error) => console.warn('[plugins]', message, error ?? ''),
  });
  return runtime;
}

/** Starts trusted plugins in this page; desktop only. Other Studio pages follow Plugin Manager changes. */
let started = false;
export function startPluginRuntime() {
  if (!nativeConnected() || started) return;
  started = true;
  void pluginRuntime().sync();
  // Plugin Manager in another Studio window changed plugins: follow it here.
  window.addEventListener('storage', event => {
    if (event.key === 'aiverse.studio.pluginWindows.revision') void pluginRuntime().sync();
  });
}
export function usePluginRuntime() {
  const r = pluginRuntime();
  const [, bump] = React.useReducer((n: number) => n + 1, 0);
  React.useEffect(() => r.subscribe(bump), [r]);
  return r;
}
