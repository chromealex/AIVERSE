import { useEffect, useMemo, useState } from 'react';
import { AppWindow, ArrowLeft, BadgeCheck, ChevronLeft, ChevronRight, Download, ExternalLink, Power, PowerOff, Puzzle, RefreshCw, Search,
  ShieldAlert, Trash2 } from 'lucide-react';
import { invoke, nativeConnected } from '../../bridge';
import type { StudioCatalogPlugin, StudioParams, StudioPluginMedia, StudioPluginProgress, StudioResult } from '../../types';
import { StudioPanel, StudioBadge, StudioAlert, StudioButton, StudioEmptyState, StudioInput, StudioProgress, StudioTabs } from '../../ui';
import { tr, useLocale, type StudioLocale } from '../../locale';
import { STUDIO_PANEL_TITLES, type StudioPanel as PanelId } from '../../nestedDock';
import { setPluginWindows } from '../pluginWindows';
import { blockers, dependents, descriptionBlocks, filterCounts, formatBytes, localText, pluginLogo, progressPercent, requirements,
  searchPlugins, type PluginFilter } from '../pluginCatalog';
import './PluginManagerPanel.css';

type Action = StudioParams['studio.pluginManager']['action'];
type Status = StudioResult['studio.pluginManager'];
const progressText: Record<Action, string> = {
  status: 'Reading plugins…', refresh: 'Checking the catalog…', install: 'Installing…', update: 'Updating…', remove: 'Removing…',
  enable: 'Enabling…', disable: 'Disabling…',
};
const kindLabel = (p: StudioCatalogPlugin) => p.kind === 'panel' ? 'HTML window' : p.kind === 'native' ? 'Native code' : p.kind === 'plugin' ? 'Studio plugin' : '';
/** Full access needs an explicit confirmation before installation; sandboxed plugins install directly. */
const needsConsent = (p: StudioCatalogPlugin) => p.trust === 'trusted' || p.kind === 'native';

