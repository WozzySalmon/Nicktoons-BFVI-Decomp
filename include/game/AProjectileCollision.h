#ifndef GAME_APROJECTILECOLLISION_H
#define GAME_APROJECTILECOLLISION_H

#include "toshi/TVector4.h"

class ABaseEntity;
class AGenericProjectile;

// What a projectile hits (0x30 bytes).
struct AProjectileHit {
    ABaseEntity *m_pEntity; // 0x0: TNULL: the world
    TVector4 m_vPosition;   // 0x10
    TVector4 m_vDirection;  // 0x20: how it flew, or straight up
};

// How a projectile finds what it hits. Code in game/AGenericProjectile.cpp.
class AProjectileCollision {
public:
    AProjectileCollision(AGenericProjectile *a_pOwner, TINT a_iMask, TINT a_iFlags);
    virtual ~AProjectileCollision() {}
    // Whether something is between two points.
    virtual TBOOL Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult) = 0;

    // Tells the projectile what it hits on its way between two points.
    void CheckMove(const TVector4 &a_rcFrom, const TVector4 &a_rcTo);

    AGenericProjectile *m_pOwner; // 0x0
    TINT m_iFlags;                // 0x4
    TINT m_iMask;                 // 0x8: the groups it hits
    // 0xC: vtable
};

// With a ray.
class AProjectileRayCollision : public AProjectileCollision {
public:
    AProjectileRayCollision(AGenericProjectile *a_pOwner, TINT a_iMask, TINT a_iFlags) TSTRIPPED;
    virtual TBOOL Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult);
};

// With a box.
class AProjectileBoxCollision : public AProjectileCollision {
public:
    AProjectileBoxCollision(AGenericProjectile *a_pOwner, const TVector4 &a_rcHalfSize, TINT a_iMask, TINT a_iFlags) TSTRIPPED;
    virtual TBOOL Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult);

    TVector4 m_vHalfSize; // 0x10
};

// With a sphere.
class AProjectileSphereCollision : public AProjectileCollision {
public:
    AProjectileSphereCollision(AGenericProjectile *a_pOwner, TFLOAT a_fRadius, TINT a_iMask, TINT a_iFlags);
    virtual TBOOL Collide(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, AProjectileHit &a_rResult);

    TFLOAT m_fRadius; // 0x10
};

#endif
