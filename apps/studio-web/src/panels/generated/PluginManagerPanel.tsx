import { useEffect, useState } from 'react';
import { AppWindow, Download, ExternalLink, Power, PowerOff, Puzzle, RefreshCw, ShieldAlert, Trash2 } from 'lucide-react';
import { invoke, nativeConnected } from '../../bridge';
import type { StudioCatalogPlugin, StudioParams, StudioResult } from '../../types';
import { StudioPanel, StudioSection, StudioBadge, StudioAlert, StudioButton, StudioEmptyState } from '../../ui';
import { pickText, tr, useLocale, type StudioLocale } from '../../locale';
import { STUDIO_PANEL_TITLES, type StudioPanel as PanelId } from '../../nestedDock';
import { setPluginWindows } from '../pluginWindows';
import './PluginManagerPanel.css';

type Action = StudioParams['studio.pluginManager']['action'];
type Status = StudioResult['studio.pluginManager'];
const progress: Record<Action, string> = {
  status: 'Reading plugins…', refresh: 'Checking the catalog…', install: 'Installing…', update: 'Updating…', remove: 'Removing…',
  enable: 'Enabling…', disable: 'Disabling…',
};
const kindLabel = (p: StudioCatalogPlugin) => p.kind === 'panel' ? 'HTML window' : p.kind === 'native' ? 'Native code' : p.kind === 'plugin' ? 'Studio plugin' : '';
/** Full access needs an explicit confirmation before installation; sandboxed plugins install directly. */
const needsConsent = (p: StudioCatalogPlugin) => p.trust === 'trusted' || p.kind === 'native';

export default function PluginManagerPanel(_: { projectPath?: string } = {}) {
  const locale = useLocale();
  const t = (text: string) => tr(locale, text);
  const [state, setState] = useState<Status>();
  const [busy, setBusy] = useState<{ action: Action; id?: string }>();
  const [error, setError] = useState('');
  const [message, setMessage] = useState('');
  const [confirm, setConfirm] = useState('');
  const [consent, setConsent] = useState('');
  const mac = !!window.webkit?.messageHandlers?.aiverse && !window.__aiverseLinux;
  async function run(action: Action, id?: string, quiet = false) {
    setBusy({ action, id });
    setConfirm('');
    setConsent('');
    if (!quiet) { setError(''); setMessage(''); }
    try {
      const next = await invoke('studio.pluginManager', id ? { action, id } : { action });
      setState(next);
      setPluginWindows(next.windows);
      const plugin = next.plugins.find(p => p.id === id);
      if ((action === 'install' || action === 'update') && plugin) setMessage(installedMessage(plugin, next, locale));
      if (action === 'remove' && plugin) setMessage(plugin.title + (locale === 'ru' ? ' удалён. ' : ' removed. ') + t('Project files are kept.'));
      if ((action === 'enable' || action === 'disable') && plugin) setMessage(plugin.title + ' · ' + t(action === 'enable' ? 'Enable' : 'Disabled')
        + (plugin.restart ? ' · ' + t('Restart Studio and any running MCP servers to apply the change.') : ''));
      if (action === 'refresh' && !quiet && !next.plugins.some(p => p.update)) setMessage(t('No newer releases found.'));
    } catch (e) {
      if (!quiet) setError(e instanceof Error ? e.message : String(e));
    } finally { setBusy(undefined); }
  }
  useEffect(() => {
    if (!nativeConnected()) return;
    // Local state first, then the live catalog so the list matches the website.
    void run('status').then(() => run('refresh', undefined, true));
  }, []);
  const s = state;
  return <StudioPanel title={t('Plugin Manager')} className="plugin-manager" data-mac-window={mac || undefined}
    eyebrow="STUDIO" subtitle={t('Installed for this user across all projects')}>
    <div className="pm-stack">
      {!nativeConnected() ? <StudioAlert title={t('Desktop Studio required')}>{t('Open this panel in the desktop app to manage plugins.')}</StudioAlert> :
        <div className="pm-row">
          <StudioButton disabled={!!busy} onClick={() => run(s ? 'refresh' : 'status')}><RefreshCw size={14}/>{s ? t('Check for updates') : t('Reload')}</StudioButton>
          <span role="status">{busy ? t(progress[busy.action]) : message}</span>
        </div>}
      {error && <StudioAlert tone="danger" title={t('Plugin operation failed')}>{error}</StudioAlert>}
      {s?.warning && <StudioAlert tone="warning" title={t('Check installation')}>{s.warning}</StudioAlert>}
      {s && !s.plugins.length && <StudioEmptyState title={t('No plugins in the catalog yet.')}/>}
      {s?.plugins.map(p => <StudioSection key={p.id} title={p.title}>
        <div className="pm-stack" aria-busy={busy?.id === p.id}>
          <div className="pm-row">
            <Puzzle size={18} className="pm-icon"/>
            <StatusBadge plugin={p} locale={locale}/>
            {p.kind && <span>{t(kindLabel(p))}</span>}
            {!p.listed && <span>{t('Not in the catalog')}</span>}
          </div>
          {pickText(p.summary, locale) && <p>{pickText(p.summary, locale)}</p>}
          <dl>
            <dt>{t('Installed version')}</dt><dd>{p.installed || '—'}</dd>
            {p.kind && p.kind !== 'panel' && <><dt>{t('Running')}</dt><dd>{p.active || '—'}</dd></>}
            {p.trust && <><dt>{t('Access')}</dt><dd>{t(p.trust === 'trusted' ? 'Full access' : 'Sandboxed')}</dd></>}
            {p.trust === 'sandboxed' && <><dt>{t('Permissions')}</dt><dd>{p.permissions.length ? <code>{p.permissions.join(', ')}</code> : t('none')}</dd></>}
            <dt>{t('Available')}</dt><dd>{p.latest || '—'}{p.size > 0 && ' · ' + (p.size / 1048576).toFixed(1) + ' MB'}</dd>
            {p.requires.length > 0 && <><dt>{t('Requires')}</dt><dd>{p.requires.map(id => s.plugins.find(o => o.id === id)?.title ?? id).join(', ')}</dd></>}
            {p.installed && <><dt>{t('Windows')}</dt><dd>{windowList(p, s, locale)}</dd></>}
          </dl>
          {p.warning && <StudioAlert tone="warning" title={t('Check installation')}>{p.warning}</StudioAlert>}
          {!p.available && !p.installed && <StudioAlert>{t('Not available for this platform')} ({s.target})</StudioAlert>}
          {p.loadError && <StudioAlert tone="danger" title={t('Plugin did not load')}>{p.loadError}</StudioAlert>}
          {p.restart && <StudioAlert tone="warning" title={t('Restart required')}>{t('Restart Studio and any running MCP servers to apply the change.')}</StudioAlert>}
          {confirm === p.id ? <StudioAlert tone="warning" title={t('Remove') + ' ' + p.title + '?'}>
            {t('Project files are kept.')}
            <div className="pm-row pm-confirm">
              <StudioButton onClick={() => setConfirm('')}>{t('Cancel')}</StudioButton>
              <StudioButton variant="danger" onClick={() => run('remove', p.id)}>{t('Confirm removal')}</StudioButton>
            </div>
          </StudioAlert> : consent === p.id ? <StudioAlert tone="warning" title={t('Full access to Studio and this computer')}>
            <ShieldAlert size={14}/> {t('This plugin runs inside Studio and can change any window, project and file your user account can reach. Install it only if you trust its author.')}
            <div className="pm-row pm-confirm">
              <StudioButton onClick={() => setConsent('')}>{t('Cancel')}</StudioButton>
              <StudioButton variant="primary" onClick={() => run('install', p.id)}>{t('Install anyway')}</StudioButton>
            </div>
          </StudioAlert> : <div className="pm-row">
            {p.available && !p.installed && <StudioButton disabled={!!busy || !nativeConnected()} variant="primary"
              onClick={() => needsConsent(p) ? setConsent(p.id) : run('install', p.id)}>
              <Download size={14}/>{t('Install')}</StudioButton>}
            {p.update && <StudioButton disabled={!!busy} variant="primary" onClick={() => run('update', p.id)}>
              {(locale === 'ru' ? 'Обновить до ' : 'Update to ') + p.latest}</StudioButton>}
            {p.installed && <StudioButton disabled={!!busy} onClick={() => run(p.enabled ? 'disable' : 'enable', p.id)}>
              {p.enabled ? <PowerOff size={14}/> : <Power size={14}/>}{t(p.enabled ? 'Disable' : 'Enable')}</StudioButton>}
            {p.installed && <StudioButton disabled={!!busy} onClick={() => setConfirm(p.id)}><Trash2 size={14}/>{t('Remove')}</StudioButton>}
            {p.repository && <a className="pm-link" href={p.repository} target="_blank" rel="noreferrer"><ExternalLink size={13}/>{t('Website')}</a>}
          </div>}
          {pickText(p.note, locale) && <small>{pickText(p.note, locale)}</small>}
        </div>
      </StudioSection>)}
      {s?.source && <small>{t('Source')}: {s.source} · {s.target}</small>}
    </div>
  </StudioPanel>;
}

