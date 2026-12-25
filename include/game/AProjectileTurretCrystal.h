#ifndef GAME_APROJECTILETURRETCRYSTAL_H
#define GAME_APROJECTILETURRETCRYSTAL_H

#include "game/AProjectileTurretMissile.h"

class AProjectileTurretCrystal : public AProjectileTurretMissile {
    TDECLARE_CLASS();

public:
    AProjectileTurretCrystal();

    virtual void OnHitWorld(AProjectileHit *a_pHit);
};

#endif
