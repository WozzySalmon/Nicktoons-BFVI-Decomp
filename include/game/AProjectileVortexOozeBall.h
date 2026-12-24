#ifndef GAME_APROJECTILEVORTEXOOZEBALL_H
#define GAME_APROJECTILEVORTEXOOZEBALL_H

#include "game/AGenericProjectile.h"

// The ball of ooze that the vortex monster throws (0x2F0 bytes): an enemy
// comes out of it. Code in game/AProjectileVortexOozeBall.cpp.
class AProjectileVortexOozeBall : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileVortexOozeBall();
    virtual ~AProjectileVortexOozeBall();
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);

    void SetRadius(TFLOAT a_fRadius);
    void SetTarget(TVector4 a_vTarget) TSTRIPPED;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TVector4 m_vTarget; // 0x2E0: where it was thrown
};

inline void AProjectileVortexOozeBall::SetTarget(TVector4 a_vTarget) { m_vTarget = a_vTarget; }

#endif
