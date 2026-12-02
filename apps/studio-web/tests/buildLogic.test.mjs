import test from 'node:test';
import assert from 'node:assert/strict';
import { BUILD_STATUS_LINGER_MS, buildErrors, buildPhase, buildRunChange, buildStatusShown, buildSteps, buildTitle, formatBytes, lastLogLines, missingToolchain, nativeBuildProgress, runTarget } from '../src/panels/buildLogic.ts';

test('native build progress follows the most recent valid generator output', () => {
  assert.deepEqual(nativeBuildProgress('[0/2] Re-checking directories\n[125/1770] Building Model.cpp.o\nwarning: unused'), {
    value:125,max:1770,label:'125 / 1770',action:'Building Model.cpp.o'
  });
  assert.deepEqual(nativeBuildProgress('[  8%] Built target core\n[101%] invalid'), {
    value:8,max:100,label:'8%',action:'Built target core'
  });
  assert.equal(nativeBuildProgress('[0/0] empty\nConfiguring done'),null);
});

test('bytes', () => {
  assert.equal(formatBytes(512), '512 B');
  assert.equal(formatBytes(2048), '2 KB');
  assert.equal(formatBytes(5 * 1024 * 1024), '5.0 MB');
  assert.equal(formatBytes('x'), '0 B');
});
test('steps, errors and missing toolchains from the aiversebuild log', () => {
  const log = '$ aiversebuild --target web\n\n==> Пак контента\n    ok\n\n==> Сборка web\nОШИБКА: для сборки web не хватает: Emscripten.\nAIVERSE_MISSING_TOOLCHAIN web: emsdk, cmake\n\n=== FAILED ===\n';
  assert.deepEqual(buildSteps(log), ['Пак контента', 'Сборка web']);
  assert.deepEqual(missingToolchain(log), { target: 'web', ids: ['emsdk', 'cmake'] });
  assert.deepEqual(buildErrors(log), ['ОШИБКА: для сборки web не хватает: Emscripten.']);
  assert.equal(buildPhase(false, 1, 3, log), 'missing-toolchain');
  assert.equal(buildPhase(true, 0, 0, log), 'running');
  assert.equal(buildPhase(false, 0, 0, ''), 'idle');
  assert.equal(buildPhase(false, 1, 0, 'x\n=== OK ===\n'), 'ok');
  assert.equal(buildPhase(false, 1, 1, 'x\n=== FAILED ===\n'), 'failed');
  assert.equal(buildPhase(false, 1, 143, 'x\n=== CANCELLED ===\n', true), 'cancelled');
  assert.equal(buildPhase(true, 0, 0, '', true), 'running');
});
test('run label', () => {
  assert.deepEqual(runTarget('native-editor'), { target: 'Studio with project modules', estimate: false });
  assert.deepEqual(runTarget('build-ios'), { target: 'ios', estimate: false });
  assert.deepEqual(runTarget('estimate'), { target: '', estimate: true });
});

test('buildTitle names the run and its result', () => {
  assert.equal(buildTitle('running', 'build-web'), 'Building web');
  assert.equal(buildTitle('running', '', 'android'), 'Building android');
  assert.equal(buildTitle('running', 'estimate'), 'Estimating size');
  assert.equal(buildTitle('running', 'toolchain-web'), 'Installing tools');
  assert.equal(buildTitle('ok', 'build-web'), 'Build succeeded');
  assert.equal(buildTitle('failed', 'toolchain-web'), 'Tool installation failed');
  assert.equal(buildTitle('cancelled', 'estimate'), 'Size estimate cancelled');
  assert.equal(buildTitle('missing-toolchain', 'build-web'), 'Missing tools');
  assert.equal(buildTitle('idle', ''), 'Ready');
});

test('buildStatusShown: running and failures stay, success fades, estimates never show', () => {
  const end = 1000, later = end + BUILD_STATUS_LINGER_MS;
  assert.equal(buildStatusShown('build-web', 'running', 0, later), true);
  assert.equal(buildStatusShown('native-editor', 'running', 0, later), true);
  assert.equal(buildStatusShown('estimate', 'running', 0, 0), false);
  assert.equal(buildStatusShown('', 'running', 0, 0), false);
  assert.equal(buildStatusShown('build-web', 'ok', end, later - 1), true);
  assert.equal(buildStatusShown('build-web', 'ok', end, later), false);
  assert.equal(buildStatusShown('build-web', 'cancelled', end, later), false);
  assert.equal(buildStatusShown('build-web', 'failed', end, later * 10), true);
  assert.equal(buildStatusShown('build-web', 'missing-toolchain', end, later * 10), true);
  assert.equal(buildStatusShown('build-web', 'idle', end, end), false);
});

test('lastLogLines keeps the last non-empty lines', () => {
  assert.deepEqual(lastLogLines('a\n\nb  \nc\nd\ne\n', 3), ['c', 'd', 'e']);
  assert.deepEqual(lastLogLines(''), []);
});

test('buildRunChange: start, end, and a short run that finished between two polls', () => {
  const none = { started: false, ended: false };
  assert.deepEqual(buildRunChange(null, { running: false, runs: 3 }), none); // first poll: an old result is not news
  assert.deepEqual(buildRunChange(null, { running: true, runs: 3 }), { started: true, ended: false });
  assert.deepEqual(buildRunChange({ running: false, runs: 3 }, { running: true, runs: 3 }), { started: true, ended: false });
  assert.deepEqual(buildRunChange({ running: true, runs: 3 }, { running: true, runs: 3 }), none);
  assert.deepEqual(buildRunChange({ running: true, runs: 3 }, { running: false, runs: 4 }), { started: false, ended: true });
  assert.deepEqual(buildRunChange({ running: false, runs: 4 }, { running: false, runs: 5 }), { started: true, ended: true });
  assert.deepEqual(buildRunChange({ running: false, runs: 5 }, { running: false, runs: 5 }), none);
});
