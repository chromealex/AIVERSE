// Shared ARCHON presets, default catalogs, and pure Bridge form validation helpers
// for the Studio Building & Bridge Generator panel.

import type {
  StudioBuildingFeature,
  StudioBuildingFeatureKind,
  StudioBuildingRequest,
  StudioBridgeMaterial,
  StudioBridgeOption,
  StudioBridgeRequest,
  StudioBridgeScheme,
} from '../../types';

export const explainError = (error: unknown): string =>
  error instanceof Error ? error.message : String(error);

export const asNumber = (raw: string): number =>
  raw.trim() === '' ? NaN : Number(raw);

export const settingLabel = (id: string): string =>
  ({
    'medieval-fantasy': 'Medieval Fantasy',
    'dark-fantasy': 'Dark Fantasy',
    steampunk: 'Steampunk',
    cyberpunk: 'Cyberpunk',
    'scifi-space': 'Sci-Fi / Space',
    scifi: 'Sci-Fi (original)',
    'alien-civilization': 'Alien Civilization',
    'post-apocalypse': 'Post-Apocalypse',
    'industrial-steel': 'Industrial Steel',
    modern: 'Modern / Contemporary',
    'ancient-civilizations': 'Ancient Civilizations',
    'asian-historical': 'Asian Historical',
    solarpunk: 'Solarpunk',
    underwater: 'Underwater',
  } as Record<string, string>)[id] ?? id;

export const makeBuildingFeature = (kind: StudioBuildingFeatureKind): StudioBuildingFeature => ({
  kind,
  side: kind === 'fire-escape' || kind === 'ladder' ? 'right' : 'front',
  count: 1,
  width:
    kind === 'large-gate' ? 5
    : kind === 'small-gate' ? 2.7
    : kind === 'sliding-roof' ? 5
    : kind === 'window' ? 1.6
    : kind === 'stairs' ? 2.6
    : kind === 'elevator' ? 2
    : kind === 'fire-escape' ? 1.2
    : kind === 'ladder' ? 0.55
    : 1.2,
  height:
    kind === 'large-gate' ? 4.5
    : kind === 'small-gate' ? 2.9
    : kind === 'sliding-roof' ? 0
    : kind === 'window' ? 1.1
    : 2.35,
  depth:
    kind === 'sliding-roof' ? 5
    : kind === 'stairs' ? 6.6
    : kind === 'elevator' ? 2.2
    : kind === 'fire-escape' ? 1.35
    : 0,
  open: 0,
  position: -1,
  positionZ: -1,
  spacing: 0.35,
  floor: 0,
  sill: 0.9,
  ...(kind === 'stairs' ? { stairKind: 'switchback' as const, stairMaterial: 'rc' as const } : {}),
  ...(kind === 'elevator' ? { shaftKind: 'concrete' as const } : {}),
  ...(kind === 'fire-escape' ? { stairMaterial: 'steel' as const, roofAccess: true } : {}),
  ...(kind === 'ladder' ? { stairMaterial: 'steel' as const, safetyCage: true, roofAccess: true } : {}),
});

export const PROPERTY_LABELS: Record<StudioBuildingFeatureKind, string> = {
  'large-gate': 'Large vehicle gates',
  'small-gate': 'Small gates',
  'personnel-door': 'Personnel entrances',
  'sliding-roof': 'Retractable roof',
  window: 'Windows / glazing',
  stairs: 'Blondel stairs (2a+b)',
  elevator: 'Lift shaft / platform',
  'fire-escape': 'NYC exterior fire escape',
  ladder: 'Exterior vertical ladder',
};

export const DEFAULT_BRIDGE_SCHEMES: StudioBridgeOption[] = [
  { id: 'beam', name: 'Beam (simply supported)' },
  { id: 'continuous-beam', name: 'Continuous beam (haunched)' },
  { id: 'cantilever', name: 'Cantilever (Gerber)' },
  { id: 'frame', name: 'Rigid frame (slanted legs)' },
  { id: 'frame-suspended', name: 'Frame-suspended' },
  { id: 'arch-under', name: 'Arch under-deck (viaduct)' },
  { id: 'arch-through', name: 'Arch through / tied-arch' },
  { id: 'truss-deck', name: 'Deck truss (under-deck)' },
  { id: 'truss-through', name: 'Through truss (over-deck)' },
  { id: 'cable-stayed', name: 'Cable-stayed (pylons + fan)' },
  { id: 'suspension', name: 'Suspension (catenary cables)' },
  { id: 'combined', name: 'Combined (arch + truss + hangers)' },
  { id: 'movable-bascule', name: 'Movable bascule (double-leaf)' },
  { id: 'movable-lift', name: 'Movable vertical-lift' },
  { id: 'movable-swing', name: 'Movable swing (central pivot)' },
  { id: 'pontoon', name: 'Pontoon (floating NEREID)' },
];

