#ifndef GAME_APROJECTILEWANDASTAR_H
#define GAME_APROJECTILEWANDASTAR_H

#include "game/AGenericProjectile.h"

class AProjectileWandaStar : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileWandaStar();
    virtual ~AProjectileWandaStar();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    void Reset();
};

#endif
