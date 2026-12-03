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
  }
  if (actor) {
    look.materials.Outfit = 'cloth';
    if (style !== 'clay') {
      look.materials.Eyes = 'eyes';
      look.values = {
        'skin.roughness': .52, 'skin.pores': .46, 'skin.wrinkles': .12,
        'eyes.bakedIris': 1, 'eyes.roughness': .2, 'eyes.tearFilm': .72,
        'eyes.depth': .003, 'eyes.limbus': .18,
        'hair.variation': .42, 'hair.rootDarkening': .28, 'hair.highlights': .09,
        'hair.shine': .23, 'hair.roughness': .48, 'hair.cutoff': .32,
      };
    }
  }
  const file = style === 'clay' ? 'clay' : first + '-' + style;
  return { path: (actor ? 'VividActors/' : 'VividHeads/') + family + '/' + file + '.gltf', face, look };
}
