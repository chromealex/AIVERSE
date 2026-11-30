// Dedicated Bridges tab component for the Studio Building & Bridge Generator panel.

import type { ReactNode } from 'react';
import { Dices } from 'lucide-react';
import type {
  StudioBridgeGenerated,
  StudioBridgeMaterial,
  StudioBridgeOption,
  StudioBridgeScheme,
  StudioBuildingStyle,
} from '../../types';
import {
  StudioButton,
  StudioField,
  StudioIconButton,
  StudioInput,
  StudioSection,
  StudioSelect,
} from '../../ui';
import {
  BRIDGE_PRESETS,
  isBridgeMovable,
  type BridgeDraft,
} from './BuildingStarterTemplates';

export interface BridgeGeneratorTabProps {
  hidden: boolean;
  busy: boolean;
  draft: BridgeDraft;
  styles: StudioBuildingStyle[];
  schemes: StudioBridgeOption[];
  materials: StudioBridgeOption[];
  savedBridge: StudioBridgeGenerated | null;
  hasSelectedEntity: boolean;
  previewSlot: ReactNode;
  onPatchDraft: (patch: Partial<BridgeDraft>) => void;
  onApplyPreset: (presetId: string) => void;
  onRevealBridge: () => void;
  onPlaceBridge: () => void;
  onApplyBridgeToSelected: () => void;
}

