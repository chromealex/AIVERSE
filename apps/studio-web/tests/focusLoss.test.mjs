import test from 'node:test';
import assert from 'node:assert/strict';
import { FOCUS_RETURN_GRACE_MS, closeOnWindowFocusLoss, focusLossTimer } from '../src/ui/focusLoss.ts';

/** Fake page focus and timers: `advance(ms)` runs due callbacks in order. */
function fakeEnv() {
  let now = 0, next = 1;
  const timers = new Map();
  const env = {
    focused: true,
    hasFocus: () => env.focused,
    setTimeout: (callback, ms) => { const id = next++; timers.set(id, { at: now + ms, callback }); return id; },
    clearTimeout: id => { timers.delete(id); },
    advance(ms) {
      now += ms;
      for (const [id, t] of [...timers].sort((a, b) => a[1].at - b[1].at)) {
        if (t.at > now || !timers.has(id)) continue;
        timers.delete(id);
        t.callback();
      }
    },
    pending: () => timers.size,
  };
  return env;
}

/** A menu that is open until onClose; an item click only acts while it is still mounted. */
function fakeMenu(env) {
  const window = new EventTarget();
  const menu = { open: true, ran: 0 };
  const stop = closeOnWindowFocusLoss(window, () => { menu.open = false; }, env);
  const blur = () => { env.focused = false; window.dispatchEvent(new Event('blur')); };
  const focus = () => { env.focused = true; window.dispatchEvent(new Event('focus')); };
  const click = () => { if (menu.open) { menu.open = false; menu.ran += 1; } };
  return { menu, stop, blur, focus, click, window };
}

test('UIA Invoke order (blur, focus, click) keeps the menu item actionable (#240)', () => {
  const env = fakeEnv();
  const m = fakeMenu(env);
  m.blur();
  m.focus();
  m.click();
  assert.equal(m.menu.ran, 1, 'the item ran');
  env.advance(FOCUS_RETURN_GRACE_MS * 2);
  assert.equal(env.pending(), 0, 'focus cancelled the pending close');
});

test('click arriving after the grace period still runs when focus came back', () => {
  const env = fakeEnv();
  const m = fakeMenu(env);
  m.blur();
  env.advance(FOCUS_RETURN_GRACE_MS / 2);
  m.focus();
  env.advance(FOCUS_RETURN_GRACE_MS * 3);
  assert.equal(m.menu.open, true);
  m.click();
  assert.equal(m.menu.ran, 1);
});

test('a real focus loss still closes the menu', () => {
  const env = fakeEnv();
  const m = fakeMenu(env);
  m.blur();
  env.advance(FOCUS_RETURN_GRACE_MS - 1);
  assert.equal(m.menu.open, true, 'not before the grace period');
  env.advance(1);
  assert.equal(m.menu.open, false, 'closed once focus did not come back');
  m.click();
  assert.equal(m.menu.ran, 0, 'an unmounted item does not run');
});

test('repeated blurs keep one pending close; dispose removes listeners and the timer', () => {
  const env = fakeEnv();
  const m = fakeMenu(env);
  m.blur(); m.blur(); m.blur();
  assert.equal(env.pending(), 1);
  m.stop();
  assert.equal(env.pending(), 0);
  env.advance(FOCUS_RETURN_GRACE_MS * 2);
  m.window.dispatchEvent(new Event('blur'));
  env.advance(FOCUS_RETURN_GRACE_MS * 2);
  assert.equal(m.menu.open, true, 'no close after dispose');
});

test('focusLossTimer: closes when focus is back on the page but not in the popover', () => {
  const env = fakeEnv();
  const timer = focusLossTimer(env);
  let inside = true, closed = 0;
  timer.schedule(() => { closed += 1; }, () => inside);
  env.advance(FOCUS_RETURN_GRACE_MS);
  assert.equal(closed, 0, 'focus returned inside: stays open');
  inside = false;
  timer.schedule(() => { closed += 1; }, () => inside);
  assert.equal(timer.pending(), true);
  env.advance(FOCUS_RETURN_GRACE_MS);
  assert.equal(closed, 1, 'focus moved elsewhere on the page: closes');
  timer.schedule(() => { closed += 1; });
  timer.cancel();
  env.advance(FOCUS_RETURN_GRACE_MS);
  assert.equal(closed, 1, 'cancel drops the pending close');
});
