#ifndef GAME_APROJECTILEPOOL_H
#define GAME_APROJECTILEPOOL_H

#include "toshi/Defines.h"

class AProjectile;

// A pool of the projectiles of one type (OpenToshi's), 0xC bytes. Code in
// game/AProjectilePool.cpp.
class AProjectilePool {
public:
    AProjectilePool(AProjectile **a_ppProjectiles, TUINT a_uiSize);
    virtual ~AProjectilePool();

    void Tick(TFLOAT a_fDeltaTime);
    // One that isn't active, or TNULL.
    AProjectile *GetFreeProjectile();

    AProjectile **m_ppProjectiles; // 0x0
    TUINT m_uiSize;                // 0x4
    // 0x8: vtable
};

#endif
