#ifndef GAME_APROJECTILEDEBRIS_H
#define GAME_APROJECTILEDEBRIS_H

#include "game/AGenericProjectile.h"

// A piece of something that broke. Code in game/Unk7F157910.cpp.
class AProjectileDebris : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDebris();

    AProjectileDebris();

    virtual void Activate(ABaseEntity *a_pUnk);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pUnk);

    void Unk7F157AA0(TINT a_iUnk);
    void Unk7F157AA4();

    TINT m_iUnk2E0;
    TFLOAT m_fUnk2E4;
    TFLOAT m_fUnk2E8;
    TFLOAT m_fUnk2EC;
    TFLOAT m_fUnk2F0;
};

#endif
