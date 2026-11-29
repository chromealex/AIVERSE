/**
 * Focus-loss dismissal for Studio menus and popovers.
 *
 * Accessibility clients do not always keep focus while they act: UI Automation
 * `Invoke` (Narrator, Windows) on a focused WebView2 delivers window `blur`, then
 * `focus`, and only then the synthetic `pointerdown` / `click`. A menu that closes
 * on the `blur` itself unmounts the item before its click arrives (issue #240).
 * So a blur only starts a short grace period: the menu closes when focus has not
 * come back by then, and a `focus` in between cancels the close.
 */
export const FOCUS_RETURN_GRACE_MS = 100;

export interface FocusLossEnv {
  /** Whether the page (document) has focus now. */
  hasFocus(): boolean;
  setTimeout(callback: () => void, ms: number): unknown;
  clearTimeout(handle: unknown): void;
}

function browserEnv(): FocusLossEnv {
  return {
    hasFocus: () => document.hasFocus(),
    setTimeout: (callback, ms) => window.setTimeout(callback, ms),
    clearTimeout: handle => window.clearTimeout(handle as number),
  };
}

/** One pending focus-loss check; `schedule` replaces a pending one, `cancel` drops it. */
export function focusLossTimer(env: FocusLossEnv = browserEnv(), graceMs = FOCUS_RETURN_GRACE_MS) {
  let handle: unknown = null;
  const cancel = () => {
    if (handle !== null) env.clearTimeout(handle);
    handle = null;
  };
  /** After the grace period calls `onLost` unless the page has focus and `stillFocused()` holds. */
  const schedule = (onLost: () => void, stillFocused: () => boolean = () => true) => {
    cancel();
    handle = env.setTimeout(() => {
      handle = null;
      if (!env.hasFocus() || !stillFocused()) onLost();
    }, graceMs);
  };
  return { schedule, cancel, pending: () => handle !== null };
}

/**
 * Calls `onLost` when the window loses focus and does not get it back within the
 * grace period. Returns a function that removes the listeners and any pending check.
 */
export function closeOnWindowFocusLoss(target: Pick<EventTarget, 'addEventListener' | 'removeEventListener'>,
  onLost: () => void, env: FocusLossEnv = browserEnv(), graceMs = FOCUS_RETURN_GRACE_MS): () => void {
  const timer = focusLossTimer(env, graceMs);
  const blur = () => timer.schedule(onLost);
  const focus = () => timer.cancel();
  target.addEventListener('blur', blur);
  target.addEventListener('focus', focus);
  return () => {
    timer.cancel();
    target.removeEventListener('blur', blur);
    target.removeEventListener('focus', focus);
  };
}