export const DEFAULT_BRIDGE_MATERIALS: StudioBridgeOption[] = [
  { id: 'steel', name: 'Structural steel' },
  { id: 'rc-prestressed', name: 'Prestressed concrete box' },
  { id: 'rc-precast', name: 'Precast RC beams' },
  { id: 'stone', name: 'Stone masonry' },
  { id: 'timber', name: 'Timber trestle' },
];

export interface BuildingStarterTemplate {
  styleId: string;
  mode: 'features' | 'preset';
  role?: string;
  width: string;
  height: string;
  depth: string;
  seed: string;
  footingDepth: string;
  facadeSign: string;
  floors?: string;
  roomsX?: string;
  roomsZ?: string;
  floorFootprints?: string[][];
  cornerChamfers?: [number, number, number, number];
  interiorProfile?: NonNullable<StudioBuildingRequest['interiorProfile']>;
  furnitureDensity?: number;
  interiorLighting?: boolean;
  interiorDecor?: boolean;
  pgsExterior?: boolean;
  features?: StudioBuildingFeature[];
  statusMessage: string;
}

export const BUILDING_STARTER_TEMPLATES: Record<string, BuildingStarterTemplate> = {
  'hotel-renaissance': {
    styleId: 'modern',
    mode: 'preset',
    role: 'hotel-renaissance',
    width: '28',
    height: '17',
    depth: '16',
    seed: '101',
    footingDepth: '1.5',
    facadeSign: 'RENAISSANCE',
    statusMessage: 'Loaded template: Hotel Renaissance (diagrid glass facade + entrance canopy).',
  },
  'commercial-mall': {
    styleId: 'modern',
    mode: 'preset',
    role: 'commercial-mall',
    width: '30',
    height: '12.5',
    depth: '20',
    seed: '202',
    footingDepth: '1.5',
    facadeSign: 'ТОРГОВЫЙ ЦЕНТР',
    statusMessage: 'Loaded template: Commercial Mall (rooftop steel truss sign + panoramic curtain glass).',
  },
  'police-station': {
    styleId: 'modern',
    mode: 'features',
    width: '24',
    height: '8.2',
    depth: '16',
    seed: '107',
    floors: '2',
    roomsX: '3',
    roomsZ: '2',
    floorFootprints: [['111', '111'], ['110', '111']],
    interiorProfile: 'office',
    furnitureDensity: 2,
    interiorLighting: true,
    interiorDecor: true,
    pgsExterior: true,
    footingDepth: '1.5',
    facadeSign: 'ПОЛИЦИЯ',
    features: [
      { ...makeBuildingFeature('personnel-door'), side: 'front', floor: 0, position: 4, width: 2, height: 2.4, open: 0.5 },
      { ...makeBuildingFeature('small-gate'), side: 'front', floor: 0, position: 20, width: 3.4, height: 2.8, open: 0.35 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 0, count: 2, position: 12, width: 2, height: 1.5, sill: 0.95, spacing: 0.8 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 1, count: 3, position: 8, width: 2.2, height: 1.6, sill: 0.9, spacing: 1 },
      { ...makeBuildingFeature('window'), side: 'left', floor: 1, count: 2, position: 8, width: 1.8, height: 1.5, sill: 0.9, spacing: 1.2 },
      { ...makeBuildingFeature('stairs'), stairKind: 'switchback', stairMaterial: 'rc', position: 4, positionZ: 12, width: 2.8, depth: 6, landingDepth: 1.25 },
      { ...makeBuildingFeature('ladder'), side: 'right', position: 12, width: 0.52, safetyCage: true, roofAccess: true },
    ],
    statusMessage: 'Loaded template: Police Precinct (L-shape + vehicle garage + rooftop terrace + switchback stairs).',
  },
  'hospital-clinic': {
    styleId: 'modern',
    mode: 'features',
    width: '27',
    height: '11.4',
    depth: '18',
    seed: '209',
    floors: '3',
    roomsX: '3',
    roomsZ: '2',
    floorFootprints: [['101', '111'], ['101', '111'], ['000', '111']],
    interiorProfile: 'office',
    furnitureDensity: 2,
    interiorLighting: true,
    interiorDecor: true,
    pgsExterior: true,
    footingDepth: '1.5',
    facadeSign: 'БОЛЬНИЦА',
    features: [
      { ...makeBuildingFeature('personnel-door'), side: 'front', floor: 0, position: 4.5, width: 2.2, height: 2.5, open: 0.5 },
      { ...makeBuildingFeature('small-gate'), side: 'front', floor: 0, position: 22.5, width: 3, height: 2.6, open: 0.45 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 1, count: 2, position: 4.5, width: 2.2, height: 1.8, sill: 0.85, spacing: 0.9 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 1, count: 2, position: 22.5, width: 2.2, height: 1.8, sill: 0.85, spacing: 0.9 },
      { ...makeBuildingFeature('window'), side: 'back', floor: 1, count: 4, position: 13.5, width: 2.6, height: 1.8, sill: 0.85, spacing: 1.1 },
      { ...makeBuildingFeature('window'), side: 'back', floor: 2, count: 4, position: 13.5, width: 2.6, height: 1.8, sill: 0.85, spacing: 1.1 },
      { ...makeBuildingFeature('stairs'), stairKind: 'public-u', stairMaterial: 'rc', position: 4.5, positionZ: 13.5, width: 5, depth: 6.6, landingDepth: 1.9 },
      { ...makeBuildingFeature('elevator'), shaftKind: 'glass', position: 22.5, positionZ: 13.5, width: 2.4, depth: 2.4 },
      { ...makeBuildingFeature('fire-escape'), side: 'left', position: 13.5, width: 4.6, depth: 1.4, roofAccess: true },
    ],
    statusMessage: 'Loaded template: Hospital Clinic (U-courtyard + ambulance bay + glass lift + public-U stairs).',
  },
  'tactical-hq': {
    styleId: 'industrial-steel',
    mode: 'features',
    width: '22',
    height: '11.4',
    depth: '16',
    seed: '42',
    floors: '3',
    roomsX: '2',
    roomsZ: '2',
    floorFootprints: [['11', '11'], ['11', '11'], ['01', '11']],
    interiorProfile: 'office',
    furnitureDensity: 2,
    interiorLighting: true,
    interiorDecor: true,
    pgsExterior: true,
    footingDepth: '1.2',
    facadeSign: 'ШТАБ',
    features: [
      { ...makeBuildingFeature('personnel-door'), side: 'front', floor: 0, position: 5.5, width: 2, height: 2.5, open: 0.45 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 0, count: 2, position: 16.5, width: 2.2, height: 1.6, sill: 0.9, spacing: 0.8 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 1, count: 3, position: 11, width: 2.4, height: 1.8, sill: 0.85, spacing: 1.2 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 2, count: 2, position: 16.5, width: 2.2, height: 1.7, sill: 0.85, spacing: 0.8 },
      { ...makeBuildingFeature('window'), side: 'left', floor: 1, count: 2, position: 8, width: 2, height: 1.6, sill: 0.85, spacing: 1.4 },
      { ...makeBuildingFeature('stairs'), stairKind: 'public-u', stairMaterial: 'steel', position: 5.5, positionZ: 12, width: 4.8, depth: 6.4, landingDepth: 1.8 },
      { ...makeBuildingFeature('elevator'), shaftKind: 'steel-frame', position: 16.5, positionZ: 12, width: 2.2, depth: 2.2 },
      { ...makeBuildingFeature('fire-escape'), side: 'left', position: 12, width: 4.4, depth: 1.4, roofAccess: true },
      { ...makeBuildingFeature('ladder'), side: 'right', position: 12, width: 0.52, safetyCage: true, roofAccess: true },
    ],
    statusMessage: 'Loaded template: Headquarters (stepped industrial steel + fire escape + lift + rooftop terrace).',
  },
  'watchtower-spiral': {
    styleId: 'medieval-fantasy',
    mode: 'features',
    width: '10',
    height: '16',
    depth: '10',
    seed: '42',
    floors: '4',
    roomsX: '1',
    roomsZ: '1',
    floorFootprints: [['1'], ['1'], ['1'], ['1']],
    cornerChamfers: [2.9, 2.9, 2.9, 2.9],
    interiorProfile: 'none',
    furnitureDensity: 0,
    interiorLighting: false,
    interiorDecor: false,
    pgsExterior: true,
    footingDepth: '1.5',
    facadeSign: '',
    features: [
      { ...makeBuildingFeature('personnel-door'), side: 'front', floor: 0, position: 5, width: 1.4, height: 2.3, open: 0.5 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 1, position: 5, width: 1.4, height: 1.4, sill: 0.9 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 2, position: 5, width: 1.4, height: 1.4, sill: 0.9 },
      { ...makeBuildingFeature('window'), side: 'front', floor: 3, position: 5, width: 1.4, height: 1.4, sill: 0.9 },
      { ...makeBuildingFeature('stairs'), stairKind: 'spiral', stairMaterial: 'stone', position: 5, positionZ: 5, width: 3.4, depth: 3.4 },
      { ...makeBuildingFeature('ladder'), side: 'right', position: 5, width: 0.52, safetyCage: true, roofAccess: true },
    ],
    statusMessage: 'Loaded template: Stone Watchtower (octagonal masonry + spiral stone stairs + caged roof ladder).',
  },
};

