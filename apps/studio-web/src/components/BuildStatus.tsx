import { useEffect, useRef, useState } from 'react';
import { CheckCircle2, CircleAlert, ExternalLink, Square, XCircle } from 'lucide-react';
import { invoke } from '../bridge';
import { StudioButton, StudioLoader } from '../ui';
import { closeOnWindowFocusLoss } from '../ui/focusLoss';
import { buildPhase, buildRunChange, buildStatusShown, buildSteps, buildTitle, lastLogLines, nativeBuildProgress } from '../panels/buildLogic';
import { useBuildTranscript } from '../panels/useBuildTranscript';

const LOG_TAIL = 16 * 1024;

/**
 * Status-bar build progress (issue #253): a build never opens a window on its own, so it does not
 * interrupt editing. A click on the status shows a small popover to cancel the build or open the
 * Build panel; Esc, a second click, a click elsewhere or focus moving to Scene/Game closes it.
 */
export default function BuildStatus({ project, onOpenBuild }: { project: string; onOpenBuild: () => void }) {
  const { state } = useBuildTranscript(project, LOG_TAIL);
  const [startedAt, setStartedAt] = useState(0);
  const [endedAt, setEndedAt] = useState(0);
  const [dismissed, setDismissed] = useState(false);
  const [open, setOpen] = useState(false);
  const [now, setNow] = useState(Date.now());
  const [error, setError] = useState('');
  const seen = useRef<{ running: boolean; runs: number } | null>(null);
  const initial = useRef(state); // the hook's empty state, before the first poll
  const lastStep = useRef('');
  const root = useRef<HTMLDivElement>(null);

  useEffect(() => { setStartedAt(0); setOpen(false); seen.current = null; }, [project]);
  useEffect(() => {
    if (state === initial.current) return;
    const change = buildRunChange(seen.current, state);
    if (change.started) { setStartedAt(Date.now()); setEndedAt(0); lastStep.current = ''; setDismissed(false); setError(''); }
    if (change.ended) setEndedAt(Date.now());
    seen.current = { running: state.running, runs: state.runs };
  }, [state]);

  const phase = buildPhase(state.running, state.runs, state.exitCode, state.text, state.cancelled);
  const end = endedAt || now; // the render that sees the build stop comes before the effect that records the end
  // Only runs seen starting in this session: a result left from before Studio opened is not news.
  // An open popover keeps a finished result until it is closed.
  const shown = startedAt > 0 && !dismissed && (open || buildStatusShown(state.label, phase, end, now));
  useEffect(() => {
    if (!shown) { setOpen(false); return; }
    const t = window.setInterval(() => setNow(Date.now()), 1000);
    return () => window.clearInterval(t);
  }, [shown]);

  const close = () => {
    setOpen(false);
    if (!state.running) setDismissed(true); // a finished result has been seen
  };
  const closeRef = useRef(close);
  closeRef.current = close;
  useEffect(() => {
    if (!open) return;
    const down = (event: PointerEvent) => {
      if (event.target instanceof Node && root.current?.contains(event.target)) return;
      closeRef.current();
    };
    const key = (event: KeyboardEvent) => { if (event.key === 'Escape') closeRef.current(); };
    window.addEventListener('pointerdown', down, true);
    window.addEventListener('keydown', key);
    // Scene and Game are native views: a click there reaches the page only as a window blur.
    const stopFocusLoss = closeOnWindowFocusLoss(window, () => closeRef.current());
    return () => {
      window.removeEventListener('pointerdown', down, true);
      window.removeEventListener('keydown', key);
      stopFocusLoss();
    };
  }, [open]);

  if (!shown) return null;
  const title = buildTitle(phase, state.label);
  // The `==> step` line scrolls out of the log tail during a long compile: keep the last one seen.
  const step = buildSteps(state.text).at(-1) || lastStep.current;
  lastStep.current = step;
  const progress = state.running ? nativeBuildProgress(state.text) : null;
  const elapsed = Math.max(0, Math.floor(((state.running ? now : end) - startedAt) / 1000));
  const time = Math.floor(elapsed / 60) + ':' + String(elapsed % 60).padStart(2, '0');
  const icon = phase === 'running' ? <StudioLoader size={12}/> : phase === 'ok' ? <CheckCircle2 size={12}/> :
    phase === 'cancelled' ? <Square size={12}/> : phase === 'missing-toolchain' ? <CircleAlert size={12}/> : <XCircle size={12}/>;
  const bar = (className: string) => state.running && <span role="progressbar" aria-label="Build progress" className={className}
    aria-valuemin={progress ? 0 : undefined} aria-valuemax={progress?.max} aria-valuenow={progress?.value}>
    <span className={progress ? '' : 'is-indeterminate'} style={progress ? { width: (100 * progress.value / progress.max) + '%' } : undefined}/>
  </span>;
  const cancel = () => void invoke('studio.buildCancel', {}).catch(e => setError(e instanceof Error ? e.message : String(e)));

  return <div ref={root} className={'build-status build-status--' + phase}>
    {open && <div className="build-status__popover" role="dialog" aria-label="Build progress">
      <div className="build-status__head">{icon}<strong>{title}</strong><span className="build-status__time">{time}</span></div>
      {(step || progress) && <span className="build-status__step">{progress ? progress.label + ' · ' + progress.action : step}</span>}
      {bar('build-status__bar build-status__bar--wide')}
      <pre className="build-status__log" aria-label="Last log lines">{lastLogLines(state.text).join('\n')}</pre>
      {error && <span className="build-status__error" role="alert">{error}</span>}
      <div className="build-status__actions">
        <StudioButton size="sm" variant="ghost" onClick={() => { close(); onOpenBuild(); }}><ExternalLink size={13}/>Open Build panel</StudioButton>
        {state.running && <StudioButton size="sm" onClick={cancel} title="Stop the running build and every process it started">Cancel build</StudioButton>}
      </div>
    </div>}
    <button type="button" className="build-status__toggle" aria-expanded={open} aria-haspopup="dialog"
      aria-label={title + (step ? ', ' + step : '') + '. Show build details'} onClick={() => open ? close() : setOpen(true)}>
      {icon}<b>{title}</b>{step && state.running && <span className="build-status__step">{step}</span>}
      {bar('build-status__bar')}
      <span className="build-status__time">{time}</span>
    </button>
  </div>;
}