/** Window → Plugin Manager: searchable catalog list and a page per plugin with media, version and dependencies. */
export default function PluginManagerPanel(_: { projectPath?: string } = {}) {
  const locale = useLocale();
  const t = (text: string) => tr(locale, text);
  const [state, setState] = useState<Status>();
  const [busy, setBusy] = useState<{ action: Action; id?: string }>();
  const [progress, setProgress] = useState<StudioPluginProgress>();
  const [error, setError] = useState('');
  const [message, setMessage] = useState('');
  const [confirm, setConfirm] = useState('');
  const [consent, setConsent] = useState('');
  const [query, setQuery] = useState('');
  const [filter, setFilter] = useState<PluginFilter>('all');
  const [selected, select] = useState<string>();
  // Leaving a page clears its result, error and pending confirmations.
  const setSelected = (id?: string) => { setError(''); setMessage(''); setConfirm(''); setConsent(''); select(id); };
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
      if ((action === 'enable' || action === 'disable') && plugin) setMessage(plugin.title + ' · ' + t(action === 'enable' ? 'Enabled' : 'Disabled')
        + (plugin.restart ? ' · ' + t('Restart Studio and any running MCP servers to apply the change.') : ''));
      if (action === 'refresh' && !quiet && !next.plugins.some(p => p.update)) setMessage(t('No newer releases found.'));
    } catch (e) {
      if (!quiet) setError(e instanceof Error ? e.message : String(e));
    } finally { setBusy(undefined); setProgress(undefined); }
  }
  useEffect(() => {
    if (!nativeConnected()) return;
    // Local state first, then the live catalog so the list matches the website.
    void run('status').then(() => run('refresh', undefined, true));
  }, []);
  // Download progress: the install runs on one worker, this polls the manager's progress file on another.
  const downloading = busy?.action === 'install' || busy?.action === 'update';
  useEffect(() => {
    if (!downloading) return;
    let live = true;
    const poll = () => invoke('studio.pluginProgress', {}).then(p => { if (live) setProgress(p.active ? p : undefined); }).catch(() => {});
    void poll();
    const timer = window.setInterval(poll, 200);
    return () => { live = false; window.clearInterval(timer); };
  }, [downloading]);

  const s = state;
  const shown = useMemo(() => s ? searchPlugins(s.plugins, query, filter, locale) : [], [s, query, filter, locale]);
  const counts = s ? filterCounts(s.plugins) : undefined;
  const current = s?.plugins.find(p => p.id === selected);
  const theme = document.documentElement.dataset.theme;
  const filters: { id: PluginFilter; label: string }[] = [
    { id: 'all', label: t('All') + (counts ? ' · ' + counts.all : '') },
    { id: 'installed', label: t('Installed') + (counts ? ' · ' + counts.installed : '') },
    { id: 'updates', label: t('Updates') + (counts ? ' · ' + counts.updates : '') },
    { id: 'available', label: t('Not installed') + (counts ? ' · ' + counts.available : '') },
  ];

  return <StudioPanel title={t('Plugin Manager')} className="plugin-manager" data-mac-window={mac || undefined}
    eyebrow="STUDIO" subtitle={t('Installed for this user across all projects')}>
    <div className="pm-stack">
      {!nativeConnected() ? <StudioAlert title={t('Desktop Studio required')}>{t('Open this panel in the desktop app to manage plugins.')}</StudioAlert> :
        <div className="pm-toolbar">
          <label className="pm-search">
            <Search size={14} aria-hidden/>
            <StudioInput type="search" value={query} placeholder={t('Search plugins')} aria-label={t('Search plugins')}
              onChange={e => setQuery(e.target.value)}/>
          </label>
          <StudioButton disabled={!!busy} onClick={() => run(s ? 'refresh' : 'status')}><RefreshCw size={14}/>{s ? t('Check for updates') : t('Reload')}</StudioButton>
        </div>}
      {nativeConnected() && <span className="pm-status" role="status">{busy && !downloading ? t(progressText[busy.action]) : message}</span>}
      {error && <StudioAlert tone="danger" title={t('Plugin operation failed')}>{error}</StudioAlert>}
      {s?.warning && <StudioAlert tone="warning" title={t('Check installation')}>{s.warning}</StudioAlert>}
      {s && !s.plugins.length && <StudioEmptyState title={t('No plugins in the catalog yet.')}/>}
      {s && s.plugins.length > 0 && <StudioTabs items={filters} selected={filter} onChange={setFilter} label={t('Filter plugins')}/>}
      {s && s.plugins.length > 0 && <div className={'pm-browser' + (current ? ' has-detail' : '')}>
        <ul className="pm-list" aria-label={t('Plugins')}>
          {shown.map(p => <li key={p.id}>
            <button type="button" className="pm-item" aria-current={p.id === selected || undefined} onClick={() => setSelected(p.id)}>
              <Logo src={pluginLogo(p, theme)} size={36}/>
              <span className="pm-item__text">
                <span className="pm-item__title">{p.title}{p.verified && <Verified plugin={p} locale={locale}/>}</span>
                <span className="pm-item__summary">{localText(p.summary, locale)}</span>
              </span>
              <span className="pm-item__meta">
                <StatusBadge plugin={p} locale={locale}/>
                <span>{p.installed || p.latest || '—'}</span>
              </span>
            </button>
            {busy?.id === p.id && downloading && <ProgressLine progress={progress} state={s} locale={locale}/>}
          </li>)}
          {!shown.length && <li><StudioEmptyState title={t('No plugins match the search.')}/></li>}
        </ul>
        {current && <PluginPage plugin={current} state={s} locale={locale} theme={theme} busy={busy} progress={progress}
          confirm={confirm === current.id} consent={consent === current.id}
          onBack={() => setSelected(undefined)} onOpen={setSelected} onRun={run}
          onConfirm={value => setConfirm(value ? current.id : '')} onConsent={value => setConsent(value ? current.id : '')}/>}
        {!current && <div className="pm-placeholder"><StudioEmptyState icon={<Puzzle size={22}/>} title={t('Select a plugin')}
          description={t('Its description, screenshots, versions and requirements open here.')}/></div>}
      </div>}
      {s?.source && <small>{t('Source')}: {s.source} · {s.target}</small>}
    </div>
  </StudioPanel>;
}