export interface BridgeDraft {
  style: string;
  scheme: StudioBridgeScheme;
  material: StudioBridgeMaterial;
  length: string;
  width: string;
  deckHeight: string;
  waterLevel: string;
  footingDepth: string;
  spans: string;
  openFraction: string;
  liftClearance: string;
  sidewalks: boolean;
  streetLamps: boolean;
  seed: string;
  detailMode: 'standard' | 'lod' | 'strata';
  targetTriangles: string;
  textureResolution: 128 | 256 | 512;
}

export const createDefaultBridgeDraft = (): BridgeDraft => ({
  style: 'modern',
  scheme: 'cable-stayed',
  material: 'steel',
  length: '80',
  width: '12',
  deckHeight: '9.5',
  waterLevel: '2.5',
  footingDepth: '2',
  spans: '3',
  openFraction: '0',
  liftClearance: '12',
  sidewalks: true,
  streetLamps: true,
  seed: '42',
  detailMode: 'lod',
  targetTriangles: '120000',
  textureResolution: 256,
});

export interface BridgePreset {
  id: string;
  label: string;
  patch: Partial<BridgeDraft>;
  statusMessage: string;
}

export const BRIDGE_PRESETS: BridgePreset[] = [
  {
    id: 'cable-stayed',
    label: 'Cable-Stayed (3 spans)',
    patch: {
      style: 'modern', scheme: 'cable-stayed', material: 'steel',
      length: '110', width: '14', deckHeight: '11', waterLevel: '3',
      footingDepth: '2.5', spans: '3', openFraction: '0',
      sidewalks: true, streetLamps: true,
    },
    statusMessage: 'Bridge preset: Cable-stayed 3-span highway bridge.',
  },
  {
    id: 'suspension',
    label: 'Suspension (160 m)',
    patch: {
      style: 'modern', scheme: 'suspension', material: 'steel',
      length: '160', width: '14', deckHeight: '14', waterLevel: '3.5',
      footingDepth: '3', spans: '3', openFraction: '0',
      sidewalks: true, streetLamps: true,
    },
    statusMessage: 'Bridge preset: Suspension bridge with catenary main cables.',
  },
  {
    id: 'stone-viaduct',
    label: 'Stone Arch Viaduct',
    patch: {
      style: 'medieval-fantasy', scheme: 'arch-under', material: 'stone',
      length: '72', width: '9', deckHeight: '12', waterLevel: '2',
      footingDepth: '2', spans: '4', openFraction: '0',
      sidewalks: true, streetLamps: false,
    },
    statusMessage: 'Bridge preset: Stone masonry arch viaduct.',
  },
  {
    id: 'bascule-open',
    label: 'Movable Bascule (65%)',
    patch: {
      style: 'industrial-steel', scheme: 'movable-bascule', material: 'steel',
      length: '76', width: '12', deckHeight: '8.5', waterLevel: '2.5',
      footingDepth: '2.5', spans: '3', openFraction: '0.65',
      sidewalks: true, streetLamps: true,
    },
    statusMessage: 'Bridge preset: Double-leaf movable bascule bridge (65% raised for navigation).',
  },
  {
    id: 'lift-open',
    label: 'Vertical Lift (75%)',
    patch: {
      style: 'industrial-steel', scheme: 'movable-lift', material: 'steel',
      length: '84', width: '12', deckHeight: '8', waterLevel: '2.5',
      footingDepth: '2.5', spans: '3', openFraction: '0.75', liftClearance: '14',
      sidewalks: true, streetLamps: true,
    },
    statusMessage: 'Bridge preset: Vertical-lift steel bridge (75% raised).',
  },
  {
    id: 'pontoon',
    label: 'Pontoon (NEREID)',
    patch: {
      style: 'industrial-steel', scheme: 'pontoon', material: 'steel',
      length: '64', width: '8', deckHeight: '4.2', waterLevel: '2.8',
      footingDepth: '1.5', spans: '0', openFraction: '0',
      sidewalks: true, streetLamps: false,
    },
    statusMessage: 'Bridge preset: Floating pontoon bridge (NEREID buoyancy descriptors).',
  },
];

