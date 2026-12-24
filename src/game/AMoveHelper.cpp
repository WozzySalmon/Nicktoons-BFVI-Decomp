// Unit 0x7F0C9AA0-0x7F0CA934: moving an entity against the level
// (include/game/AMoveHelper.h).
#include <new>
#include <string.h>
#include "toshi/TTextureNames.h"
#include "game/ACharEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/APathfindingComponent.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionManager2.h"
#include "game/AGndMotorComponent.h"
#include "game/AMoveHelper.h"
#include "toshi/TMath.h"

extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");
extern const TFLOAT g_fGroundCos __asm__("lbl_80136C44");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");
// How straight at a step an entity has to go to climb it.
extern TFLOAT lbl_8013554C __asm__("lbl_8013554C");

// Collects the objects that don't stop the entity.
class AMoveHelperMoveHelperFunctor : public ACollisionFunctor {
public:
    AMoveHelperMoveHelperFunctor(AMoveHelperTouchList *a_pTouched) : m_pTouched(a_pTouched) {}
    virtual ~AMoveHelperMoveHelperFunctor() {}

    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject)
    {
        if (m_pTouched)
            m_pTouched->Add(a_pObject, TVector4::VEC_ZERO, TString8());
        return TFALSE;
    }

    AMoveHelperTouchList *m_pTouched; // 0x4
};

// The entity's own position when the middle of its box is at a_rcCenter.
void CenterToPosition(ACharEntity *a_pEntity, const TVector4 &a_rcCenter, TVector4 &a_rvPosition);

static inline TBOOL HasFlag(TINT a_iFlags, TINT a_iFlag)
{
    return (a_iFlags & a_iFlag) != 0;
}

TVector4 AMoveHelper::PerformClampedMove(ACharEntity *a_pEntity, const TVector4 &a_rcMove, TVector4 &a_rvPosition, AMoveHelperTouchList *a_pTouched)
{
    TINT iNumTouched = a_pTouched ? a_pTouched->Size() : 0;
    TVector4 vMove = a_rcMove;
    TVector4 vStart = a_pEntity->GetBasePosition();
    TVector4 vEnd;
    TVector4 vDirection;
    TVector4 vNormal;
    vEnd = vStart + a_rcMove;
    vDirection = vEnd - vStart;
    TFLOAT fDistance = vDirection.Magnitude();
    if (fDistance <= 0.0f) {
        CenterToPosition(a_pEntity, vStart, a_rvPosition);
        return a_rcMove;
    }
    TFLOAT fLeft = fDistance;
    vDirection.Divide(fDistance);
    TFLOAT fStepHeight = a_pEntity->GetStepUpHeight();
    if (!a_pEntity->GetMotor()->IsOnGround(g_fOnGroundTime))
        fStepHeight = 0.0f;

    TINT iFlags = 0;
    if (a_pEntity->GetPathfinding()) {
        TINT iCollisionFlags = a_pEntity->GetPathfinding()->m_iCollisionFlags;
        if (HasFlag(iCollisionFlags, 2))
            iFlags |= 8;
        if (HasFlag(iCollisionFlags, 0x20))
            iFlags |= 0x28;
        if (HasFlag(iCollisionFlags, 4))
            iFlags |= 1;
        if (HasFlag(iCollisionFlags, 8))
            iFlags |= 2;
    }

    AMoveHelperMoveHelperFunctor oFunctor(a_pTouched);
    TFLOAT fStep;
    if (!ACollisionManager2::GetSingleton()->CollideSweptAABB(vStart, a_pEntity->GetHalfSize(), vDirection, fLeft, vNormal, fStepHeight, fStep,
                                   a_pEntity->GetCollisionObject(), &oFunctor, iFlags, a_pEntity->GetCollisionMask(), 4)) {
        CenterToPosition(a_pEntity, vEnd, a_rvPosition);
        return a_rcMove;
    }

    if (fStep > 0.0f && -vNormal.y < g_fGroundCos && vNormal.DotProduct3(vDirection) < lbl_8013554C) {
        // It hit a step: goes on from above it.
        fStep += 0.095f;
        vStart.y -= fStep;
        TVector4 vPosition;
        if (SlideMove(a_pEntity, vStart, vMove, vPosition, a_pTouched)) {
            CenterToPosition(a_pEntity, vPosition, a_rvPosition);
            return vMove;
        }
    } else {
        TVector4 vPosition;
        if (SlideMove(a_pEntity, vStart, vMove, vPosition, a_pTouched)) {
            CenterToPosition(a_pEntity, vPosition, a_rvPosition);
            return vMove;
        }
    }

    CenterToPosition(a_pEntity, a_pEntity->GetBasePosition(), a_rvPosition);
    if (a_pTouched) {
        while (a_pTouched->Size() > iNumTouched)
            a_pTouched->PopBack();
    }
    return TVector4::VEC_ZERO;
}

