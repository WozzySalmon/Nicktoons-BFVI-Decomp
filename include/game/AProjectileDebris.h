#ifndef GAME_APROJECTILEDEBRIS_H
#define GAME_APROJECTILEDEBRIS_H

#include "game/AGenericProjectile.h"

// A piece of something that broke. Code in game/Unk7F157910.cpp.
class AProjectileDebris : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    virtual ~AProjectileDebris();

    AProjectileDebris() __asm__("fn_7F157980");

    virtual void Unk03(void *a_pUnk) __asm__("fn_7F157A4C");
    virtual void Unk04(TFLOAT a_fDeltaTime) __asm__("fn_7F157AE0");
    virtual void Unk06(void *a_pUnk) __asm__("fn_7F157B00");

    void Unk7F157AA0(TINT a_iUnk) __asm__("fn_7F157AA0");
    void Unk7F157AA4() __asm__("fn_7F157AA4");

    TINT m_iUnk2E0;
    TFLOAT m_fUnk2E4;
    TFLOAT m_fUnk2E8;
    TFLOAT m_fUnk2EC;
    TFLOAT m_fUnk2F0;
};

#endif
