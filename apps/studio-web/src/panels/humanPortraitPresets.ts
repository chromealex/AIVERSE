import type { HumanFaceShape, HumanLook, HumanLookInfo } from '../types';
import type { LookPart } from './humanCreatorSchema';

// Artist-authored individuals. Collection names organize the library only.
type Values = Record<string, number>;
const irises = {
  'Карие': [.14, .056, .025], 'Ореховые': [.25, .15, .055], 'Зелёные': [.105, .18, .11],
  'Серые': [.17, .21, .24], 'Голубые': [.095, .195, .31], 'Тёмно-карие': [.068, .029, .016],
} as const;
function portrait(region: string, name: string, tone: number, warmth: number, seed: number,
  pigment: number, red: number, eyes: keyof typeof irises, face: Values) {
  const [r, g, b] = irises[eyes];
  return { region, name, eyes, face,
    skin: { 'skinGen.tone': tone, 'skinGen.warmth': warmth, 'skinGen.seed': seed,
      'skinGen.amount': .74, 'skinGen.variation': .38, 'skinGen.flush': .23, 'skinGen.pores': .45,
      'skinGen.freckles': (seed % 11) / 16, 'skinGen.sheen': .36 },
    hair: { 'hair.melanin': pigment, 'hair.redness': red, 'brows.melanin': Math.min(1, pigment + .09),
      'beard.melanin': pigment, 'hair.dyeR': 1, 'hair.dyeG': 1, 'hair.dyeB': 1 },
    iris: { 'eyes.irisR': r, 'eyes.irisG': g, 'eyes.irisB': b, 'eyes.bakedIris': 0 },
  };
}
export const portraits = [
  portrait('Западная Африка', 'Ама', .83, .32, 317, .87, .09, 'Карие',
    { cheekForward: .024, jawWidth: -.035, mouthWidth: .04, noseTip: .01, lipVolume: .014 }),
  portrait('Западная Африка', 'Кофи', .68, -.18, 194, .96, .12, 'Тёмно-карие',
    { height: .045, jawWidth: .065, chinWidth: .035, noseBridge: .012, browForward: .015 }),
  portrait('Восточная Африка', 'Зури', .74, .07, 741, .78, .22, 'Ореховые',
    { width: -.04, cheekWidth: .036, chinLength: .02, eyeSpacing: .009, mouthWidth: -.015 }),
  portrait('Восточная Африка', 'Давит', .92, -.23, 286, .91, .05, 'Карие',
    { chinForward: .02, cheekForward: .025, height: -.024, noseWidth: .035, browHeight: -.01 }),
  portrait('Европа', 'Ирис', .15, -.28, 272, .23, .26, 'Голубые',
    { chinWidth: -.055, noseTip: .009, cheekWidth: .03, eyeHeight: .008, jawWidth: -.04 }),
  portrait('Европа', 'Лука', .38, .36, 904, .64, .31, 'Зелёные',
    { jawWidth: .068, noseForward: .022, cheekForward: .02, browForward: .009, chinLength: .02 }),
  portrait('Западная Азия', 'Лейла', .44, .4, 176, .86, .08, 'Зелёные',
    { height: .02, cheekForward: .025, noseBridge: .014, lipVolume: .011, jawWidth: -.045 }),
  portrait('Западная Азия', 'Омар', .57, .06, 875, .65, .38, 'Карие',
    { chinWidth: .055, noseLength: .025, width: -.029, browHeight: .01, mouthWidth: .025 }),
  portrait('Южная Азия', 'Мира', .62, .38, 405, .92, .07, 'Тёмно-карие',
    { width: .032, cheekForward: .02, noseTip: -.007, lipVolume: .018, chinForward: -.012 }),
  portrait('Южная Азия', 'Арджун', .46, -.1, 117, .78, .19, 'Ореховые',
    { height: .05, jawWidth: .026, chinLength: .018, noseBridge: .009, eyeSpacing: -.007 }),
  portrait('Восточная Азия', 'Юна', .25, .18, 855, .94, .06, 'Карие',
    { cheekWidth: .04, chinWidth: -.05, eyeSpacing: .013, noseTip: .008, mouthHeight: .005 }),
  portrait('Восточная Азия', 'Рэн', .42, -.15, 198, .68, .2, 'Тёмно-карие',
    { chinWidth: .034, jawWidth: .06, chinForward: .018, noseWidth: -.022, cheekForward: .012 }),
  portrait('Латинская Америка', 'Соль', .51, .33, 724, .47, .34, 'Ореховые',
    { mouthWidth: .045, cheekForward: .024, chinWidth: -.025, browHeight: .01, noseBridge: -.008 }),
  portrait('Латинская Америка', 'Матео', .32, -.08, 552, .84, .11, 'Серые',
    { width: -.032, chinForward: .021, noseLength: .03, jawWidth: .043, eyeHeight: -.006 }),
];
export type Portrait = typeof portraits[number];

export function blendPortrait(p: Portrait, look: HumanLook, face: HumanFaceShape | null,
  info: Pick<HumanLookInfo, 'schema' | 'faceSchema'>, locked: LookPart[], weight: number) {
  if (!Number.isFinite(weight) || weight < 0 || weight > 1) throw Error('Недопустимая сила смешивания');
  if (!weight) return { look, face };
  const values = { ...look.values };
  const mix = (a: number, b: number) => Math.round((a + (b - a) * weight) * 1e6) / 1e6;
  for (const [part, patch] of [['skin', p.skin], ['hair', p.hair], ['eyes', p.iris]] as const) {
    if (locked.includes(part)) continue;
    for (const [key, target] of Object.entries(patch)) {
      const field = info.schema.find(f => f.key === key);
      if (!field) continue;
      const current = look.values[key] ?? field.initial;
      values[key] = key === 'skinGen.seed' ? (weight < .5 ? current : target) : mix(current, target);
    }
  }
  let next = face;
  if (!locked.includes('face')) {
    if (!face?.meshes.length) throw Error('Выберите части головы во вкладке «Лицо» или закрепите лицо.');
    const shape: Values = {};
    for (const f of info.faceSchema) {
      const v = mix(face.values[f.key] ?? 0, p.face[f.key] ?? 0);
      if (v) shape[f.key] = Math.min(f.max, Math.max(f.min, v));
    }
    next = { ...face, values: shape };
  }
  return { look: { ...look, values }, face: next };
}
