#ifndef GAME_APROJECTILEDEBRIS_H
#define GAME_APROJECTILEDEBRIS_H

#include "game/AGenericProjectile.h"

// A piece of something that broke. Code in game/AProjectileDebris.cpp.
class AProjectileDebris : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDebris();

    AProjectileDebris();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(AProjectileHit *a_pHit);

    void Unk7F157AA0(TINT a_iUnused);
    void Disappear();

    TINT m_iNumBounces;
    TFLOAT m_fUnused2E4;
    TFLOAT m_fUnused2E8;
    TFLOAT m_fUnused2EC;
    TFLOAT m_fUnused2F0;
};

#endif
