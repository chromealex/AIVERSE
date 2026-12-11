import test from 'node:test';
import assert from 'node:assert/strict';
import {
  applyMenuContributions, contributeMenuItem, contributeSlot, contributionRevision, disposeOwner,
  overrideMenuItem, slotContributions, subscribeContributions
} from '../src/contributions.ts';

const noop = () => {};
const builtin = () => [{
  id: 'edit', label: 'Edit', items: () => [
    { id: 'undo', label: 'Undo', onSelect: noop },
    { id: 'dup', label: 'Duplicate', onSelect: noop },
    { id: 'del', label: 'Delete', disabled: false, onSelect: noop },
    { id: 'look', label: 'Appearance', onSelect: noop, children: [{ id: 'dark', label: 'Dark theme', onSelect: noop }] },
  ],
}];
const ids = menus => menus[0].items().map(i => i.id);

test('plugins add items to menus and submenus in the requested place', () => {
  const ran = [];
  const a = contributeMenuItem('vision-sdk', 'edit', { id: 'review', label: 'Review', after: 'undo', run: () => ran.push('review') });
  const b = contributeMenuItem('vision-sdk', 'edit', { id: 'last', label: 'Last', run: noop });
  const c = contributeMenuItem('vision-sdk', 'edit/look', { id: 'contrast', label: 'High contrast', before: 'dark', checked: () => true, run: noop });
  const menus = applyMenuContributions(builtin());
  assert.deepEqual(ids(menus), ['undo', 'vision-sdk:review', 'dup', 'del', 'look', 'vision-sdk:last']);
  const look = menus[0].items().find(i => i.id === 'look');
  assert.deepEqual(look.children.map(i => i.id), ['vision-sdk:contrast', 'dark']);
  assert.equal(look.children[0].checked, true);
  menus[0].items()[1].onSelect();
  assert.deepEqual(ran, ['review']);
  for (const d of [a, b, c]) d.dispose();
  assert.deepEqual(ids(applyMenuContributions(builtin())), ['undo', 'dup', 'del', 'look']);
});

test('plugins rename, disable and hide built-in items but cannot enable them', () => {
  const o1 = overrideMenuItem('vision-sdk', 'edit/dup', { label: 'Clone' });
  const o2 = overrideMenuItem('vision-sdk', 'edit/undo', { hidden: true });
  const o3 = overrideMenuItem('vision-sdk', 'edit/del', { disabled: true });
  const o4 = overrideMenuItem('vision-sdk', 'edit/look/dark', { hidden: true });
  let items = applyMenuContributions(builtin())[0].items();
  assert.deepEqual(items.map(i => i.id), ['dup', 'del', 'look']);
  assert.equal(items[0].label, 'Clone');
  assert.equal(items[1].disabled, true);
  assert.deepEqual(items[2].children, []);
  for (const d of [o1, o2, o3, o4]) d.dispose();
  const disabled = [{ id: 'edit', label: 'Edit', items: () => [{ id: 'del', label: 'Delete', disabled: true, onSelect: noop }] }];
  const o5 = overrideMenuItem('vision-sdk', 'edit/del', { disabled: false });
  items = applyMenuContributions(disabled)[0].items();
  assert.equal(items[0].disabled, true);
  o5.dispose();
});

test('slots keep order, and disposing an owner removes all of its contributions', () => {
  contributeSlot('vision-sdk', 'inspector.sections', { id: 'b', order: 2, render: () => 'B' });
  contributeSlot('studio', 'inspector.sections', { id: 'a', order: 1, render: () => 'A' });
  contributeMenuItem('vision-sdk', 'edit', { id: 'x', label: 'X', run: noop });
  overrideMenuItem('vision-sdk', 'edit/undo', { hidden: true });
  assert.deepEqual(slotContributions('inspector.sections').map(e => e.key), ['studio:a', 'vision-sdk:b']);
  let calls = 0;
  const stop = subscribeContributions(() => calls++);
  const before = contributionRevision();
  disposeOwner('vision-sdk');
  assert.equal(calls, 1);
  assert.ok(contributionRevision() > before);
  assert.deepEqual(slotContributions('inspector.sections').map(e => e.key), ['studio:a']);
  assert.deepEqual(ids(applyMenuContributions(builtin())), ['undo', 'dup', 'del', 'look']);
  disposeOwner('studio');
  disposeOwner('vision-sdk');
  assert.equal(calls, 2);
  stop();
});

test('invalid owners, ids and duplicates are rejected', () => {
  assert.throws(() => contributeMenuItem('Vision', 'edit', { id: 'a', label: 'A', run: noop }), /owner/);
  assert.throws(() => contributeMenuItem('vision-sdk', '../edit', { id: 'a', label: 'A', run: noop }), /menu path/);
  assert.throws(() => contributeMenuItem('vision-sdk', 'edit', { id: 'a b', label: 'A', run: noop }), /item id/);
  assert.throws(() => contributeMenuItem('vision-sdk', 'edit', { id: 'a', label: '', run: noop }), /label/);
  assert.throws(() => overrideMenuItem('vision-sdk', 'edit', { hidden: true }), /item path/);
  assert.throws(() => contributeSlot('vision-sdk', 'bad slot', { id: 'a', render: noop }), /slot id/);
  const d = contributeMenuItem('vision-sdk', 'edit', { id: 'a', label: 'A', run: noop });
  assert.throws(() => contributeMenuItem('vision-sdk', 'edit', { id: 'a', label: 'A', run: noop }), /Duplicate/);
  d.dispose();
  d.dispose();
});