function PluginPage({ plugin: p, state: s, locale, theme, busy, progress, confirm, consent, onBack, onOpen, onRun, onConfirm, onConsent }: {
  plugin: StudioCatalogPlugin; state: Status; locale: StudioLocale; theme?: string;
  busy?: { action: Action; id?: string }; progress?: StudioPluginProgress; confirm: boolean; consent: boolean;
  onBack: () => void; onOpen: (id: string) => void; onRun: (action: Action, id?: string) => void;
  onConfirm: (value: boolean) => void; onConsent: (value: boolean) => void;
}) {
  const t = (text: string) => tr(locale, text);
  const description = localText(p.description, locale) || localText(p.summary, locale);
  const requires = requirements(p, s.plugins);
  const requiredBy = dependents(p, s.plugins);
  const mine = busy?.id === p.id;
  const blocked = blockers(p, s.plugins);
  const disableBlocked = p.enabled && blocked.disable.length > 0;
  const downloading = mine && (busy?.action === 'install' || busy?.action === 'update');
  return <article className="pm-page" aria-label={p.title}>
    <button type="button" className="pm-back" onClick={onBack}><ArrowLeft size={14}/>{t('All plugins')}</button>
    <header className="pm-page__header">
      <Logo src={pluginLogo(p, theme)} size={56}/>
      <div className="pm-page__title">
        <h2>{p.title}{p.verified && <Verified plugin={p} locale={locale}/>}</h2>
        <div className="pm-row">
          <StatusBadge plugin={p} locale={locale}/>
          {p.status === 'preview' && <StudioBadge tone="accent">{t('Preview')}</StudioBadge>}
          {p.kind && <span>{t(kindLabel(p))}</span>}
          {p.trust && <span>{t(p.trust === 'trusted' ? 'Full access' : 'Sandboxed')}</span>}
          {!p.listed && <span>{t('Not in the catalog')}</span>}
          {p.author && <span>{t('Author')}: {p.authorName && p.authorName !== p.author ? p.authorName + ' (' + p.author + ')' : p.author}{p.verified ? ' · ' + t('Verified author') : ''}</span>}
        </div>
        <div className="pm-row">
          {p.repository && <a className="pm-link" href={p.repository} target="_blank" rel="noreferrer"><ExternalLink size={13}/>{t('Website')}</a>}
          {p.release && <a className="pm-link" href={p.release} target="_blank" rel="noreferrer"><ExternalLink size={13}/>{t('Release notes')}</a>}
        </div>
      </div>
    </header>

    {confirm ? <StudioAlert tone="warning" title={t('Remove') + ' ' + p.title + '?'}>
      {t('Project files are kept.')}
      <div className="pm-row pm-confirm">
        <StudioButton onClick={() => onConfirm(false)}>{t('Cancel')}</StudioButton>
        <StudioButton variant="danger" onClick={() => onRun('remove', p.id)}>{t('Confirm removal')}</StudioButton>
      </div>
    </StudioAlert> : consent ? <StudioAlert tone="warning" title={t('Full access to Studio and this computer')}>
      <ShieldAlert size={14}/> {t('This plugin runs inside Studio and can change any window, project and file your user account can reach. Install it only if you trust its author.')}
      {' '}{p.verified ? t('Author') + ': ' + (p.authorName || p.author) + ' · ' + t('Verified author') + '.'
        : t('The author is not verified.')}
      <div className="pm-row pm-confirm">
        <StudioButton onClick={() => onConsent(false)}>{t('Cancel')}</StudioButton>
        <StudioButton variant="primary" onClick={() => onRun('install', p.id)}>{t('Install anyway')}</StudioButton>
      </div>
    </StudioAlert> : <div className="pm-row pm-actions">
      {p.available && !p.installed && <StudioButton disabled={!!busy} variant="primary" loading={downloading}
        onClick={() => needsConsent(p) ? onConsent(true) : onRun('install', p.id)}>
        <Download size={14}/>{t('Install') + (p.size > 0 ? ' · ' + formatBytes(p.size) : '')}</StudioButton>}
      {p.update && <StudioButton disabled={!!busy} variant="primary" loading={downloading} onClick={() => onRun('update', p.id)}>
        {(locale === 'ru' ? 'Обновить до ' : 'Update to ') + p.latest}</StudioButton>}
      {p.installed && <StudioButton disabled={!!busy || disableBlocked} onClick={() => onRun(p.enabled ? 'disable' : 'enable', p.id)}>
        {p.enabled ? <PowerOff size={14}/> : <Power size={14}/>}{t(p.enabled ? 'Disable' : 'Enable')}</StudioButton>}
      {p.installed && <StudioButton disabled={!!busy || blocked.remove.length > 0} onClick={() => onConfirm(true)}><Trash2 size={14}/>{t('Remove')}</StudioButton>}
      {p.installed && blocked.remove.length > 0 && <small className="pm-blocked">
        {t('Required by') + ' ' + blocked.remove.join(', ') + '. ' + t(disableBlocked ? 'Remove or disable it first.' : 'Remove it first.')}</small>}
    </div>}
    {downloading && <ProgressLine progress={progress} state={s} locale={locale}/>}
    {mine && !downloading && busy && <span className="pm-status" role="status">{t(progressText[busy.action])}</span>}

    {p.warning && <StudioAlert tone="warning" title={t('Check installation')}>{p.warning}</StudioAlert>}
    {p.loadError && <StudioAlert tone="danger" title={t('Plugin did not load')}>{p.loadError}</StudioAlert>}
    {!p.available && !p.installed && <StudioAlert>{t('Not available for this platform')} ({s.target})</StudioAlert>}
    {p.restart && <StudioAlert tone="warning" title={t('Restart required')}>{t('Restart Studio and any running MCP servers to apply the change.')}</StudioAlert>}

    {!!p.media?.length && <Gallery key={p.id} media={p.media} locale={locale}/>}
    {description && <section className="pm-description">
      {descriptionBlocks(description).map((block, i) => block.kind === 'ul'
        ? <ul key={i}>{block.lines.map((line, j) => <li key={j}>{line}</li>)}</ul> : <p key={i}>{block.lines[0]}</p>)}
    </section>}

    <div className="pm-cards">
      <section className="pm-card" aria-label={t('Version')}>
        <h3>{t('Version')}</h3>
        <dl>
          <dt>{t('Installed version')}</dt><dd>{p.installed || '—'}</dd>
          {p.kind && p.kind !== 'panel' && <><dt>{t('Running')}</dt><dd>{p.active || '—'}</dd></>}
          <dt>{t('Available')}</dt><dd>{p.latest || '—'}</dd>
          {p.size > 0 && <><dt>{t('Download size')}</dt><dd>{formatBytes(p.size)}</dd></>}
          <dt>{t('Platform')}</dt><dd>{p.platform || (p.kind === 'panel' || p.kind === 'plugin' ? t('Any') : s.target)}</dd>
          {p.license && <><dt>{t('License')}</dt><dd>{p.license}</dd></>}
          {p.trust && <><dt>{t('Access')}</dt><dd>{t(p.trust === 'trusted' ? 'Full access' : 'Sandboxed')}</dd></>}
          {p.trust === 'sandboxed' && <><dt>{t('Permissions')}</dt><dd>{p.permissions.length ? <code>{p.permissions.join(', ')}</code> : t('none')}</dd></>}
        </dl>
      </section>
      <section className="pm-card" aria-label={t('Dependencies')}>
        <h3>{t('Dependencies')}</h3>
        <dl>
          <dt>{t('Requires')}</dt>
          <dd>{requires.length ? <ul className="pm-deps">{requires.map(r => <li key={r.id}>
            <button type="button" className="pm-link" onClick={() => onOpen(r.id)}>{r.title}</button>
            <StudioBadge tone={r.state === 'ready' ? 'success' : r.state === 'disabled' ? 'neutral' : 'accent'}>
              {t(r.state === 'ready' ? 'Installed' : r.state === 'disabled' ? 'Disabled' : 'Installs with it')}</StudioBadge>
          </li>)}</ul> : t('Nothing')}</dd>
          <dt>{t('Required by')}</dt>
          <dd>{requiredBy.length ? <ul className="pm-deps">{requiredBy.map(r => <li key={r.id}>
            <button type="button" className="pm-link" onClick={() => onOpen(r.id)}>{r.title}</button></li>)}</ul> : t('Nothing')}</dd>
        </dl>
      </section>
      {(p.installed || !!p.extends?.length) && <section className="pm-card" aria-label={t('Windows')}>
        <h3>{t('Windows')}</h3>
        <p>{windowList(p, s, locale)}</p>
      </section>}
    </div>
    {localText(p.note, locale) && <small>{localText(p.note, locale)}</small>}
    {p.credit && <small>{p.credit}</small>}
  </article>;
}

