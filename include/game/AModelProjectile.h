#ifndef GAME_AMODELPROJECTILE_H
#define GAME_AMODELPROJECTILE_H

#include "game/AGenericProjectile.h"

class AModelInstance;

// A projectile with a model (0x2F0 bytes). Code in game/AModelProjectile.cpp.
class AModelProjectile : public AGenericProjectile {
public:
    AModelProjectile(TINT a_iType, const TCHAR *a_szModel);
    virtual ~AModelProjectile();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    virtual void OnHitEntity(AProjectileHit *a_pHit);

    // Takes it out of the game.
    void Stop();
    void SetModelVisible(TBOOL a_bVisible);
    // Puts the model where the projectile is.
    void UpdateModel();

    AModelInstance *m_pModel; // 0x2E0: or TNULL
    TINT m_iSequence;         // 0x2E4: "anim_loop"
};

#endif
