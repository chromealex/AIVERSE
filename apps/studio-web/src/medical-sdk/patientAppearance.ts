import type { HumanPreset } from '../types';

// Only reference assets in the current project. Legacy portrait-only entries
// can still be displayed when the source model is absent.
export function patientAppearance(saved: HumanPreset, models: readonly { guid?: string }[]) {
  const guid = saved.modelGuid;
  if (!guid || !models.some(model => model.guid === guid)) return { name: saved.name, look: saved.look };
  return { name: saved.name, look: saved.look, guid, face: saved.face ?? undefined };
}
