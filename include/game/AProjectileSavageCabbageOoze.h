#ifndef GAME_APROJECTILESAVAGECABBAGEOOZE_H
#define GAME_APROJECTILESAVAGECABBAGEOOZE_H

#include "game/AGenericProjectile.h"

class AProjectileSavageCabbageOoze : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileSavageCabbageOoze();
    virtual ~AProjectileSavageCabbageOoze();
    virtual void OnHitWorld(AProjectileHit *a_pHit);
    virtual void OnHitPlayer(AProjectileHit *a_pHit);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TFLOAT m_fBlastRadius; // 0x2E0
};

#endif
