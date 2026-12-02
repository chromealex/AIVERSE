// Lightweight shared ALR3 wire ABI, independent of renderer/Model linkage.
#pragma once
#include <cstddef>
#include <cstdint>

namespace aiverse::render {
struct LumaTerrainReliefWire {
    static constexpr uint32_t kMagic=0x414c5233u; // ALR3, never ALR2 or ALPH
    static constexpr uint32_t kTerrainTag=0xfffffffcu; // not a public GiCpuAlphaTriangle tag
    static constexpr uint32_t kSchema=1u;
    static constexpr size_t kTriangleWords=12;
    static constexpr size_t kHeaderWords=24,kSlotWords=28,kPhaseWords=8,kMipWords=4;
    static constexpr size_t kSlotCount=32,kPhaseCount=kSlotCount*16u*8u;
    enum HeaderWord:size_t {
        Version=0,ControlOffset,ControlCount,ControlSide,ControlX,ControlZ,SpacingCm,
        OriginCellX,OriginCellZ,OriginPhaseXcm,OriginPhaseZcm,OutsideWord,UsedMask,
        BlendStrength,DetailCap,SlotsOffset,SlotsCount,SlotsStride,
        PhasesOffset,PhasesCount,PhasesStride,HeaderFlags,TerrainPadding,HeaderReserved
    };
    enum SlotWord:size_t {
        SlotFlags=0,SlotWidth,SlotHeight,SlotHeightOffset,SlotHeightBytes,SlotTileU,SlotTileV,
        SlotBound,SlotSlopeU,SlotSlopeV,SlotSeed,SlotCell,SlotMinDiameter,SlotMaxDiameter,
        SlotGrainHeight,SlotAspect,SlotDensity,SlotCellX,SlotCellZ,SlotPhaseX,SlotPhaseZ,
        SlotMipOffset,SlotMipCount,SlotDetail,SlotRepeatCm,SlotReserved0,SlotReserved1,SlotReserved2
    };
    enum PhaseWord:size_t {RowXX=0,RowXZ,RowZX,RowZZ,PhaseX,PhaseZ,PatchX,PatchZ};
    enum MipWord:size_t {MipWidth=0,MipHeight,MipDataOffset,MipByteCount};
    enum:uint32_t {
        DirectContrast=1u,
        HasHeight=1u,HasGrain=2u,Composite=4u,HasContrast=8u,AuthoredHeight=16u
    };
    static_assert(HeaderReserved+1==kHeaderWords&&SlotReserved2+1==kSlotWords&&
                  PatchZ+1==kPhaseWords&&MipByteCount+1==kMipWords);
};
} // namespace aiverse::render
