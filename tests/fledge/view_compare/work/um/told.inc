
    constexpr uint32_t kStructure = 1024; // STRUCTURE of unit_motion.fdg
    uint32_t told = 0;
    if (o.moving) told |= kProcMoving;
    if (o.order == uint8_t(OrderType::Attack) + 1 && o.hasTarget) told |= kProcAttacking;
    if (o.order == uint8_t(OrderType::Gather) + 1) told |= kProcGathering;
    if (o.order == uint8_t(OrderType::Build) + 1 || o.order == uint8_t(OrderType::Repair) + 1) told |= kProcBuilding;
    if (o.carry > 0) told |= kProcCarrying;
    if (o.build < 1) told |= kProcConstructing;
    if (o.producing) told |= kProcProducing;
    if (L.air) told |= kProcAir;
    if (L.structure) told |= kStructure;
    return told;
}
