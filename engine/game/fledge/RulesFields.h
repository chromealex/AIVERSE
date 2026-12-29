// The fields of rules in the order of rules_packets.fdg (Packet.h): a new field goes into both, and into rules_data.fdg.
#pragma once
#include "engine/fledge/Packet.h"
#include "../Environment.h"
#include "../GameData.h"
#include "../Triggers.h"

namespace nemi::projectile {
template <class F> void fields(ProjectileFlight& v, F&& f) {
    f(v.enabled, v.homing, v.blockTerrain, v.radius, v.maxDistance, v.lifetime, v.gravity, v.verticalSpeed, v.splitBudget, v.modifiers,
      v.arc, v.arcHeight, v.arcHeightPerDistance);
}
template <class F> void fields(ProjectileModifier& v, F&& f) {
    f(v.kind, v.factor, v.radius, v.angle, v.after, v.count, v.timed);
}
} // namespace nemi::projectile
namespace nemi::game {
template <class F> void fields(Rules& v, F&& f) {
    f(v.acquisitionOrder, v.modifierGroups, v.hasMinUnitSpeed, v.hasMaxUnitSpeed, v.minUnitSpeed, v.maxUnitSpeed, v.scriptedAI,
      v.aiController, v.mech, v.overkill, v.resources, v.tagNames, v.armorTypes, v.damageTypes, v.damageTable, v.types, v.techs, v.factions,
      v.upkeep, v.supplyCap, v.maxQueue, v.costModel, v.sellRefund, v.buildRadius, v.levelHeight, v.waveClock, v.autoBuildPool,
      v.autoBuildCost, v.autoBuildGrowth, v.victory, v.heights, v.ai, v.fog, v.terrain, v.regions, v.diggables, v.rooms, v.territory, v.hand,
      v.possession, v.playerAbilities, v.payloads, v.statuses, v.statusTagNames, v.stTemp, v.stLink, v.stRedirect, v.stFake, v.anyCollect,
      v.anyHitCap, v.anyDeathGain, v.userStatuses, v.loadoutSlots, v.buildingStorage, v.roadNetwork, v.lanes, v.routes, v.movement,
      v.settlers, v.advancedEffects, v.dungeon, v.armor, v.heroes, v.originals, v.playerModTypes, v.perUnitResources, v.foundation, v.traps,
      v.fidelity, v.stTrapHidden, v.stTrapSeen, v.gridFields, v.raid, v.modes, v.perkHits);
}
template <class F> void fields(VictoryRules& v, F&& f) {
    f(v.mode, v.tickets, v.ticketDrain, v.surviveSeconds, v.keyLoses, v.share);
}
template <class F> void fields(FlowFieldRules& v, F&& f) {
    f(v.minGroup, v.minCells, v.waves, v.spread, v.maxFields, v.budgetMB);
}
template <class F> void fields(AIPlayerRules& v, F&& f) {
    f(v.set, v.preset, v.knobs, v.thinkTicks, v.aggressionMilli);
}
template <class F> void fields(TimedRule& v, F&& f) {
    f(v.status, v.slots, v.levelRes);
}
template <class F> void fields(TriggerSet& v, F&& f) {
    f(v.defs, v.areaNames, v.areas);
}
template <class F> void fields(EnvDef& v, F&& f) {
    f(v.active, v.scale, v.weather, v.wind, v.zones, v.splines, v.trample, v.fog);
}
template <class F> void fields(MechRules& v, F&& f) {
    f(v.any, v.defendRadius, v.retreat, v.retreatSpeed, v.retreatDamageTaken, v.transports, v.detection, v.maxDetect, v.toggles, v.veterancy,
      v.vet, v.vetHeal, v.vetFromCost, v.walls, v.gates, v.bridges, v.tunnels, v.ammo, v.merge, v.tunnelNets, v.market, v.currency,
      v.basePrice, v.marketFee, v.priceStep, v.lot, v.tributeFee, v.tribute, v.diplomacy, v.traders, v.items, v.hasItems, v.cycles,
      v.hazards, v.deck, v.hand, v.deployNear, v.deployOwnHalf, v.coverLevels, v.coverTags, v.suppression, v.supDecay, v.supSuppressed,
      v.supPinned, v.supSpeed, v.supAttack, v.supTags, v.combat3, v.staffing, v.growth, v.autonomy, v.power, v.infection, v.ruinsAny,
      v.rounds, v.prepareTime, v.fightTime, v.roundCount, v.roundReset, v.livesRes, v.damagePerUnit, v.roundIncome, v.morale, v.moraleMax,
      v.moraleRegen, v.hitLoss, v.allyDeath, v.allyRadius, v.flankSide, v.flankRear, v.waverAt, v.routAt, v.rallyAt, v.routSpeed,
      v.waverAttack, v.generalRegen, v.generalRadius, v.generalDeath, v.moraleTags, v.generalTags, v.fatigue, v.fatRun, v.fatFight,
      v.fatRecover, v.tiredAt, v.exhaustedAt, v.tiredMul, v.exhaustedMul, v.fatigueTags, v.charge, v.supply, v.supplyTags, v.supplyAttrition,
      v.supplySpeed, v.supplyAttack, v.armyBlock, v.conveyors, v.altitude, v.turns, v.turnMoveSeconds, v.turnAttacks, v.turnTimeLimit);
}
template <class F> void fields(ResourceDef& v, F&& f) {
    f(v.id, v.name, v.kind, v.start, v.storage, v.capped, v.field, v.fieldRegrow, v.fieldCellMax, v.deficitProductionMult,
      v.deficitDisableTags, v.global, v.convertTo, v.regen, v.convertRate, v.gainKill, v.gainCapture, v.gainCaptured, v.gainUpgrade,
      v.gainLost, v.gainDefended, v.min, v.hudLabelFormat, v.perUnitMods);
}
template <class F> void fields(UnitType& v, F&& f) {
    f(v.mech, v.id, v.name, v.tags, v.structure, v.walls, v.collider, v.maxHp, v.armor, v.armorType, v.regen, v.invulnerable, v.selectable,
      v.radius, v.visionBlock, v.eyeHeight, v.seesOver, v.mass, v.layer, v.pathLayer, v.maxSlope, v.speed, v.transitSpeed, v.footprintW,
      v.footprintH, v.bodyHeight, v.sight, v.weapons, v.maxEnergy, v.energyRegen, v.startEnergy, v.abilities, v.statuses, v.level,
      v.blocksLanes, v.hero, v.xpLevels, v.perLevel, v.xpValue, v.bounty, v.unique, v.members, v.reinforceCost, v.reinforceTime, v.cost,
      v.buildTime, v.supplyUsed, v.supplyProvided, v.income, v.storage, v.provides, v.consumes, v.produces, v.researches, v.builds,
      v.buildMode, v.buildPower, v.gathers, v.resourceNode, v.resourceAmount, v.ownerOnly, v.dropoffMask, v.requires_, v.chargesMax,
      v.chargeInterval, v.warpField, v.warpTime, v.placeOn, v.takesOverNode, v.terrainReq, v.extendsBase, v.creepRadius, v.fieldSpawnRate,
      v.fieldSpawnRes, v.fieldSpawnRadius, v.deploysTo, v.wreck, v.sellable, v.garrisonMax, v.spawnUnit, v.spawnInterval, v.capturable,
      v.garrisonDefense, v.garrisonDecay, v.entersGarrison, v.captureTime, v.captureRadius, v.victoryPoint, v.capturesRegion, v.leash,
      v.wanders, v.wanderRadius, v.worker, v.countsForVictory, v.key, v.waveUnit, v.waveCount, v.upgrades, v.score, v.digRate, v.claimerTime,
      v.claimRadius, v.claimRate, v.claimedByTerritory, v.hasNeeds, v.needs, v.attractable, v.attract, v.portalInterval, v.portalPool,
      v.storeCapacity, v.recipe, v.carrierCapacity, v.trainFrom, v.autoTrainUnit, v.autoTrainInterval, v.armor2, v.classArmors, v.classMask,
      v.shieldMax, v.shieldRegen, v.shieldDelay, v.shieldArmor, v.maxGatherers, v.fieldId, v.fieldRadius, v.needsField, v.queueSlots,
      v.crewed, v.crew, v.crewOpen, v.crewAccepts, v.crews, v.infectBy, v.infectSpawn, v.infectCount, v.eats, v.resurface, v.onDeath,
      v.upgradeGarrison, v.captureAs, v.garrisonKeep, v.clash, v.playerMods, v.playerModsMax, v.playerModsByCount, v.learnAt, v.costGrowth,
      v.crushTags, v.factionMask, v.autoTrainAdvance, v.requiresRegions, v.ownsRegion, v.deathFieldRes, v.deathFieldRadius,
      v.deathFieldAmount, v.foundation, v.weathers, v.trap, v.fieldEmit, v.view, v.cardSlot, v.hotkey);
}
template <class F> void fields(TechDef& v, F&& f) {
    f(v.id, v.name, v.cost, v.levels, v.costGrowth, v.time, v.requires_, v.effects, v.requiresAnyCount, v.requiresAny, v.cardSlot, v.hotkey);
}
template <class F> void fields(FactionDef& v, F&& f) {
    f(v.id, v.name, v.start);
}
template <class F> void fields(UpkeepTier& v, F&& f) {
    f(v.supply, v.gatherMult, v.resMask, v.incomeMult);
}
template <class F> void fields(Amount& v, F&& f) {
    f(v.res, v.value);
}
template <class F> void fields(HeightRules& v, F&& f) {
    f(v.blockVision, v.missUphill, v.rangePerLevel, v.damagePerLevel);
}
template <class F> void fields(AIRules& v, F&& f) {
    f(v.workersPerBase, v.firstAttackArmy, v.armyGrowth, v.maxAttackArmy, v.towers, v.scouts, v.invasionSize, v.climbWeight,
      v.exposureWeight, v.escalateSeconds, v.terrain);
}
template <class F> void fields(FogRules& v, F&& f) {
    f(v.mode, v.shareAllies, v.lineOfSight, v.rockHeight, v.ellipse, v.memory);
}
template <class F> void fields(TerrainRules& v, F&& f) {
    f(v.model, v.maxSlopeGround, v.maxSlopeSand, v.buildSlope, v.uphillSpeed, v.downhillSpeed, v.eyeHeight, v.targetHeight, v.slopeClasses);
}
template <class F> void fields(RegionRules& v, F&& f) {
    f(v.enabled, v.claimCost, v.claimCostGrowth, v.buildOnlyOwned, v.productionPerRegion, v.requireExplored, v.supplyLines, v.clearFirst);
}
template <class F> void fields(DiggableDef& v, F&& f) {
    f(v.ch, v.hardness, v.yields, v.infinite, v.fortifiable);
}
template <class F> void fields(RoomDef& v, F&& f) {
    f(v.id, v.name, v.cost, v.supply, v.income, v.storage, v.provides, v.workYield, v.workCost, v.workXp, v.view);
}
template <class F> void fields(TerritoryRules& v, F&& f) {
    f(v.enabled, v.claimBy, v.startFromRegions, v.startRadius, v.buildOnlyOwned, v.incomePerCell, v.fortifyTime);
}
template <class F> void fields(HandRules& v, F&& f) {
    f(v.max, v.ownTerritoryOnly, v.slapDamage, v.slapDuration, v.slapSpeed, v.slapWork);
}
template <class F> void fields(PossessionRules& v, F&& f) {
    f(v.enabled, v.firstPerson, v.cost, v.drain);
}
template <class F> void fields(PlayerAbilityDef& v, F&& f) {
    f(v.id, v.name, v.cost, v.cooldown, v.initialCooldown, v.chargesMax, v.rearmCost, v.rearmTime, v.target, v.effects, v.payload,
      v.castTime, v.requires_, v.passive, v.status, v.autoEvery, v.smart, v.levels);
}
template <class F> void fields(EffectDef& v, F&& f) {
    f(v.kind, v.amount, v.amountMax, v.randomAmount, v.chainFx, v.useWeaponDamage, v.weaponDamage, v.weaponIndex, v.percent, v.radius,
      v.duration, v.chance, v.damageType, v.mod, v.spawnType, v.count, v.limit, v.enemies, v.allies, v.filter, v.status, v.payload,
      v.delivery, v.resource, v.transfer, v.gain, v.toType, v.keepChance, v.levelDelta, v.dispelTags, v.dispelFrom, v.mode, v.fake, v.ofLost,
      v.fromCaster, v.killTags, v.tpFrom, v.tpTo, v.scriptFn, v.scriptArgs, v.fieldName, v.field, v.fieldOp, v.fieldAmount, v.fieldValue,
      v.budget, v.areaRadius, v.levels, v.levelsMax, v.slotMask, v.durationMax, v.every, v.runTo, v.maxPoints, v.targetChance, v.swapType);
}
template <class F> void fields(StatusDef& v, F&& f) {
    f(v.id, v.name, v.tags, v.flags, v.mods, v.tickAmount, v.tickDamageType, v.tickInterval, v.tickPayload, v.shield, v.stacking,
      v.maxStacks, v.onExpire, v.onCaptured, v.onHit, v.incomeMult, v.garrisonPerSecond, v.sendShare, v.captureSent, v.view, v.spreadChance,
      v.slots, v.onSpawn, v.endOnCapture, v.commandable, v.commandCapture, v.commandPercent, v.transfer, v.transferGrab, v.transferFill,
      v.transferSpeed, v.transferPercent, v.collect, v.collectAdd, v.hitCap, v.endWhenEmpty, v.deathGain);
}
template <class F> void fields(RoadNetworkRules& v, F&& f) {
    f(v.enabled, v.cost, v.speed, v.required);
}
template <class F> void fields(LaneRules& v, F&& f) {
    f(v.enabled, v.left, v.right, v.spacing);
}
template <class F> void fields(RouteRules& v, F&& f) {
    f(v.lines, v.columnPadding, v.flyColumnPadding, v.trim, v.smooth, v.inOut, v.jitter, v.fade, v.coverageStep, v.groups, v.rowSpacing,
      v.flyRowSpacing, v.flyAll, v.flySingle);
}
template <class F> void fields(MovementRules& v, F&& f) {
    f(v.rvo, v.separation, v.neighbors, v.timeHorizon, v.flow, v.blockedGoalNearest, v.pathMode, v.hybridMazeRatio, v.airOverRock,
      v.planetHpaCells, v.asyncPaths, v.pipelinedAvoidance, v.pathBudget, v.pathAging, v.magicBox);
}
template <class F> void fields(ArmorRules& v, F&& f) {
    f(v.model, v.negativeExp, v.plainFloor, v.classes, v.baseClasses, v.perPoint, v.minDamage, v.minShare);
}
template <class F> void fields(HeroRules& v, F&& f) {
    f(v.skills, v.max, v.freeFirst, v.tiers, v.revive, v.reviveShare, v.revivePerLevel, v.reviveTimeShare, v.reviveMaxTime, v.reviveMaxCost);
}
template <class F> void fields(FoundationRules& v, F&& f) {
    f(v.enabled, v.startHp, v.decay, v.floor, v.lostWithBuilding);
}
template <class F> void fields(TrapDef& v, F&& f) {
    f(v.radius, v.filter, v.payload, v.charges, v.rearm, v.armTime, v.hidden, v.revealFor, v.removeWhenEmpty);
}
template <class F> void fields(GridFieldDef& v, F&& f) {
    f(v.id, v.fixed, v.resolution, v.def, v.min, v.max, v.perPlayer, v.kernels, v.effects, v.view, v.initial);
}
template <class F> void fields(RaidRules& v, F&& f) {
    f(v.enabled, v.pvp, v.duration, v.startDelay, v.raiderTypes, v.raiderTags, v.loss, v.pickupRadius, v.removeAll, v.endOnFirstExtract,
      v.itemValue, v.itemAsset, v.loot, v.interact, v.anyInteract, v.pointDefaults, v.points, v.objectives);
}
template <class F> void fields(ModesRules& v, F&& f) {
    f(v.any, v.stats, v.garrisonPoints, v.domination, v.domHold, v.domRule, v.domType, v.domGarrison, v.koh, v.kohScore, v.kohTeamScore,
      v.kohRate, v.kohAlarm, v.kohType, v.kohGarrison, v.timeLimit, v.timeSeconds, v.timeWin, v.timeCoef, v.timeSpeed, v.suddenDeath, v.sdAt,
      v.sdPreview, v.sdPreviewSpeed, v.sdEnd, v.sdCounter, v.sdStatus, v.sdRuleSets, v.zones, v.zoneStart, v.zoneSteps, v.zoneNeutralType,
      v.zoneSdDelay, v.conquestTeam, v.timedRules, v.levels);
}
template <class F> void fields(TimeSlot& v, F&& f) {
    f(v.checkTime, v.inverse, v.from, v.to, v.iterate, v.every, v.duration, v.levelBehind, v.behind, v.everyAbilities);
}
template <class F> void fields(TriggerDef& v, F&& f) {
    f(v.id, v.once, v.enabled, v.forEachPlayer, v.event, v.seconds, v.area, v.filter, v.player, v.index, v.name, v.cmp, v.value,
      v.conditions, v.actions);
}
template <class F> void fields(TrigArea& v, F&& f) {
    f(v.x, v.z, v.w, v.h);
}
template <class F> void fields(EnvWeatherDef& v, F&& f) {
    f(v.rain, v.snow, v.lightning, v.blizzard, v.winter, v.puddlesFill, v.puddlesDry, v.rainWait, v.noRainWait, v.snowRestore, v.snowWait,
      v.snowFillChance, v.snowFillMin, v.snowFillMax, v.blizzardWait, v.blizzardFill, v.blizzardKillSpeed, v.blizzardSpeed,
      v.blizzardResistMin, v.blizzardResistMax, v.lightningKillTime, v.lightningRange, v.lightningTime, v.lightningWait,
      v.lightningKillChance, v.lightningStructureKill, v.burnId, v.rainSpread, v.blizzardVar, v.burnField, v.burnValue, v.burnRadius);
}
template <class F> void fields(EnvWindDef& v, F&& f) {
    f(v.enabled, v.idleMin, v.idleMax, v.blowMin, v.blowMax, v.forceMin, v.forceMax);
}
template <class F> void fields(EnvZone& v, F&& f) {
    f(v.id, v.tag, v.kind, v.poly, v.center, v.radius, v.slowdown);
}
template <class F> void fields(EnvSpline& v, F&& f) {
    f(v.id, v.points, v.nodes, v.cum, v.length, v.loop, v.skill, v.velocity, v.emitPeriod, v.firstEmission, v.enabled);
}
template <class F> void fields(EnvTrampleDef& v, F&& f) {
    f(v.fieldId, v.killId, v.field, v.perSecond, v.speed, v.lerpSpeed, v.restore, v.snowRestore, v.killField, v.killAbove, v.hideStatus,
      v.hideAbove, v.skipRoads);
}
template <class F> void fields(EnvFogDef& v, F&& f) {
    f(v.memory, v.startSize, v.startTime);
}
template <class F> void fields(VeterancyTable& v, F&& f) {
    f(v.xp, v.perLevel, v.set);
}
template <class F> void fields(ItemDef& v, F&& f) {
    f(v.id, v.name, v.cost, v.mods, v.heal, v.energy, v.status, v.statusDuration, v.charges, v.consumable);
}
template <class F> void fields(CycleDef& v, F&& f) {
    f(v.id, v.length, v.offset, v.phases);
}
template <class F> void fields(HazardDef& v, F&& f) {
    f(v.field, v.area, v.status, v.damage, v.tags, v.layers);
}
template <class F> void fields(MechType& v, F&& f) {
    f(v.stance, v.stanceSet, v.retreatPoint, v.cargoSize, v.transport, v.detects, v.toggles, v.veterancy, v.vetTable, v.killXp, v.wall,
      v.gate, v.bridge, v.tunnel, v.ammo, v.dockSlots, v.rearmTime, v.mergeWith, v.mergeResult, v.splitType, v.splitCount, v.market,
      v.tradeRate, v.inventorySlots, v.shopItems, v.shopRadius, v.drops, v.givesCover, v.arcs, v.arcSide, v.arcRear, v.suppress,
      v.turretRate, v.crater, v.infect, v.ruins, v.crushDamage, v.crushTags, v.staff, v.growUnit, v.growInterval, v.growCost, v.autonomous,
      v.powerField, v.needsPower, v.infectSpawn, v.infectCount, v.moraleMax, v.chargeBonus, v.chargeRun, v.chargeShock, v.chargeCooldown,
      v.supplyRadius, v.beltSpeed, v.beltAccepts, v.outRes, v.outAmount, v.outInterval, v.craftIn, v.craftOut, v.craftTime, v.altMin,
      v.altMax, v.altClimb, v.altStart);
}
template <class F> void fields(WeaponDef& v, F&& f) {
    f(v.flight, v.id, v.range, v.minRange, v.damage, v.cooldown, v.preciseCooldown, v.windup, v.backswing, v.targets, v.targetTags,
      v.ignoreTags, v.extraTargets, v.extraTargetTags, v.extraIgnoreTags, v.projectileSpeed, v.splash, v.damageType, v.onHit, v.onHitChance,
      v.chargeTime, v.rangeAspect, v.armorClass, v.attackLight, v.hitsWalls, v.wrecksTag, v.bonus, v.killsCrew, v.attacks);
}
template <class F> void fields(AbilityDef& v, F&& f) {
    f(v.id, v.name, v.target, v.range, v.cooldown, v.initialCooldown, v.energyCost, v.cost, v.requiredLevel, v.requires_, v.autocast,
      v.effects, v.payload, v.aura, v.auraRadius, v.castTime, v.backswing, v.channel, v.channelTime, v.channelInterval, v.chargesMax,
      v.smart, v.levels, v.cardSlot);
}
template <class F> void fields(StatMod& v, F&& f) {
    f(v.stat, v.add, v.mul, v.lerp, v.floor, v.stackingGroup);
}
template <class F> void fields(GatherDef& v, F&& f) {
    f(v.res, v.carry, v.time);
}
template <class F> void fields(Requirement& v, F&& f) {
    f(v.tech, v.index);
}
template <class F> void fields(NeedsDef& v, F&& f) {
    f(v.hunger, v.sleep, v.payInterval, v.pay, v.works, v.workTime, v.happyStart, v.unmetRate, v.recovery, v.slapLoss, v.unpaidLoss,
      v.leaveBelow, v.leaveAfter);
}
template <class F> void fields(AttractDef& v, F&& f) {
    f(v.rooms, v.resources, v.weight);
}
template <class F> void fields(RecipeDef& v, F&& f) {
    f(v.enabled, v.in, v.out, v.time, v.fromRes, v.radius, v.buffer);
}
template <class F> void fields(FieldEmitDef& v, F&& f) {
    f(v.field, v.amount, v.radius, v.mode, v.period, v.whileBuilding);
}
template <class F> void fields(FactionStart& v, F&& f) {
    f(v.type, v.dx, v.dz, v.count);
}
template <class F> void fields(TargetFilter& v, F&& f) {
    f(v.shape, v.width, v.angle, v.ring, v.enemies, v.allies, v.self, v.neutral, v.layers, v.units, v.structures, v.garrisons, v.inTransit,
      v.tags, v.ignoreTags, v.type, v.minLevel, v.maxLevel, v.maxTargets, v.sort, v.ownFirst, v.area, v.explicitShape, v.route, v.aspect);
}
template <class F> void fields(DeliveryDef& v, F&& f) {
    f(v.flight, v.speed, v.homing, v.arc, v.collide, v.arcHeight, v.scatter, v.falloff, v.delay, v.lifetime, v.interval, v.trigger, v.motion,
      v.maxTriggers, v.sight, v.blocksVision, v.teleport, v.teleportOffset, v.deathSpawn, v.jumps, v.jumpRadius, v.jumpFalloff, v.origins,
      v.consume, v.goal, v.onArrive, v.onExpire, v.onDeath, v.lifetimeMax, v.accel, v.minSpeed, v.maxSpeed, v.fromPoint, v.grow, v.orbitA,
      v.orbitB, v.orbitSpeed, v.orbitExpand, v.stagger, v.offsets, v.shuffle, v.shots);
}
template <class F> void fields(FieldKernelDef& v, F&& f) {
    f(v.kind, v.period, v.phase, v.amount, v.percent, v.rate, v.eight, v.above, v.below, v.set, v.chance, v.fuelChance, v.fuel,
      v.unitsPerHeight, v.minDepth, v.fuelField, v.out);
}
template <class F> void fields(FieldEffectDef& v, F&& f) {
    f(v.kind, v.above, v.period, v.perSecond, v.damageType, v.mul, v.height, v.status, v.seconds, v.resource, v.scaled, v.who, v.tags,
      v.notTags, v.units, v.structures, v.all);
}
template <class F> void fields(RaidLootTable& v, F&& f) {
    f(v.id, v.rollsMin, v.rollsMax, v.entries, v.total);
}
template <class F> void fields(RaidInteractDef& v, F&& f) {
    f(v.on, v.hold, v.range, v.loot, v.objective, v.fn, v.uses, v.cooldown, v.consume, v.single, v.interruptOnDamage, v.leave);
}
template <class F> void fields(RaidPointDef& v, F&& f) {
    f(v.id, v.x, v.z, v.radius, v.channel, v.opensAt, v.open, v.sleep, v.arrival, v.departure, v.requires_, v.scope, v.contest, v.leave,
      v.interruptOnDamage, v.capacity, v.call, v.follow, v.team, v.fn);
}
template <class F> void fields(RaidObjectiveDef& v, F&& f) {
    f(v.id, v.text, v.kind, v.item, v.type, v.x, v.z, v.radius, v.count, v.shared, v.required, v.reward);
}
template <class F> void fields(ZoneStep& v, F&& f) {
    f(v.rect, v.stay, v.move, v.next);
}
template <class F> void fields(ResourceLevels& v, F&& f) {
    f(v.res, v.levels);
}
template <class F> void fields(TrigFilter& v, F&& f) {
    f(v.type, v.tags, v.structures, v.units);
}
template <class F> void fields(TrigPlayer& v, F&& f) {
    f(v.slot, v.rel);
}
template <class F> void fields(TrigCondition& v, F&& f) {
    f(v.kind, v.player, v.filter, v.area, v.index, v.name, v.cmp, v.value, v.negate, v.args);
}
template <class F> void fields(TrigAction& v, F&& f) {
    f(v.kind, v.player, v.filter, v.area, v.triggeringUnit, v.type, v.count, v.index, v.amount, v.duration, v.mod, v.at, v.hasAt,
      v.attackMove, v.text, v.name, v.op, v.speaker, v.portrait, v.voice, v.flag, v.args);
}
template <class F> void fields(CyclePhase& v, F&& f) {
    f(v.id, v.until, v.status);
}
template <class F> void fields(TransportDef& v, F&& f) {
    f(v.slots, v.acceptTags, v.acceptLayers, v.fireFrom, v.loadRange, v.unloadInterval, v.killOnDeath, v.killOnDeathSet, v.heal,
      v.damagePerCargo, v.weaponFromCargo);
}
template <class F> void fields(ToggleDef& v, F&& f) {
    f(v.ability, v.status, v.drain);
}
template <class F> void fields(ItemDrop& v, F&& f) {
    f(v.item, v.chance);
}
template <class F> void fields(ClassAttack& v, F&& f) {
    f(v.cls, v.amount);
}
template <class F> void fields(NeedDef& v, F&& f) {
    f(v.enabled, v.interval, v.room, v.structure, v.starve, v.time, v.cost);
}
template <class F> void fields(ModTarget& v, F&& f) {
    f(v.tags, v.type, v.all);
}
template <class F> void fields(FieldFuelDef& v, F&& f) {
    f(v.field, v.fieldMin, v.materials, v.terrain, v.tags);
}
template <class F> void fields(RaidLootEntry& v, F&& f) {
    f(v.item, v.res, v.countMin, v.countMax, v.amount, v.weight);
}
template <class F> void fields(ModeRect& v, F&& f) {
    f(v.x, v.z, v.w, v.h);
}
template <class F> void fields(LevelDef& v, F&& f) {
    f(v.at, v.modTags, v.modStat, v.modAdd, v.modMul, v.decayEvery, v.decayAmount, v.decayAfter);
}
} // namespace nemi::game
