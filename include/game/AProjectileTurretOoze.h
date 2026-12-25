#ifndef GAME_APROJECTILETURRETOOZE_H
#define GAME_APROJECTILETURRETOOZE_H

#include "game/AProjectileTurretMissile.h"

class AProjectileTurretOoze : public AProjectileTurretMissile {
    TDECLARE_CLASS();

public:
    AProjectileTurretOoze();

    virtual void OnHitWorld(AProjectileHit *a_pHit);
};

#endif
