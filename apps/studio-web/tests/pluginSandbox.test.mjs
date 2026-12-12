import test from 'node:test';
import assert from 'node:assert/strict';
import { methodAllowed, knownPermission } from '../src/pluginPermissions.ts';
import { createSandboxRpc } from '../src/pluginSandbox.ts';

test('permissions: methods by permission, ops by name or prefix, everything else refused', () => {
  assert.ok(methodAllowed(['project.read'], 'studio.snapshot', {}));
  assert.ok(!methodAllowed(['project.read'], 'studio.setProperty', {}));
  assert.ok(methodAllowed(['project.write'], 'studio.setProperty', {}));
  assert.ok(!methodAllowed(['project.read', 'project.write'], 'studio.pluginManager', {}));
  assert.ok(!methodAllowed(['project.read'], 'studio.save', {}));
  assert.ok(methodAllowed(['ops:outline_*'], 'studio.op', { op: 'outline_count' }));
  assert.ok(!methodAllowed(['ops:outline_*'], 'studio.op', { op: 'terrain_raise' }));
  assert.ok(methodAllowed(['ops:outline_count'], 'studio.op', { op: 'outline_count' }));
  assert.ok(!methodAllowed(['ops:outline_count'], 'studio.op', { op: 'outline_count_all' }));
  assert.ok(!methodAllowed(['ops:outline_*'], 'studio.op', { op: '../x' }));
  assert.ok(!methodAllowed(['ops:outline_*'], 'studio.op', null));
  assert.ok(!methodAllowed([], 'studio.snapshot', {}));
  assert.ok(knownPermission('project.read') && knownPermission('ops:a_*') && !knownPermission('fs.write') && !knownPermission('ops:*'));
});

function fixture(mode = 'background', permissions = ['project.read']) {
  const posted = [], calls = [], added = [], disposed = [], store = new Map();
  const disposable = name => ({ dispose: () => disposed.push(name) });
  const rpc = createSandboxRpc({
    plugin: { id: 'outline', version: '1.0.0', title: 'Outline', permissions }, mode,
    invoke: async (method, params) => { calls.push([method, params]); return { ok: method }; },
    menus: { add: (menu, item) => { added.push([menu, item]); return disposable('menu:' + item.id); },
      override: (path, patch) => { added.push([path, patch]); return disposable('override:' + path); } },
    registerWindow: window => { added.push(['window', window]); return disposable('window:' + window); },
    storage: { get: k => store.get(k) ?? null, set: (k, v) => store.set(k, v), remove: k => store.delete(k) },
    post: m => posted.push(m),
  });
  return { rpc, posted, calls, added, disposed, store };
}

test('rpc: allowed invoke reaches the bridge, refused one never does', async () => {
  const f = fixture();
  await f.rpc.handle({ id: 1, op: 'invoke', args: { method: 'studio.snapshot', params: {} } });
  await f.rpc.handle({ id: 2, op: 'invoke', args: { method: 'studio.entityDelete', params: { id: 'e1' } } });
  await f.rpc.handle({ id: 3, op: 'nope', args: {} });
  assert.deepEqual(f.calls, [['studio.snapshot', {}]]);
  assert.deepEqual(f.posted[0], { type: 'aiverse-plugin-reply', id: 1, result: { ok: 'studio.snapshot' } });
  assert.match(f.posted[1].error, /Permission denied: studio.entityDelete/);
  assert.match(f.posted[2].error, /Unknown plugin request/);
});

test('rpc: menus run back in the frame, only plain fields pass, handles dispose', async () => {
  const f = fixture();
  await f.rpc.handle({ id: 1, op: 'menu.add', args: { menu: 'window', item: { id: 'count', label: 'Count', onSelect: 'x', run: 'y' } } });
  const [menu, item] = f.added[0];
  assert.equal(menu, 'window');
  assert.deepEqual(Object.keys(item).sort(), ['id', 'label', 'run']);
  item.run();
  assert.deepEqual(f.posted.at(-1), { type: 'aiverse-plugin-command', id: 'count' });
  await f.rpc.handle({ id: 2, op: 'menu.override', args: { path: 'edit/dup', patch: { hidden: true, onSelect: 1 } } });
  assert.deepEqual(f.added[1], ['edit/dup', { hidden: true }]);
  await f.rpc.handle({ id: 3, op: 'window.register', args: { window: 'main' } });
  const handle = f.posted[0].result;
  await f.rpc.handle({ id: 4, op: 'dispose', args: { handle } });
  assert.deepEqual(f.disposed, ['menu:count']);
  f.rpc.dispose();
  assert.deepEqual(f.disposed.sort(), ['menu:count', 'override:edit/dup', 'window:main']);
});

test('rpc: a window frame may read and call but not add menus; storage is per plugin', async () => {
  const f = fixture('window');
  await f.rpc.handle({ id: 1, op: 'menu.add', args: { menu: 'window', item: { id: 'x', label: 'X' } } });
  assert.match(f.posted[0].error, /Only activate/);
  await f.rpc.handle({ id: 2, op: 'storage.set', args: { key: 'k', value: 5 } });
  await f.rpc.handle({ id: 3, op: 'storage.get', args: { key: 'k' } });
  assert.equal(f.posted[2].result, '5');
});
