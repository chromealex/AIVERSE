// Human Creator facade of the HTML5 Studio (docs/vivid.md § Layers and the Human Creator facade).
// Every Human Creator window reaches native code through invokeHuman, never through a bare
// invoke('studio.human…'): the studio.human* methods are the one seam that a catalog plugin will
// take over (AIVERSE-SDK-HumanCreator). Native side: apps/studio-native/StudioHumanCreator.cpp.
// tests/humanCreatorFacade.test.mjs keeps panels on this module.
import { invoke } from './bridge';
import type { StudioMethod, StudioParams, StudioResult } from './types';

/** Facade revision: raise it when a studio.human* method changes its parameters or result. */
export const HUMAN_CREATOR_API_VERSION = 1;

export type HumanCreatorMethod = Extract<StudioMethod, `studio.human${string}`>;

export function isHumanCreatorMethod(method: string): method is HumanCreatorMethod {
  return method.startsWith('studio.human');
}

export function invokeHuman<M extends HumanCreatorMethod>(method: M, params: StudioParams[M]): Promise<StudioResult[M]> {
  return invoke(method, params);
}