function Gallery({ media, locale }: { media: StudioPluginMedia[]; locale: StudioLocale }) {
  const [index, setIndex] = useState(0);
  const [broken, setBroken] = useState<ReadonlySet<string>>(new Set());
  const items = media.filter(m => !broken.has(m.url));
  if (!items.length) return null;
  const at = Math.min(index, items.length - 1);
  const item = items[at];
  const fail = (url: string) => setBroken(prev => new Set(prev).add(url));
  const step = (delta: number) => setIndex((at + delta + items.length) % items.length);
  const caption = localText(item.caption, locale);
  return <figure className="pm-gallery" aria-label={tr(locale, 'Screenshots and videos')}>
    <div className="pm-gallery__stage">
      {item.type === 'video'
        ? <video key={item.url} src={item.url} poster={item.poster || undefined} controls preload="metadata" onError={() => fail(item.url)}/>
        : <img key={item.url} src={item.url} alt={caption} referrerPolicy="no-referrer" onError={() => fail(item.url)}/>}
      {items.length > 1 && <>
        <button type="button" className="pm-gallery__nav is-prev" aria-label={tr(locale, 'Previous')} onClick={() => step(-1)}><ChevronLeft size={18}/></button>
        <button type="button" className="pm-gallery__nav is-next" aria-label={tr(locale, 'Next')} onClick={() => step(1)}><ChevronRight size={18}/></button>
      </>}
    </div>
    {caption && <figcaption>{caption} <span>{at + 1} / {items.length}</span></figcaption>}
    {items.length > 1 && <div className="pm-gallery__thumbs" role="tablist" aria-label={tr(locale, 'Screenshots and videos')}>
      {items.map((m, i) => <button key={m.url} type="button" role="tab" aria-selected={i === at} onClick={() => setIndex(i)}
        aria-label={localText(m.caption, locale) || String(i + 1)}>
        {m.type === 'video' ? (m.poster ? <img src={m.poster} alt="" referrerPolicy="no-referrer" loading="lazy"/> : <span>▶</span>)
          : <img src={m.url} alt="" referrerPolicy="no-referrer" loading="lazy" onError={() => fail(m.url)}/>}
      </button>)}
    </div>}
  </figure>;
}

