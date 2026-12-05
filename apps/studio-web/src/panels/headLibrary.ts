import type { HumanFaceShape, HumanLook } from '../types';

export const headFamilies = {
  Female: { ama: 'Ама', zuri: 'Зури', iris: 'Ирис', leila: 'Лейла', mira: 'Мира', yuna: 'Юна', sol: 'Соль' },
  Male: { kofi: 'Кофи', dawit: 'Давит', luca: 'Лука', omar: 'Омар', arjun: 'Арджун', ren: 'Рэн', mateo: 'Матео' },
};
export const headStyles = { clay: 'Сравнение без текстуры и волос', bare: 'Без причёски', bob: 'Каре',
  short: 'Короткая', curls: 'Кудри', long: 'Длинные волосы', waves: 'Волнистые' };
export type Family = keyof typeof headFamilies;
export type Style = keyof typeof headStyles;
// Linear RGB, keyed to the source eye colours of the portrait library.
export function irisDefaults(id: string) {
  const [r, g, b] = id === 'iris' ? [.083, .113, .122]
    : ['leila', 'luca'].includes(id) ? [.10, .132, .073]
    : ['zuri', 'sol', 'arjun'].includes(id) ? [.21, .102, .035]
    : id === 'mateo' ? [.15, .18, .19] : [.101, .042, .017];
  return { 'eyes.irisR': r, 'eyes.irisG': g, 'eyes.irisB': b };
}

export function browPigment(id: string) {
  return ['ama', 'kofi', 'dawit', 'zuri'].includes(id) ? .89 : .68;
}

// Match the varying alpha densities of eyebrow001, 007 and 009.
export function browCoverage(id: string) {
  return ['iris', 'yuna', 'luca', 'ren'].includes(id) ? .91
    : ['zuri', 'leila', 'sol', 'kofi', 'omar', 'mateo'].includes(id) ? 1.08 : .94;
}

// Explicit material refresh upgrades a saved actor without remapping custom roles.
export function refreshPortraitLook(draft: HumanLook, recipe: HumanLook): HumanLook {
  const materials = { ...draft.materials };
  for (const name of ['Teeth', 'Tongue']) {
    if (recipe.materials[name] && !Object.hasOwn(materials, name)) materials[name] = recipe.materials[name];
  }
  return { ...draft, materials, values: { ...draft.values, ...recipe.values } };
}

export function headRecipe(family: Family, first: string, second: string, mix: number, style: Style, actor = false) {
  const names = headFamilies[family];
  if (!Object.hasOwn(names, first) || !Object.hasOwn(names, second) || !Object.hasOwn(headStyles, style)
    || !Number.isFinite(mix) || mix < 0 || mix > 1) throw Error('Несовместимые головы или вес');
  const identities: Record<string, number> = first === second || mix === 0 ? { [first]: 1 }
    : mix === 1 ? { [second]: 1 } : { [first]: 1 - mix, [second]: mix };
  const face: HumanFaceShape = { version: 1, meshes: ['VividHead'], values: {}, landmarks: [], identities };
  const look: HumanLook = { version: 1, values: {}, materials: {} };
  if (style !== 'clay') {
    look.materials = { Eyes: 'eyes', Skin: 'skin', Brows: 'brows', Lashes: 'lashes' };
    if (style !== 'bare') look.materials.Hair = 'hair';
    look.values = {
      ...irisDefaults(first),
      'brows.coverage': browCoverage(first), 'brows.melanin': browPigment(first), 'brows.fibreDetail': .88,
      'lashes.coverage': .78, 'lashes.cutoff': .49, 'eyes.lidShadow': .69,
      'eyes.bakedIris': 0, 'eyes.roughness': .36, 'eyes.tearFilm': .47, 'eyes.corneaIor': 1.376,
      'eyes.depth': .009, 'eyes.limbus': .42, 'eyes.leftU': .294, 'eyes.centerV': .703,
      'eyes.irisSize': .103, 'eyes.limbusWidth': .017, 'eyes.pupilSize': .038,
      'eyes.irisTexture': .94, 'eyes.scleraDetail': .31, 'eyes.scleraLightness': .53, 'eyes.redness': .18,
      'skin.roughness': .67, 'skin.pores': .70, 'skin.wrinkles': .16, 'skin.normal': 1.1,
      'skin.exposure': -.34, 'skin.saturation': .96, 'skin.complexion': .58, 'skin.vividLips': .64,
      'skin.scatter': .78, 'skin.scatterMm': 1.45, 'skin.hemoglobin': .57,
      'skin.transmission': .009, 'skin.freckles': .12, 'skin.freckleDensity': .64,
    };
  }
  if (actor) {
    look.materials.Outfit = 'cloth';
    if (style !== 'clay') {
      look.materials.Teeth = 'teeth';
      look.materials.Tongue = 'oral';
      look.values = {
        ...look.values,
        'hair.diffuseDetail': .9, 'hair.variation': .55, 'hair.rootDarkening': 0, 'hair.highlights': 0,
        'hair.shine': .15, 'hair.shineWidth': .32, 'hair.roughness': .61, 'hair.cutoff': .42,
      };
    }
  }
  const file = style === 'clay' ? 'clay' : first + '-' + style;
  return { path: (actor ? 'VividActors/' : 'VividHeads/') + family + '/' + file + '.gltf', face, look };
}
