#ifndef GAME_APROJECTILEGENOOZE_H
#define GAME_APROJECTILEGENOOZE_H

#include "game/AGenericProjectile.h"

// The ooze an APropGenerator fires (0x2F0 bytes): an enemy comes out where it
// lands. Code in game/Unk7F157F78.cpp.
class AProjectileGenOoze : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileGenOoze();
    virtual ~AProjectileGenOoze();
    virtual void Unk06(void *a_pUnk) __asm__("Unk7F1580B8__18AProjectileGenOoze");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    void SetTarget(TVector4 a_vTarget) TSTRIPPED;

    TVector4 m_vTarget; // 0x2E0
};

inline void AProjectileGenOoze::SetTarget(TVector4 a_vTarget) { m_vTarget = a_vTarget; }

#endif
