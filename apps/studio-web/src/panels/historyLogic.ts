import type { StudioProjectHistory, StudioAssetHistory, StudioParams } from '../types';
export type HistoryScope = 'map' | 'project' | 'assets';
export type HistoryDirection = 'undo' | 'redo';

/** Only navigate boundaries explicitly offered by the native owner. */
export function historyStepParams(history: StudioProjectHistory | StudioAssetHistory | null, direction: HistoryDirection, scope: 'project' | 'assets' = 'project', modelFolder = false): StudioParams['studio.assetHistoryStep'] | null {
  if (!history || history.scope !== scope || !history.version || history.strokeActive || history.blockedReason) return null;
  if (direction === 'undo' ? !history.canUndo : !history.canRedo) return null;
  if (modelFolder) {
    if (history.scope !== 'assets' || !(direction === 'undo' ? history.undoModelFolder : history.redoModelFolder)) return null;
    return { direction, expectedVersion: history.version, modelFolder: true };
  }
  return { direction, expectedVersion: history.version };
}
