#ifndef GAME_ACOLLISIONMANAGER2_H
#define GAME_ACOLLISIONMANAGER2_H

#include "toshi/T2DList.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "game/ACollisionObject.h"

class ACollisionFunctor;
class AEntityHashFilter;

class ACollisionHitPool;

// A search for what a box touches (TUnk801958E8BoxQuery in Nicktoons
// Unite!), 0x60 bytes.
struct ACollisionManager2BoxQuery {
    ACollisionManager2BoxQuery()
    {
        m_iUnk00 = 2;
        m_iFlags = 0;
        m_iMask = -1;
        m_iUnk38 = 0x27;
        m_pIgnored = TNULL;
        m_pFilter = TNULL;
        m_iUnk44 = 0;
        m_fUnk48 = -1.0f;
        m_fUnk4C = -1.0f;
        m_vUnk50 = TVector4::VEC_ZERO;
    }

    TINT m_iUnk00;                                    // 0x0
    TVector4 m_vCentre;  // 0x10
    TVector4 m_vExtents;                              // 0x20
    TINT m_iFlags;                                    // 0x30
    TINT m_iMask;                                     // 0x34
    TINT m_iUnk38;                                    // 0x38
    ACollisionObject *m_pIgnored;                         // 0x3C
    AEntityHashFilter *m_pFilter;                                   // 0x40
    TINT m_iUnk44;                                    // 0x44
    TFLOAT m_fUnk48;                                  // 0x48
    TFLOAT m_fUnk4C;                                  // 0x4C
    TVector4 m_vUnk50;                                // 0x50
};

class ACollisionManager2;
template <>
class TSingleton<ACollisionManager2> {
public:
    TSingleton();
    ~TSingleton();
    static ACollisionManager2 *GetSingleton() { return ms_pSingleton; }
    static ACollisionManager2 *ms_pSingleton;
};

// The object at TSingleton<ACollisionManager2>::ms_pSingleton: the collision world.
class ACollisionManager2 : public TSingleton<ACollisionManager2> {
public:
    ACollisionManager2();
    virtual ~ACollisionManager2();

    ACollisionObject *CollideAABB(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, ACollisionObject *a_pUnk,
                              ACollisionFunctor *a_pFilter, TINT a_iUnk2, TINT a_iMask, TINT a_iUnk3);
    // The first thing a ray hits, with every hit in a_pHits; the range goes
    // in and the distance out.
    ACollisionObject *CollideRay(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                              ACollisionRayHits *a_pHits, ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFilter,
                              TINT a_iUnk, TINT a_iMask, TINT a_iUnk2);
    // The first thing a ray hits; the range goes in and the distance out.
    ACollisionObject *CollideRaySolidFast(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                              ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFilter, TINT a_iUnk, TINT a_iMask, TINT a_iUnk2);
    // Moves a box along a direction (OpenToshi's CollideSweptAABB): the
    // object it hits, with the distance (the range goes in) and the normal.
    // With a step height it can climb steps: a_rfStep is how high.
    ACollisionObject *CollideSweptAABB(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                              TFLOAT &a_rfDistance, TVector4 &a_rvNormal, TFLOAT a_fStepHeight, TFLOAT &a_rfStep,
                              ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFunctor, TINT a_iFlags, TUINT32 a_uiMask,
                              TINT a_iUnk);
    // Looks up from a_rcStart for the ground above it, at most a_rfDistance
    // away: where it is and its normal.
    TBOOL CollideRayUp(TFLOAT &a_rfDistance, ACollisionObject *a_pIgnore, const TVector4 &a_rcStart, TVector4 &a_rvGround,
                      TVector4 &a_rvNormal);
    // Moves a sphere along a direction: the object it hits, with the distance
    // (the range goes in).
    ACollisionObject *CollideSweptSphere(const TVector4 &a_rcStart, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                              TFLOAT &a_rfDistance, TVector4 *a_pvNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep,
                              ACollisionFunctor *a_pFunctor, ACollisionObject *a_pIgnore, TINT a_iMask, TINT a_iFlags,
                              TUINT a_uiGroupMask);
    // Puts what a box touches in a_pHits.
    void CollectHits(ACollisionHitPool *a_pHits, const ACollisionManager2BoxQuery *a_pQuery, TINT a_iUnk) ;
    void AddObject(ACollisionObject *a_pUnk) ;
    // A debug print with its body compiled out. It can't be inlined because
    // of its `...`; OPCODE's files call the copy in this class's unit.
    static void DebugPrint(const TCHAR *a_szFormat, ...) {}

    T2DList<ACollisionObject> m_oList; // 0x0
};

inline TSingleton<ACollisionManager2>::TSingleton()
{
    ms_pSingleton = static_cast<ACollisionManager2 *>(this);
}

inline TSingleton<ACollisionManager2>::~TSingleton()
{
    ms_pSingleton = TNULL;
}


#endif
