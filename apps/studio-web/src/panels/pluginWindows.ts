import { useEffect, useState } from 'react';
import { invoke, nativeConnected } from '../bridge';
import { registerPluginPanels } from '../nestedDock';
import type { StudioLocale } from '../locale';
import type { StudioPluginWindow } from '../types';

/** Installed plugin windows, shared by the Window menu, the command palette and plugin tabs.
 * The native host reads them from the plugin folder; Plugin Manager calls `setPluginWindows` after a change. */
let current: StudioPluginWindow[] | undefined;
let locale: StudioLocale = 'en';
const listeners = new Set<(w: StudioPluginWindow[]) => void>();
const STORAGE_KEY = 'aiverse.studio.pluginWindows.revision';

function title(w: StudioPluginWindow) { return w.titles?.[locale] || w.title; }
function apply(windows: StudioPluginWindow[]) {
  current = windows;
  registerPluginPanels(windows.map(w => ({ panel: w.panel, title: title(w) })));
  for (const listener of listeners) listener(windows);
}

export function setPluginWindows(windows: StudioPluginWindow[], announce = true) {
  apply(windows);
  // Floating Studio windows are separate pages of the same origin: tell them to reload the list.
  if (announce) try { window.localStorage.setItem(STORAGE_KEY, String(Date.now())); } catch { /* ignore */ }
}

export function refreshPluginWindows(): Promise<StudioPluginWindow[]> {
  if (!nativeConnected()) { apply([]); return Promise.resolve([]); }
  return invoke('studio.pluginWindows', {}).then(windows => { apply(windows); return windows; });
}

export function setPluginWindowLocale(next: StudioLocale) {
  locale = next;
  if (current) apply(current);
}

if (typeof window !== 'undefined') window.addEventListener('storage', event => {
  if (event.key === STORAGE_KEY) void refreshPluginWindows().catch(console.warn);
});

export function usePluginWindows(): StudioPluginWindow[] | undefined {
  const [windows, setWindows] = useState(current);
  useEffect(() => {
    listeners.add(setWindows);
    if (current === undefined) void refreshPluginWindows().catch(console.warn);
    else setWindows(current);
    return () => { listeners.delete(setWindows); };
  }, []);
  return windows;
}

export function pluginWindowInfo(windows: StudioPluginWindow[] | undefined, panel: string) {
  return windows?.find(w => w.panel === panel);
}
