import { useEffect, useRef, useState } from 'react';
import { invoke, nativeConnected } from '../bridge';
import { isLocaleRequest, localeMessage, tr, useLocale } from '../locale';
import type { PluginPanel } from '../nestedDock';
import { StudioAlert, StudioButton, StudioEmptyState, StudioPanel } from '../ui';
import { discover, StudioExtension } from '../StudioExtension';
import { pluginWindowInfo, usePluginWindows } from './pluginWindows';
import './PluginWindowPanel.css';

/** A window added by an installed plugin. HTML packages run in a sandboxed frame with no access to Studio,
 * the project or the bridge; the only channel is the locale protocol. Native extensions mount their script. */
export default function PluginWindowPanel({ panel, projectPath }: { panel: PluginPanel; projectPath: string }) {
  const locale = useLocale();
  const windows = usePluginWindows();
  const info = pluginWindowInfo(windows, panel);
  const [plugin, window_] = panel.slice('plugin:'.length).split('/');
  if (!nativeConnected()) return <StudioPanel title={info?.title ?? plugin}>
    <StudioAlert title={tr(locale, 'Desktop Studio required')}>{tr(locale, 'Open this panel in the desktop app to manage plugins.')}</StudioAlert>
  </StudioPanel>;
  if (windows && !info) return <StudioPanel title={plugin}>
    <StudioEmptyState title={tr(locale, 'Plugin window unavailable')}
      description={locale === 'ru' ? 'Плагин удалён. Установите его снова в менеджере плагинов.' : 'The plugin was removed. Install it again in Plugin Manager.'}/>
  </StudioPanel>;
  if (info && !info.ready) return <StudioPanel title={info.title}><StudioAlert tone="warning" title={tr(locale, 'Restart required')}>{info.reason}</StudioAlert></StudioPanel>;
  if (info?.kind === 'extension') return <ExtensionWindow plugin={plugin} projectPath={projectPath} title={info.title}/>;
  return <HtmlWindow plugin={plugin} window={window_}/>;
}

function HtmlWindow({ plugin, window: id }: { plugin: string; window: string }) {
  const locale = useLocale();
  const frame = useRef<HTMLIFrameElement>(null);
  const [html, setHtml] = useState<string>();
  const [error, setError] = useState('');
  useEffect(() => {
    let live = true;
    invoke('studio.pluginWindow', { plugin, window: id })
      .then(r => { if (live) setHtml(r.html); })
      .catch(e => { if (live) setError(e instanceof Error ? e.message : String(e)); });
    return () => { live = false; };
  }, [plugin, id]);
  // Locale protocol: answer requests from this frame only, and push every change.
  const post = () => frame.current?.contentWindow?.postMessage(localeMessage(locale), '*');
  useEffect(() => {
    const listen = (event: MessageEvent) => {
      if (event.source === frame.current?.contentWindow && isLocaleRequest(event.data)) post();
    };
    window.addEventListener('message', listen);
    return () => window.removeEventListener('message', listen);
  });
  useEffect(post, [locale, html]);
  if (error) return <StudioAlert tone="danger" title={tr(locale, 'Plugin window unavailable')}>{error}</StudioAlert>;
  if (html === undefined) return <div className="plugin-window__loading" role="status">{tr(locale, 'Loading plugin…')}</div>;
  // Opaque origin: no same-origin access to Studio, its storage or the native bridge.
  return <iframe ref={frame} className="plugin-window__frame" title={plugin} srcDoc={html} onLoad={post}
    sandbox="allow-scripts allow-forms allow-modals allow-popups allow-downloads allow-pointer-lock"
    allow="fullscreen"/>;
}

function ExtensionWindow({ plugin, projectPath, title }: { plugin: string; projectPath: string; title: string }) {
  const locale = useLocale();
  const [mod, setMod] = useState<Awaited<ReturnType<typeof discover>>>();
  const [error, setError] = useState('');
  useEffect(() => {
    if (!projectPath) return;
    let live = true;
    discover('modeling', plugin, projectPath).then(m => { if (live) setMod(m); })
      .catch(e => { if (live) setError(e instanceof Error ? e.message : String(e)); });
    return () => { live = false; };
  }, [plugin, projectPath]);
  if (!projectPath) return <StudioPanel title={title}><StudioEmptyState title={tr(locale, 'Open a project first')}/></StudioPanel>;
  if (error) return <StudioAlert tone="danger" title={tr(locale, 'Plugin window unavailable')}>{error}
    <StudioButton size="sm" onClick={() => { setError(''); setMod(undefined); }}>{tr(locale, 'Reload')}</StudioButton></StudioAlert>;
  if (!mod) return <div className="plugin-window__loading" role="status">{tr(locale, 'Loading plugin…')}</div>;
  return <div className="plugin-window__extension"><StudioExtension plugin={mod} slot="package" projectPath={projectPath}/></div>;
}
