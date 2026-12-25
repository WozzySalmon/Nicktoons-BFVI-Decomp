#ifndef GAME_APROJECTILETHROWINGSTAR_H
#define GAME_APROJECTILETHROWINGSTAR_H

#include "game/AGenericProjectile.h"

class AProjectileThrowingStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileThrowingStar();
    virtual ~AProjectileThrowingStar();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    void Reset();
};

#endif
