#ifndef GAME_ACOLLISIONMANAGER2_H
#define GAME_ACOLLISIONMANAGER2_H

#include "toshi/T2DList.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "game/ACollisionObject.h"

class ACollisionFunctor;
class AEntityHashFilter;

class TUnk7F07B414;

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
        m_pUnk40 = TNULL;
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
    AEntityHashFilter *m_pUnk40;                                   // 0x40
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
    static ACollisionManager2 *ms_pSingleton __asm__("lbl_80135258");
};

// The object at lbl_80135258: the collision world.
class ACollisionManager2 : public TSingleton<ACollisionManager2> {
public:
    ACollisionManager2();
    virtual ~ACollisionManager2();

    ACollisionObject *Unk7F07C0D8(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, ACollisionObject *a_pUnk,
                              ACollisionFunctor *a_pFilter, TINT a_iUnk2, TINT a_iMask, TINT a_iUnk3) __asm__("fn_7F07C0D8");
    // The first thing a ray hits, with every hit in a_pHits; the range goes
    // in and the distance out.
    ACollisionObject *Unk7F07C9F4(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                              TUnk7F081930Items *a_pHits, ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFilter,
                              TINT a_iUnk, TINT a_iMask, TINT a_iUnk2) __asm__("fn_7F07C9F4");
    // The first thing a ray hits; the range goes in and the distance out.
    ACollisionObject *Unk7F07D228(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                              ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFilter, TINT a_iUnk, TINT a_iMask, TINT a_iUnk2)
        __asm__("fn_7F07D228");
    // Moves a box along a direction (OpenToshi's CollideSweptAABB): the
    // object it hits, with the distance (the range goes in) and the normal.
    // With a step height it can climb steps: a_rfStep is how high.
    ACollisionObject *Unk7F07C420(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                              TFLOAT &a_rfDistance, TVector4 &a_rvNormal, TFLOAT a_fStepHeight, TFLOAT &a_rfStep,
                              ACollisionObject *a_pIgnore, ACollisionFunctor *a_pFunctor, TINT a_iFlags, TUINT32 a_uiMask,
                              TINT a_iUnk) __asm__("fn_7F07C420");
    // Looks up from a_rcStart for the ground above it, at most a_rfDistance
    // away: where it is and its normal.
    TBOOL Unk7F07CE90(TFLOAT &a_rfDistance, ACollisionObject *a_pIgnore, const TVector4 &a_rcStart, TVector4 &a_rvGround,
                      TVector4 &a_rvNormal) __asm__("fn_7F07CE90");
    // Moves a sphere along a direction: the object it hits, with the distance
    // (the range goes in).
    ACollisionObject *Unk7F07D674(const TVector4 &a_rcStart, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                              TFLOAT &a_rfDistance, TVector4 *a_pvNormal, TFLOAT a_fMaxStep, TFLOAT *a_pfStep,
                              ACollisionFunctor *a_pFunctor, ACollisionObject *a_pIgnore, TINT a_iMask, TINT a_iFlags,
                              TUINT a_uiGroupMask) __asm__("fn_7F07D674");
    // Puts what a box touches in a_pHits.
    void Unk7F07DB28(TUnk7F07B414 *a_pHits, const ACollisionManager2BoxQuery *a_pQuery, TINT a_iUnk) __asm__("fn_7F07DB28");
    void Unk7F07DB04(ACollisionObject *a_pUnk) __asm__("fn_7F07DB04");
    // A debug print with its body compiled out. It can't be inlined because
    // of its `...`; OPCODE's files call the copy in this class's unit.
    static void Unk7F07DE4C(const TCHAR *a_szFormat, ...) {}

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
