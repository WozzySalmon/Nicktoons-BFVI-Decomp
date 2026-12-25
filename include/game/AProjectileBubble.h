#ifndef GAME_APROJECTILEBUBBLE_H
#define GAME_APROJECTILEBUBBLE_H

#include "game/AGenericProjectile.h"

class AProjectileBubble : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileBubble();
    virtual ~AProjectileBubble();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    void Reset();
};

#endif