export function BridgeGeneratorTab({
  hidden,
  busy,
  draft,
  styles,
  schemes,
  materials,
  savedBridge,
  hasSelectedEntity,
  previewSlot,
  onPatchDraft,
  onApplyPreset,
  onRevealBridge,
  onPlaceBridge,
  onApplyBridgeToSelected,
}: BridgeGeneratorTabProps) {
  const movable = isBridgeMovable(draft.scheme);

  return (
    <div className="abg__page au-stack" hidden={hidden}>
      <StudioSection title="Quick bridge presets">
        <div className="abg__actions">
          {BRIDGE_PRESETS.map((preset) => (
            <StudioButton
              key={preset.id}
              size="sm"
              variant="secondary"
              disabled={busy}
              onClick={() => onApplyPreset(preset.id)}
            >
              {preset.label}
            </StudioButton>
          ))}
        </div>
        <small className="abg__note">
          16 constructive bridge schemes × 5 material systems with NEREID river pier / pontoon
          descriptors and unified LOD0–LOD3 / STRATA support.
        </small>
      </StudioSection>

      <div className="abg__recipe-layout">
        <div className="abg__recipe-controls au-stack">
          <StudioSection title="Structural scheme & material">
            <div className="abg__fields">
              <StudioField label="Constructive scheme (16)" htmlFor="abg-bridge-scheme">
                <StudioSelect
                  id="abg-bridge-scheme"
                  value={draft.scheme}
                  disabled={busy}
                  onChange={(e) =>
                    onPatchDraft({ scheme: e.target.value as StudioBridgeScheme })
                  }
                >
                  {schemes.map((opt) => (
                    <option key={opt.id} value={opt.id}>
                      {opt.name}
                    </option>
                  ))}
                </StudioSelect>
              </StudioField>
              <StudioField label="Material system (5)" htmlFor="abg-bridge-material">
                <StudioSelect
                  id="abg-bridge-material"
                  value={draft.material}
                  disabled={busy}
                  onChange={(e) =>
                    onPatchDraft({ material: e.target.value as StudioBridgeMaterial })
                  }
                >
                  {materials.map((opt) => (
                    <option key={opt.id} value={opt.id}>
                      {opt.name}
                    </option>
                  ))}
                </StudioSelect>
              </StudioField>
              <StudioField label="Architectural style" htmlFor="abg-bridge-style">
                <StudioSelect
                  id="abg-bridge-style"
                  value={draft.style}
                  disabled={busy || styles.length === 0}
                  onChange={(e) => onPatchDraft({ style: e.target.value })}
                >
                  {styles.map((item) => (
                    <option key={item.id} value={item.id}>
                      {item.name || item.id}
                    </option>
                  ))}
                </StudioSelect>
              </StudioField>
              <StudioField label="Seed" htmlFor="abg-bridge-seed">
                <div className="abg__seed">
                  <StudioInput
                    id="abg-bridge-seed"
                    type="number"
                    min={0}
                    max={2147483647}
                    step={1}
                    value={draft.seed}
                    disabled={busy}
                    onChange={(e) => onPatchDraft({ seed: e.target.value })}
                  />
                  <StudioIconButton
                    icon={<Dices size={16} />}
                    aria-label="Random bridge seed"
                    disabled={busy}
                    onClick={() =>
                      onPatchDraft({ seed: String(Math.floor(Math.random() * 999999) + 1) })
                    }
                  />
                </div>
              </StudioField>
            </div>
          </StudioSection>

          <StudioSection title="Engineering dimensions">
            <div className="abg__dimensions">
              <StudioField label="Length, m (12–320)" htmlFor="abg-bridge-length">
                <StudioInput
                  id="abg-bridge-length"
                  type="number"
                  min={12}
                  max={320}
                  step={2}
                  value={draft.length}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ length: e.target.value })}
                />
              </StudioField>
              <StudioField label="Width, m (4–36)" htmlFor="abg-bridge-width">
                <StudioInput
                  id="abg-bridge-width"
                  type="number"
                  min={4}
                  max={36}
                  step={0.5}
                  value={draft.width}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ width: e.target.value })}
                />
              </StudioField>
              <StudioField label="Deck height, m" htmlFor="abg-bridge-height">
                <StudioInput
                  id="abg-bridge-height"
                  type="number"
                  min={2.5}
                  max={40}
                  step={0.5}
                  value={draft.deckHeight}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ deckHeight: e.target.value })}
                />
              </StudioField>
              <StudioField label="Spans (0 = auto)" htmlFor="abg-bridge-spans">
                <StudioInput
                  id="abg-bridge-spans"
                  type="number"
                  min={0}
                  max={12}
                  step={1}
                  value={draft.spans}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ spans: e.target.value })}
                />
              </StudioField>
              <StudioField label="Water level, m" htmlFor="abg-bridge-water">
                <StudioInput
                  id="abg-bridge-water"
                  type="number"
                  min={0}
                  max={30}
                  step={0.5}
                  value={draft.waterLevel}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ waterLevel: e.target.value })}
                />
              </StudioField>
              <StudioField label="Sub-bed footing, m" htmlFor="abg-bridge-footing">
                <StudioInput
                  id="abg-bridge-footing"
                  type="number"
                  min={0}
                  max={10}
                  step={0.5}
                  value={draft.footingDepth}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ footingDepth: e.target.value })}
                />
              </StudioField>
            </div>
            {movable && (
              <div className="abg__fields">
                <StudioField label="Movable span open fraction (0–1)" htmlFor="abg-bridge-open">
                  <StudioInput
                    id="abg-bridge-open"
                    type="number"
                    min={0}
                    max={1}
                    step={0.05}
                    value={draft.openFraction}
                    disabled={busy}
                    onChange={(e) => onPatchDraft({ openFraction: e.target.value })}
                  />
                </StudioField>
                {draft.scheme === 'movable-lift' && (
                  <StudioField label="Lift clearance, m (4–30)" htmlFor="abg-bridge-lift">
                    <StudioInput
                      id="abg-bridge-lift"
                      type="number"
                      min={4}
                      max={30}
                      step={1}
                      value={draft.liftClearance}
                      disabled={busy}
                      onChange={(e) => onPatchDraft({ liftClearance: e.target.value })}
                    />
                  </StudioField>
                )}
              </div>
            )}
            <div className="abg__actions">
              <label className="abg__note">
                <input
                  type="checkbox"
                  checked={draft.sidewalks}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ sidewalks: e.target.checked })}
                />
                Sidewalks &amp; railings
              </label>
              <label className="abg__note">
                <input
                  type="checkbox"
                  checked={draft.streetLamps}
                  disabled={busy}
                  onChange={(e) => onPatchDraft({ streetLamps: e.target.checked })}
                />
                Deck street lamps
              </label>
            </div>
          </StudioSection>

          <StudioSection title="Bridge LOD / STRATA & textures">
            <div className="abg__fields">
              <StudioField label="Geometry detail" htmlFor="abg-bridge-detail">
                <StudioSelect
                  id="abg-bridge-detail"
                  value={draft.detailMode}
                  disabled={busy}
                  onChange={(e) =>
                    onPatchDraft({
                      detailMode: e.target.value as 'standard' | 'lod' | 'strata',
                    })
                  }
                >
                  <option value="lod">Unified LOD0–LOD3 (.glb extras.aiverseLods)</option>
                  <option value="standard">Standard LOD0</option>
                  <option value="strata">STRATA High-Poly (adaptive budget)</option>
                </StudioSelect>
              </StudioField>
              {draft.detailMode === 'strata' && (
                <StudioField label="STRATA target triangles" htmlFor="abg-bridge-tris">
                  <StudioInput
                    id="abg-bridge-tris"
                    type="number"
                    min={25000}
                    max={2000000}
                    step={25000}
                    value={draft.targetTriangles}
                    disabled={busy}
                    onChange={(e) => onPatchDraft({ targetTriangles: e.target.value })}
                  />
                </StudioField>
              )}
              <StudioField label="Texture resolution" htmlFor="abg-bridge-texres">
                <StudioSelect
                  id="abg-bridge-texres"
                  value={draft.textureResolution}
                  disabled={busy}
                  onChange={(e) =>
                    onPatchDraft({
                      textureResolution: Number(e.target.value) as 128 | 256 | 512,
                    })
                  }
                >
                  <option value={128}>128 × 128 · Compact</option>
                  <option value={256}>256 × 256 · Standard</option>
                  <option value={512}>512 × 512 · Detailed</option>
                </StudioSelect>
              </StudioField>
            </div>
          </StudioSection>
        </div>

        {previewSlot}
      </div>

      {savedBridge && (
        <StudioSection title="Generated bridge asset">
          <div className="abg__saved">
            <strong>{savedBridge.path}</strong>
            <small>GUID: {savedBridge.guid}</small>
            <small>
              {savedBridge.triangles.toLocaleString()} triangles ·{' '}
              {(savedBridge.bytes / 1024).toFixed(1)} KiB
              {savedBridge.visualLods > 0 ? ` · +${savedBridge.visualLods} semantic LODs` : ''}
            </small>
            <small>
              Main span: {savedBridge.mainSpan} m · Girder depth: {savedBridge.girderDepth} m ·
              Piers: {savedBridge.piers}
              {savedBridge.pontoons > 0 ? ` · Pontoons: ${savedBridge.pontoons}` : ''} · Nav
              clearance: {savedBridge.clearNavigationHeight} m · Road passable:{' '}
              {savedBridge.trafficPassable ? 'Yes' : 'No (open)'}
            </small>
            <div className="abg__actions">
              <StudioButton onClick={onRevealBridge}>Reveal in Assets</StudioButton>
              <StudioButton
                variant="primary"
                disabled={busy}
                loading={busy}
                onClick={onPlaceBridge}
              >
                Place in Scene
              </StudioButton>
              <StudioButton
                variant="secondary"
                disabled={busy || !hasSelectedEntity}
                onClick={onApplyBridgeToSelected}
              >
                Use on Selected Object
              </StudioButton>
            </div>
          </div>
        </StudioSection>
      )}
    </div>
  );
}
