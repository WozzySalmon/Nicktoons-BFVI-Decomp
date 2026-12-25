#ifndef GAME_APROJECTILEECTOBOLT_H
#define GAME_APROJECTILEECTOBOLT_H

#include "game/AGenericProjectile.h"

class AProjectileEctoBolt : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileEctoBolt();
    virtual ~AProjectileEctoBolt();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    void Reset();
};

#endif
