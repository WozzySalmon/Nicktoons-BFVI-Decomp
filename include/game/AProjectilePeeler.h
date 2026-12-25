#ifndef GAME_APROJECTILEPEELER_H
#define GAME_APROJECTILEPEELER_H

#include "game/AGenericProjectile.h"

class AProjectilePeeler : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectilePeeler();

    AProjectilePeeler();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    void Reset();
};

#endif
