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
    virtual void OnHitWorld(TUnk7F15C448Result *a_pUnk);
    virtual void OnHitEnemy(TUnk7F15C448Result *a_pUnk);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pUnk);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pUnk);

    void ActivateWithRadius(ABaseEntity *a_pOwner, TFLOAT a_fUnk);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
