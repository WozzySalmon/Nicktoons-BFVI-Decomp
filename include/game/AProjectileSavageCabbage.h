#ifndef GAME_APROJECTILESAVAGECABBAGE_H
#define GAME_APROJECTILESAVAGECABBAGE_H

#include "game/AGenericProjectile.h"

class AModelInstance;
class ACollisionObject;

class AProjectileSavageCabbage : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSavageCabbage();
    virtual ~AProjectileSavageCabbage();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Deactivate(TBOOL a_bExplode);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pHit);

    // Puts the model where the projectile is.
    void UpdateModel();
    // Looks for the ground under it, and puts the shadow there.
    void UpdateShadow();
    TBOOL PlaceShadow(ACollisionObject *a_pGround, TFLOAT a_fDistance);

    TFLOAT m_fBlastRadius;     // 0x2E0
    AModelInstance *m_pModel;  // 0x2E4
    AModelInstance *m_pShadow; // 0x2E8
    TVector4 m_vShadow;        // 0x2F0: where the shadow was last put
};

#endif
