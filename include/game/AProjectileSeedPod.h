#ifndef GAME_APROJECTILESEEDPOD_H
#define GAME_APROJECTILESEEDPOD_H

#include "game/AGenericProjectile.h"

// A seed pod that an AFuriousFlora or a player throws: it bursts where it
// lands (0x2F0 bytes). Code in game/AProjectileSeedPod.cpp.
class AProjectileSeedPod : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSeedPod(TINT a_iType);
    virtual ~AProjectileSeedPod();

    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fBurstRadius; // 0x2E0: the radius of the burst
};

#endif
