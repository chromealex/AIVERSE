import type { HumanFaceShape, HumanLook } from '../types';

export const headFamilies = {
  Female: { ama: 'Ама', zuri: 'Зури', iris: 'Ирис', leila: 'Лейла', mira: 'Мира', yuna: 'Юна', sol: 'Соль' },
  Male: { kofi: 'Кофи', dawit: 'Давит', luca: 'Лука', omar: 'Омар', arjun: 'Арджун', ren: 'Рэн', mateo: 'Матео' },
};
export const headStyles = { clay: 'Сравнение без текстуры и волос', bare: 'Без причёски', bob: 'Каре',
  short: 'Короткая', curls: 'Кудри', long: 'Длинные волосы', waves: 'Волнистые' };
export type Family = keyof typeof headFamilies;
export type Style = keyof typeof headStyles;
export function headRecipe(family: Family, first: string, second: string, mix: number, style: Style, actor = false) {
  const names = headFamilies[family];
  if (!Object.hasOwn(names, first) || !Object.hasOwn(names, second) || !Object.hasOwn(headStyles, style)
    || !Number.isFinite(mix) || mix < 0 || mix > 1) throw Error('Несовместимые головы или вес');
  const identities: Record<string, number> = first === second || mix === 0 ? { [first]: 1 }
    : mix === 1 ? { [second]: 1 } : { [first]: 1 - mix, [second]: mix };
  const face: HumanFaceShape = { version: 1, meshes: ['VividHead'], values: {}, landmarks: [], identities };
  const look: HumanLook = { version: 1, values: {}, materials: {} };
  if (style !== 'clay') {
    look.materials = { Skin: 'skin', Brows: 'brows', Lashes: 'lashes' };
    if (style !== 'bare') look.materials.Hair = 'hair';
    look.values = {
      'skin.roughness': .67, 'skin.pores': .70, 'skin.wrinkles': .16, 'skin.normal': .83,
      'skin.exposure': -.34, 'skin.saturation': .96, 'skin.complexion': .58, 'skin.vividLips': .64,
      'skin.scatter': .78, 'skin.scatterMm': 1.45, 'skin.hemoglobin': .57,
      'skin.transmission': .009, 'skin.freckles': .12, 'skin.freckleDensity': .64,
    };
  }
  if (actor) {
    look.materials.Outfit = 'cloth';
    if (style !== 'clay') {
      look.materials.Eyes = 'eyes';
      look.values = {
        ...look.values,
        'brows.coverage': .82, 'brows.melanin': .52,
        'eyes.bakedIris': 1, 'eyes.roughness': .2, 'eyes.tearFilm': .72,
        'eyes.depth': .006, 'eyes.limbus': .52, 'eyes.leftU': .294, 'eyes.centerV': .703,
        'eyes.irisSize': .105, 'eyes.limbusWidth': .009,
        'hair.diffuseDetail': .9, 'hair.variation': .55, 'hair.rootDarkening': 0, 'hair.highlights': 0,
        'hair.shine': .29, 'hair.shineWidth': .34, 'hair.roughness': .52, 'hair.cutoff': .36,
      };
    }
  }
  const file = style === 'clay' ? 'clay' : first + '-' + style;
  return { path: (actor ? 'VividActors/' : 'VividHeads/') + family + '/' + file + '.gltf', face, look };
}
