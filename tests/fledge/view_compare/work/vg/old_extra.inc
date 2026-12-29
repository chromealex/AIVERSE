int terrainCellKind(uint8_t f,bool dug){
    if (!(f & kCellGround) && (f & kCellWater)) return kKindLakebed;
    if (dug) return kKindDug;
    if (!(f & kCellGround)) return kKindBlocked;
    if (f & kCellRock) return kKindRock;
    if (f & kCellRamp) return kKindRamp;
    if (f & kCellWater) return kKindShallows;
    if (f & kCellNoBuild) return kKindSand;
    return kKindGrass;
}