function ProgressLine({ progress, state, locale }: { progress?: StudioPluginProgress; state: Status; locale: StudioLocale }) {
  const percent = progressPercent(progress);
  const name = state.plugins.find(p => p.id === progress?.id)?.title ?? progress?.id ?? '';
  const label = !progress ? tr(locale, 'Preparing download…') : progress.phase === 'connect'
    ? tr(locale, 'Connecting to download') + ' ' + name + '…' : progress.phase === 'install'
    ? tr(locale, 'Installing') + ' ' + name + '…'
    : tr(locale, 'Downloading') + ' ' + name + ' · ' + formatBytes(progress.received ?? 0) + ' / ' + formatBytes(progress.total ?? 0)
      + (percent !== undefined ? ' · ' + percent + '%' : '');
  return <div className="pm-progress">
    <StudioProgress value={percent ?? 0} label={label}/>
    <span role="status">{label}</span>
  </div>;
}

function Logo({ src, size }: { src: string; size: number }) {
  const [failed, setFailed] = useState(false);
  useEffect(() => setFailed(false), [src]);
  return <span className="pm-logo" style={{ width: size, height: size }}>
    {src && !failed ? <img src={src} alt="" referrerPolicy="no-referrer" onError={() => setFailed(true)}/> : <Puzzle size={size * 0.5}/>}
  </span>;
}

function Verified({ plugin: p, locale }: { plugin: StudioCatalogPlugin; locale: StudioLocale }) {
  const label = tr(locale, 'Verified author') + ': ' + (p.authorName || p.author);
  return <span className="pm-verified" title={label} aria-label={label} role="img"><BadgeCheck size={15}/></span>;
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