function StatusBadge({ plugin: p, locale }: { plugin: StudioCatalogPlugin; locale: StudioLocale }) {
  const [tone, text] = p.restart ? ['accent', 'Restart required'] as const : p.installed && !p.enabled ? ['neutral', 'Disabled'] as const :
    p.update ? ['accent', 'Update available'] as const :
    p.installed ? ['success', 'Installed'] as const : p.available ? ['neutral', 'Not installed'] as const : ['neutral', 'Not available for this platform'] as const;
  return <StudioBadge tone={tone}>{tr(locale, text)}</StudioBadge>;
}

function windowList(p: StudioCatalogPlugin, s: Status, locale: StudioLocale) {
  const own = s.windows.filter(w => w.plugin === p.id).map(w => w.titles?.[locale] || w.title);
  const extended = (p.extends ?? []).filter((id): id is PanelId => id in STUDIO_PANEL_TITLES).map(id => STUDIO_PANEL_TITLES[id]);
  const window = tr(locale, 'Window');
  const parts = [
    ...own.map(title => window + ' → ' + title),
    ...(extended.length ? [(locale === 'ru' ? 'Дополняет: ' : 'Extends: ') + extended.join(', ')] : []),
  ];
  return parts.length ? <span className="pm-windows"><AppWindow size={13}/>{parts.join(' · ')}</span> : '—';
}

function installedMessage(p: StudioCatalogPlugin, s: Status, locale: StudioLocale) {
  const own = s.windows.filter(w => w.plugin === p.id).map(w => w.titles?.[locale] || w.title);
  const name = p.title + (locale === 'ru' ? ' установлен.' : ' installed.');
  if (p.restart) return name + ' ' + tr(locale, 'Restart Studio and any running MCP servers to apply the change.');
  if (!own.length) return name;
  return name + (locale === 'ru' ? ' Откройте его в меню Окно → ' : ' Open it from Window → ') + own.join(', ') + '.';
}
