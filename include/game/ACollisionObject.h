#ifndef GAME_ACOLLISIONOBJECT_H
#define GAME_ACOLLISIONOBJECT_H

#include "toshi/T2DList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/ACollisionModelSet.h"
#include "game/TUnk7F07B414.h"

class ABaseEntity;
class TObject;
class ACollisionModelInstance;

// A collision object (0xD0 bytes; TUnk7F068444 in Nicktoons Unite!): a box,
// which here can be turned, or the meshes of a model. Code in
// game/Unk7F082750.cpp.
class ACollisionObject : public T2DList<ACollisionObject>::Node {
public:
    enum {
        FLAG_ORIENTED = 1,     // the box is turned by m_oMatrix
        FLAG_UNK2 = 2,
        FLAG_BOUNDS_DIRTY = 4, // Unk7F085BBC works out m_vBounds
    };

    ACollisionObject(TObject *a_pOwner, TINT a_iType, TINT a_iFlags);
    virtual ~ACollisionObject();

    // A moving box.
    TBOOL Unk7F0828A4(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                      TFLOAT &a_rfDistance, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                      ACollisionFunctor *a_pFunctor) __asm__("fn_7F0828A4");
    // A ray; the last argument is for the meshes.
    TBOOL Unk7F082B14(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TINT a_iUnk)
        __asm__("fn_7F082B14");
    TBOOL Unk7F082BC4(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                      TUnk7F081930Items *a_pHits, TINT a_iUnk) __asm__("fn_7F082BC4");
    // A moving sphere.
    TBOOL Unk7F083978(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection, TFLOAT *a_pfDistance,
                      TVector4 *a_pvNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep, ACollisionFunctor *a_pFunctor, TUINT a_uiMask) __asm__("fn_7F083978");
    // A sphere (radius in w).
    TBOOL Unk7F083B64(const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask, ACollisionFunctor *a_pFunctor) __asm__("fn_7F083B64");
    // A box, with the list of what it touches.
    void Unk7F083C38(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUnk7F07B414Hits *a_pHits, TINT a_iUnk)
        __asm__("fn_7F083C38");
    TBOOL Unk7F083D00(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask, ACollisionFunctor *a_pFunctor) __asm__("fn_7F083D00");
    const TVector4 &GetCenter() const TSTRIPPED;
    const TVector4 &GetHalfSize() const TSTRIPPED;
    TBOOL IsOriented() const TSTRIPPED;
    // The half size of the box around it.
    const TVector4 &GetBounds() TSTRIPPED;
    // A box that isn't turned.
    TBOOL IsAxisAligned() const TSTRIPPED;
    void SetCenter(const TVector4 &a_rcCenter) TSTRIPPED;
    void SetHalfSize(const TVector4 &a_rcHalfSize) TSTRIPPED;
    // Whether it is in one of the groups of a query's mask.
    TBOOL IsInGroup(TINT a_iMask) const TSTRIPPED;
    TObject *GetOwner() const TSTRIPPED;
    // The entity it belongs to, or TNULL (types 1 and 2).
    ABaseEntity *GetEntity() const TSTRIPPED;
    TFLOAT GetRadius() TSTRIPPED;
    void SetMatrix(const TMatrix44 &a_rcMatrix) TSTRIPPED;
    // The meshes it is made of, instead of a box.
    void SetModelInstance(ACollisionModelInstance *a_pInstance) TSTRIPPED;
    void SetWorldBounds(const TVector4 &a_rcMin, const TVector4 &a_rcMax) TSTRIPPED;
    void Unk7F085B8C();
    void Unk7F085BA8(TFLOAT a_fValue);
    void Unk7F085BBC() __asm__("fn_7F085BBC");

