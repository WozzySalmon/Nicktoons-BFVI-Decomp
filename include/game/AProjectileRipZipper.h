#ifndef GAME_APROJECTILERIPZIPPER_H
#define GAME_APROJECTILERIPZIPPER_H

#include "game/AGenericProjectile.h"

// What an APropRipZipper fires.
class AProjectileRipZipper : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileRipZipper();
    virtual ~AProjectileRipZipper();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitEnemy(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    void ActivateWithRadius(ABaseEntity *a_pOwner, TFLOAT a_fRadius);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