void AMoveHelperTouchList::Add(ACollisionObject *a_pObject, const TVector4 &a_rcNormal, const TCHAR *a_szGroup)
{
    if (Size() < GetMaxSize()) {
        for (TINT i = 0; i < Size(); i++) {
            if (m_aItems[i].m_pObject == a_pObject)
                return;
        }
        AMoveHelperObjectTouched *pItem = PushBack();
        pItem->m_pObject = a_pObject;
        pItem->m_vNormal = a_rcNormal;
        strcpy(pItem->m_szGroup, a_szGroup);
    }
}

// Inline, but defined after its uses: the compiler writes it out.
inline void CenterToPosition(ACharEntity *a_pEntity, const TVector4 &a_rcCenter, TVector4 &a_rvPosition)
{
    a_rvPosition = a_rcCenter;
    a_rvPosition.y += a_pEntity->GetHalfSize().y;
}

// The same as the functor above for the part of the move that slides along
// things: it also skips the triangles under the entity that face up.
class AMoveHelperSlideCollisionFunctor : public ACollisionFunctor {
public:
    AMoveHelperSlideCollisionFunctor(AMoveHelperTouchList *a_pTouched) : m_pTouched(a_pTouched) { m_szGroup[0] = '\0'; }
    virtual ~AMoveHelperSlideCollisionFunctor() {}

    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle)
    {
        if (a_rcNormal.y <= -g_fGroundCos && a_pTriangle) {
            TFLOAT fLowest = TMath::Max(a_pTriangle[0].y, a_pTriangle[1].y, a_pTriangle[2].y);
            return m_fBottom > fLowest;
        }
        return TFALSE;
    }
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iUnk) { strcpy(m_szGroup, a_rcGroupName.m_pBuffer); }
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject)
    {
        if (m_pTouched)
            m_pTouched->Add(a_pObject, TVector4::VEC_ZERO, TString8());
        return TFALSE;
    }

    TCHAR m_szGroup[0x40];    // 0x4
    AMoveHelperTouchList *m_pTouched; // 0x44
    TFLOAT m_fBottom;         // 0x48: the entity's
};

TBOOL AMoveHelper::SlideMove(ACharEntity *a_pEntity, const TVector4 &a_rcStart, TVector4 &a_rvMove, TVector4 &a_rvPosition, AMoveHelperTouchList *a_pTouched)
{
    a_rvPosition = a_rcStart;
    AMoveHelperSlideCollisionFunctor oFunctor(a_pTouched);
    TBOOL bVertical = TFALSE;
    TINT iSteps = 0;
    TVector4 vDirection;
    TVector4 vNormal;
    TVector4 vMove;
    vMove = a_rvMove;
    while (iSteps <= 3) {
        const TVector4 &rcHalfSize = a_pEntity->GetHalfSize();
        TFLOAT fLength = vMove.Magnitude();
        oFunctor.m_fBottom = a_rvPosition.y + rcHalfSize.y;
        if (fLength <= g_fEpsilon)
            break;
        TFLOAT fDistance = fLength;
        vDirection = vMove;
        vDirection.Divide(fLength);
        TFLOAT fStep;
        ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptAABB(a_rvPosition, rcHalfSize, vDirection, fDistance, vNormal, 0.0f, fStep,
                                                       a_pEntity->GetCollisionObject(), &oFunctor, 0, a_pEntity->GetCollisionMask(), 4);
        a_rvPosition.Add(vDirection * fDistance);
        if (!pHit)
            break;
        if (a_pTouched)
            a_pTouched->Add(pHit, vNormal, oFunctor.m_szGroup);

        TVector4 vMask(1.0f, 1.0f, 1.0f, 1.0f);
        if (vNormal.y > -g_fGroundCos && vNormal.y < g_fGroundCos) {
            // A wall: pushes it back level, unless it goes down.
            if (!(a_rvMove.y > 0.0f && vMove.y > 0.0f)) {
                vNormal.y = 0.0f;
                vNormal.Normalise();
            }
            vMask.y = 0.0f;
        } else {
            bVertical = TTRUE;
        }
        iSteps++;
        a_rvPosition.Add(vNormal * vMask * AStaticCVars::cvCollisionOffset.m_fValue);

        // What is left of the move bounces off a little and slides on.
        TVector4 vReflected = vDirection + vNormal * (TVector4::DotProduct3(vNormal, vDirection) * -2.0f);
        vReflected.Normalise();
        TFLOAT fDot = TVector4::DotProduct3(vNormal, vReflected);
        TFLOAT fLeft = fLength - fDistance;
        TVector4 vBounce = vNormal * (fDot * fLeft);
        TVector4 vSlide = vReflected * fLeft - vBounce;
        vMove = vBounce * AStaticCVars::cvCollisionBump.m_fValue + vSlide * AStaticCVars::cvCollisionFriction.m_fValue;
    }
    a_rvMove.x = a_rvPosition.x - a_rcStart.x;
    a_rvMove.z = a_rvPosition.z - a_rcStart.z;
    if (bVertical == TTRUE)
        a_rvMove.y = a_rvPosition.y - a_rcStart.y;
    return TTRUE;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