    static TBOOL Unk7F082CC0(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                             TFLOAT *a_pfDistance, TVector4 *a_pvNormal, const TVector4 &a_rcBoxCenter,
                             TVector4 a_vBoxHalf) __asm__("fn_7F082CC0");
    static TBOOL SphereIntersectsAABB(const TVector4 &a_rcSphere, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize);
    static TBOOL Unk7F083DC0(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, const TVector4 &a_rcCenter,
                             const TMatrix44 &a_rcMatrix, TVector4 a_vHalfSize, TFLOAT &a_rfDistance)
        __asm__("fn_7F083DC0");
    static TBOOL Unk7F083EA8(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                             TFLOAT *a_pfDistance, TVector4 *a_pvNormal, const TVector4 &a_rcBoxCenter,
                             const TMatrix44 &a_rcMatrix, const TVector4 &a_rcBoxHalf) __asm__("fn_7F083EA8");
    static TBOOL Unk7F0852FC(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                             TFLOAT &a_rfDistance, TVector4 &a_rvNormal, const TVector4 &a_rcBoxCenter, const TMatrix44 &a_rcMatrix,
                             const TVector4 &a_rcBoxHalf, ACollisionFunctor *a_pFunctor) __asm__("fn_7F0852FC");

    // The object is allocated with 0xD0 bytes, so something in it is aligned
    // to 16.
    TVector4 m_vCenter; // 0x10
    TVector4 m_vHalfSize;  // 0x20
    TVector4 m_vBounds;    // 0x30: the half size of the box around the turned box
    TMatrix44 m_oMatrix;   // 0x40
    TUINT32 m_uiFlags80;   // 0x80
    ACollisionModelInstance *m_pUnk84; // 0x84: the meshes, or TNULL for a box
    TObject *m_pOwner;     // 0x88
    TINT m_iUnk8C;         // 0x8C: groups?
    TINT m_iType;          // 0x90
    TFLOAT m_fUnk94;       // 0x94: the radius around the centre
    TVector4 m_vMin;       // 0xA0: the box around it in the world
    TVector4 m_vMax;       // 0xB0
};

inline const TVector4 &ACollisionObject::GetCenter() const
{
    return m_vCenter;
}

inline const TVector4 &ACollisionObject::GetHalfSize() const
{
    return m_vHalfSize;
}

inline TObject *ACollisionObject::GetOwner() const
{
    return m_pOwner;
}

inline ABaseEntity *ACollisionObject::GetEntity() const
{
    if (m_iType == 1 || m_iType == 2)
        return (ABaseEntity *)GetOwner();
    return TNULL;
}

inline TBOOL ACollisionObject::IsOriented() const
{
    return m_uiFlags80 & FLAG_ORIENTED;
}

inline const TVector4 &ACollisionObject::GetBounds()
{
    if (IsOriented()) {
        if (m_uiFlags80 & FLAG_BOUNDS_DIRTY)
            Unk7F085BBC();
        return m_vBounds;
    }
    return m_vHalfSize;
}

inline TBOOL ACollisionObject::IsAxisAligned() const
{
    return !m_pUnk84 && !IsOriented();
}

inline TBOOL ACollisionObject::IsInGroup(TINT a_iMask) const
{
    return (m_iUnk8C & a_iMask) != 0;
}

inline TFLOAT ACollisionObject::GetRadius()
{
    if (m_uiFlags80 & FLAG_UNK2)
        Unk7F085B8C();
    return m_fUnk94;
}

inline void ACollisionObject::SetCenter(const TVector4 &a_rcCenter)
{
    m_vCenter = a_rcCenter;
}

inline void ACollisionObject::SetHalfSize(const TVector4 &a_rcHalfSize)
{
    m_vHalfSize = a_rcHalfSize;
    m_uiFlags80 |= FLAG_UNK2 | FLAG_BOUNDS_DIRTY;
}

inline void ACollisionObject::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix = a_rcMatrix;
    m_uiFlags80 |= FLAG_BOUNDS_DIRTY;
}

inline void ACollisionObject::SetModelInstance(ACollisionModelInstance *a_pInstance)
{
    m_pUnk84 = a_pInstance;
}

inline void ACollisionObject::SetWorldBounds(const TVector4 &a_rcMin, const TVector4 &a_rcMax)
{
    m_vMin = a_rcMin;
    m_vMax = a_rcMax;
}

#endif
