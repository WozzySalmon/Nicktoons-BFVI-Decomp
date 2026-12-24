#ifndef GAME_APROJECTILECRUSTYBOOMERANG_H
#define GAME_APROJECTILECRUSTYBOOMERANG_H

#include "game/AGenericProjectile.h"

// The claw that an ACrustyArmoured throws and that comes back to it (0x340
// bytes). Code in game/AProjectileCrustyBoomerang.cpp.
class AProjectileCrustyBoomerang : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_None,
        STATE_Out,    // to the point beside the target
        STATE_Turn,   // around the target
        STATE_Back,
        STATE_Curve   // after it is back
    };

    AProjectileCrustyBoomerang();
    virtual ~AProjectileCrustyBoomerang();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);

    void SetOwner(ABaseEntity *a_pOwner);
    void Launch();
    void Stop();
    void SetState(TINT a_eState);
    TFLOAT GetSpeed();

    TFLOAT m_fBest;       // 0x2E0: the smallest distance or angle yet
    TINT m_eState;        // 0x2E4
    TVector4 m_vStart;    // 0x2F0
    TVector4 m_vTarget;   // 0x300
    TVector4 m_vFacing;   // 0x310: it spins
    TVector4 m_vOutPoint; // 0x320: on one side of the target
    TVector4 m_vBackPoint; // 0x330: on the other
};

#endif
