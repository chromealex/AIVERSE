/** Pure helpers of the Publish / Build panel (tested without React). */
export type BuildPhase = 'idle' | 'running' | 'ok' | 'failed' | 'missing-toolchain' | 'cancelled';

export function formatBytes(bytes: unknown): string {
  const n = typeof bytes === 'number' && Number.isFinite(bytes) ? bytes : 0;
  if (n >= 1024 * 1024 * 1024) return (n / 1024 / 1024 / 1024).toFixed(2) + ' GB';
  if (n >= 1024 * 1024) return (n / 1024 / 1024).toFixed(1) + ' MB';
  if (n >= 1024) return Math.round(n / 1024) + ' KB';
  return Math.round(n) + ' B';
}
/** aiversebuild prints `==> step` for every stage: the latest one is the current stage. */
export function buildSteps(log: string): string[] {
  const out: string[] = [];
  for (const line of log.split('\n')) if (line.startsWith('==> ')) out.push(line.slice(4).trim());
  return out;
}
/** Last completed Ninja action or CMake Makefile progress line in a native build. */
export function nativeBuildProgress(log: string) {
  let latest: { value: number; max: number; label: string; action: string } | null = null;
  for (const line of log.matchAll(/^\[\s*(\d+)(?:\/(\d+)|%)\]\s+([^\r\n]+)/gm)) {
    const value = Number(line[1]), max = line[2] ? Number(line[2]) : 100;
    if (max > 0 && value <= max)
      latest = {value, max, label: line[2] ? value + ' / ' + max : value + '%', action: line[3]};
  }
  return latest;
}

/** `AIVERSE_MISSING_TOOLCHAIN <target>: id, id` (exit code 3): the tools a build stopped on. */
export function missingToolchain(log: string): { target: string; ids: string[] } | null {
  const m = /AIVERSE_MISSING_TOOLCHAIN ([a-z0-9-]+):\s*([^\n]*)/.exec(log);
  if (!m) return null;
  return { target: m[1], ids: m[2].split(/[,\s]+/).map(s => s.trim()).filter(Boolean) };
}
export function buildPhase(running: boolean, runs: number, exitCode: number, log: string, cancelled = false): BuildPhase {
  if (running) return 'running';
  if (cancelled) return 'cancelled';
  if (!runs && !log) return 'idle';
  if (exitCode === 0 && /=== OK ===/.test(log)) return 'ok';
  if (missingToolchain(log)) return 'missing-toolchain';
  return /=== (OK|FAILED) ===/.test(log) || runs ? (exitCode === 0 ? 'ok' : 'failed') : 'idle';
}
/** Error lines worth showing above the log (aiversebuild prints them in Russian: "ОШИБКА:"). */
export function buildErrors(log: string, limit = 6): string[] {
  const out: string[] = [];
  for (const line of log.split('\n')) {
    const t = line.trim();
    if (/^(ОШИБКА|ERROR|error)[:\s]/.test(t) || /\berror:/.test(t)) out.push(t);
  }
  return out.slice(-limit);
}
/** Label of the running/last run → which target and whether it was a size estimate. */
export function runTarget(label: string): { target: string; estimate: boolean } {
  if (label === 'native-editor') return { target: 'Studio with project modules', estimate: false };
  if (label === 'estimate') return { target: '', estimate: true };
  return { target: label.startsWith('build-') ? label.slice(6) : '', estimate: false };
}
/** Headline of a run: "Building web", "Build failed", "Tool installation cancelled"… */
export function buildTitle(phase: BuildPhase, label: string, fallbackTarget = ''): string {
  const run = runTarget(label), tools = label.startsWith('toolchain-');
  const what = tools ? 'Tool installation' : run.estimate ? 'Size estimate' : 'Build';
  switch (phase) {
    case 'running': return tools ? 'Installing tools' : run.estimate ? 'Estimating size' : 'Building ' + (run.target || fallbackTarget);
    case 'ok': return tools ? 'Tool installation complete' : run.estimate ? 'Estimate ready' : 'Build succeeded';
    case 'failed': return what + ' failed';
    case 'missing-toolchain': return 'Missing tools';
    case 'cancelled': return what + ' cancelled';
    default: return 'Ready';
  }
}
/** How long the status bar keeps a finished build that succeeded or was cancelled. A failure stays until seen. */
export const BUILD_STATUS_LINGER_MS = 8000;
/** Whether the status bar shows a run. Size estimates run on their own after every setting change: not shown. */
export function buildStatusShown(label: string, phase: BuildPhase, endedAt: number, now: number): boolean {
  if (!label || runTarget(label).estimate) return false;
  if (phase === 'running' || phase === 'failed' || phase === 'missing-toolchain') return true;
  return (phase === 'ok' || phase === 'cancelled') && now - endedAt < BUILD_STATUS_LINGER_MS;
}
/** Last non-empty log lines, for a short preview. */
export function lastLogLines(log: string, count = 4): string[] {
  return log.split('\n').map(line => line.trimEnd()).filter(Boolean).slice(-count);
}
/** What a build-log poll means for the status bar. A short run can start and end between two polls:
 * `runs` then grows although `running` was never seen. `seen` is null before the first poll. */
export function buildRunChange(seen: { running: boolean; runs: number } | null, next: { running: boolean; runs: number }) {
  const missed = !!seen && !seen.running && !next.running && next.runs > seen.runs;
  return { started: (next.running && !seen?.running) || missed, ended: !next.running && (!!seen?.running || missed) };
}