export const isBridgeMovable = (scheme: StudioBridgeScheme): boolean =>
  scheme === 'movable-bascule' || scheme === 'movable-lift' || scheme === 'movable-swing';

export const validateBridgeDraft = (draft: BridgeDraft): string => {
  const checks: Array<[string, string, number, number]> = [
    ['Length', draft.length, 12, 320],
    ['Width', draft.width, 4, 36],
    ['Deck height', draft.deckHeight, 2.5, 40],
    ['Water level', draft.waterLevel, 0, 30],
    ['Footing depth', draft.footingDepth, 0, 10],
    ['Spans', draft.spans, 0, 12],
  ];
  for (const [label, raw, lo, hi] of checks) {
    const num = asNumber(raw);
    if (!Number.isFinite(num) || num < lo || num > hi) {
      return `${label} must be between ${lo} and ${hi}.`;
    }
  }
  if (!Number.isInteger(asNumber(draft.spans))) {
    return 'Spans must be a whole number (0 = auto).';
  }
  if (isBridgeMovable(draft.scheme)) {
    const openFrac = asNumber(draft.openFraction);
    if (!Number.isFinite(openFrac) || openFrac < 0 || openFrac > 1) {
      return 'Open fraction must be between 0 and 1.';
    }
  }
  if (draft.scheme === 'movable-lift') {
    const lift = asNumber(draft.liftClearance);
    if (!Number.isFinite(lift) || lift < 4 || lift > 30) {
      return 'Lift clearance must be between 4 and 30 m.';
    }
  }
  const seed = asNumber(draft.seed);
  if (!Number.isInteger(seed) || seed < 0 || seed > 2147483647) {
    return 'Bridge seed must be an integer 0..2147483647.';
  }
  return '';
};

export const buildBridgeRequest = (draft: BridgeDraft): StudioBridgeRequest => ({
  style: draft.style || 'modern',
  scheme: draft.scheme,
  material: draft.material,
  length: asNumber(draft.length),
  width: asNumber(draft.width),
  deckHeight: asNumber(draft.deckHeight),
  waterLevel: asNumber(draft.waterLevel),
  footingDepth: asNumber(draft.footingDepth),
  spans: Math.round(asNumber(draft.spans)),
  openFraction: isBridgeMovable(draft.scheme) ? asNumber(draft.openFraction) : 0,
  liftClearance: draft.scheme === 'movable-lift' ? asNumber(draft.liftClearance) : 12,
  sidewalks: draft.sidewalks,
  streetLamps: draft.streetLamps,
  seed: Math.round(asNumber(draft.seed)),
  detailMode: draft.detailMode === 'strata' ? 'strata' : 'standard',
  targetTriangles:
    draft.detailMode === 'strata' && asNumber(draft.targetTriangles) > 0
      ? Math.round(asNumber(draft.targetTriangles))
      : undefined,
  generateVisualLods: draft.detailMode === 'lod' ? true : undefined,
  textureResolution: draft.textureResolution,
});
