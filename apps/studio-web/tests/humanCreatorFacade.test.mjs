// Human Creator facade (docs/vivid.md § Layers and the Human Creator facade): panels reach studio.human*
// only through src/humanCreatorApi.ts, and every typed studio.human* method has a native handler in the
// native facade (StudioHumanCreator.cpp) or in the host (StudioHost.cpp, GPU capture paths).
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync, readdirSync, statSync } from 'node:fs';
import { join, relative } from 'node:path';
import { fileURLToPath } from 'node:url';

const web = fileURLToPath(new URL('..', import.meta.url));
const native = join(web, '..', 'studio-native');

function sources(dir) {
  return readdirSync(dir).flatMap(name => {
    const path = join(dir, name);
    if (statSync(path).isDirectory()) return sources(path);
    return /\.(ts|tsx)$/.test(name) ? [path] : [];
  });
}

test('panels call studio.human* only through invokeHuman', () => {
  const bare = /(?<![\w.])invoke\s*\(\s*(?:[^,()]*\?\s*)?['"`]studio\.human/;
  const offenders = sources(join(web, 'src'))
    .filter(path => !path.endsWith('humanCreatorApi.ts'))
    .filter(path => readFileSync(path, 'utf8').split('\n').some(line => bare.test(line) && !line.trim().startsWith('//')))
    .map(path => relative(web, path));
  assert.deepEqual(offenders, []);
});

test('every typed studio.human* method has a native handler', () => {
  const types = readFileSync(join(web, 'src', 'types.ts'), 'utf8');
  const union = types.match(/export type StudioMethod = ([^;]+);/)[1];
  const methods = [...union.matchAll(/'(studio\.human\w+)'/g)].map(m => m[1]);
  assert.ok(methods.length > 30, `expected the Human Creator methods, got ${methods.length}`);
  const facade = readFileSync(join(native, 'StudioHumanCreator.cpp'), 'utf8');
  const host = readFileSync(join(native, 'StudioHost.cpp'), 'utf8');
  const handled = m => facade.includes(`"${m}"`) || host.includes(`"${m}"`) ||
    (m.startsWith('studio.humanCreator') && facade.includes('"studio.humanCreator"'));
  assert.deepEqual(methods.filter(m => !handled(m)), []);
});

test('the native session routes studio.human* to the facade only', () => {
  const session = readFileSync(join(native, 'StudioSession.cpp'), 'utf8');
  assert.ok(session.includes('dispatchHuman(method,params,reply)'));
  assert.deepEqual([...session.matchAll(/"(studio\.human\w+)"/g)].map(m => m[1]), []);
  assert.ok(!/#include "engine\/character\/vivid\//.test(session));
  assert.ok(!/#include "engine\/character\/vivid\//.test(readFileSync(join(native, 'StudioSession.h'), 'utf8')));
});
