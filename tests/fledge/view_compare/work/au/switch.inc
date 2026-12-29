    switch (weaponCueEventType(ev.type, ev.flags)) {
    case kEvAttack: {
        const int t = typeOf(ev.a);
        SoundId s = kNoSound;
        if (t >= 0 && ev.value >= 0 && size_t(ev.value) < types_[size_t(t)].weapons.size()) s = types_[size_t(t)].weapons[size_t(ev.value)].attack;
        world(s != kNoSound ? s : cueFor(t, Cue::Attack));
        break;
    }
    case kEvShotEnd: {   // a = shooter, value = weapon index: the bullet at the wall, the rocket's blast
        const int t = typeOf(ev.a);
        if (t >= 0 && ev.value >= 0 && size_t(ev.value) < types_[size_t(t)].weapons.size()) world(types_[size_t(t)].weapons[size_t(ev.value)].end);
        break;
    }
    case kEvHit: {
        const int src = typeOf(ev.b);
        SoundId s = kNoSound;
        if (src >= 0) {
            const auto& cues = types_[size_t(src)].weapons;
            const size_t last = last_ >= 0 ? size_t(last_) : cues.size();
            if (last < cues.size() && cues[last].hit != kNoSound) s = cues[last].hit;
            else for (auto& ws : types_[size_t(src)].weapons) if (ws.hit != kNoSound) { s = ws.hit; break; }
        }
        world(s != kNoSound ? s : cueFor(src, Cue::Hit));
        break;
    }
    case kEvMiss: world(cueFor(typeOf(ev.a), Cue::Miss)); break;
    case kEvDied: world(cueFor(int(ev.value), Cue::Died)); break;
    case kEvSpawned: world(cueFor(int(ev.value), Cue::Spawned)); break;
    case kEvAbility: {
        const int t = typeOf(ev.a);
        SoundId s = kNoSound;
        if (t >= 0 && ev.value >= 0 && size_t(ev.value) < types_[size_t(t)].abilities.size()) s = types_[size_t(t)].abilities[size_t(ev.value)];
        world(s != kNoSound ? s : cueFor(t, Cue::Ability));
        break;
    }
    case kEvTrainStarted: own(Cue::TrainStarted, int(ev.value), false); break;
    case kEvTrainDone: own(Cue::Ready, int(ev.value), false); break;
    case kEvBuildPlaced: own(Cue::BuildPlaced, int(ev.value), true); break;
    case kEvBuildDone: own(Cue::BuildDone, int(ev.value), false); break;
    case kEvGathered: own(Cue::Gathered, typeOf(ev.a), true); break;
    case kEvResearched: own(Cue::Researched, -1, false); break;
    case kEvLevelUp: own(Cue::LevelUp, typeOf(ev.a), false); break;
    case kEvReadyToPlace: own(Cue::ReadyToPlace, int(ev.value), false); break;
    case kEvSold: own(Cue::Sold, int(ev.value), false); break;
    case kEvRegionClaimed: own(Cue::RegionClaimed, -1, false); break;
    case kEvLowPower: own(Cue::LowPower, -1, false); break;
    case kEvUpgraded: own(Cue::Upgraded, int(ev.value), false); break;
    case kEvNotEnough:
        if (!mine) break;
        if (ev.value == 255) playAt(either(Cue::NotEnoughSupply, Cue::NotEnough), ev.pos, false);
        else if (ev.value == 254) playAt(either(Cue::NoRoom, Cue::Error), ev.pos, false);
        else missing(ev.value);
        break;
    case kEvCaptured: // player = new owner, value = previous owner
        if (mine) playAt(cueFor(typeOf(ev.a), Cue::Captured), ev.pos, false);
        else if (viewer_ != 0 && ev.value == viewer_) playAt(cueFor(typeOf(ev.a), Cue::Lost), ev.pos, false);
        else world(cueFor(-1, Cue::Captured)); // a type's own "captured" is the viewer's announcement
        break;
    case kEvPlayerDefeated:
        if (ev.player != viewer_) playAt(cueFor(-1, Cue::PlayerDefeated), ev.pos, false);
        break;
    case kEvWave: playAt(cueFor(-1, Cue::Wave), ev.pos, false); break;
    case kEvMessage:
        if (ev.player == 0 || mine) playAt(cueFor(-1, Cue::Message), ev.pos, false);
        break;
    default: break;
    }
