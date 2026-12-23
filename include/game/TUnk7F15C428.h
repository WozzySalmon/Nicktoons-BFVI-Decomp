#ifndef GAME_TUNK7F15C428_H
#define GAME_TUNK7F15C428_H

#include "toshi/TVector4.h"

class ABaseEntity;
class AGenericProjectile;

// What a projectile hits (0x30 bytes).
struct TUnk7F15C448Result {
    ABaseEntity *m_pEntity; // 0x0: TNULL: the world
    TVector4 m_vPosition;   // 0x10
    TVector4 m_vDirection;  // 0x20: how it flew, or straight up
};

// How a projectile finds what it hits. Code in game/Unk7F15C404.cpp.
class TUnk7F15C428 {
public:
    TUnk7F15C428(AGenericProjectile *a_pOwner, TINT a_iMask, TINT a_iFlags);
    virtual ~TUnk7F15C428() {}
    // Whether something is between two points.
    virtual TBOOL Unk7F15C7A4(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnk7F15C448Result &a_rResult) = 0;

    // Tells the projectile what it hits on its way between two points.
    void Unk7F15C448(const TVector4 &a_rcFrom, const TVector4 &a_rcTo);

    AGenericProjectile *m_pOwner; // 0x0
    TINT m_iFlags;                // 0x4
    TINT m_iMask;                 // 0x8: the groups it hits
    // 0xC: vtable
};

// With a ray.
class TUnk7F15C994 : public TUnk7F15C428 {
public:
    TUnk7F15C994(AGenericProjectile *a_pOwner, TINT a_iMask, TINT a_iFlags) TSTRIPPED;
    virtual TBOOL Unk7F15C7A4(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnk7F15C448Result &a_rResult);
};

// With a box.
class TUnk7F15C568 : public TUnk7F15C428 {
public:
    TUnk7F15C568(AGenericProjectile *a_pOwner, const TVector4 &a_rcHalfSize, TINT a_iMask, TINT a_iFlags) TSTRIPPED;
    virtual TBOOL Unk7F15C7A4(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnk7F15C448Result &a_rResult);

    TVector4 m_vHalfSize; // 0x10
};

// With a sphere.
class TUnk7F15C758 : public TUnk7F15C428 {
public:
    TUnk7F15C758(AGenericProjectile *a_pOwner, TFLOAT a_fRadius, TINT a_iMask, TINT a_iFlags);
    virtual TBOOL Unk7F15C7A4(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnk7F15C448Result &a_rResult);

    TFLOAT m_fRadius; // 0x10
};

#endif
