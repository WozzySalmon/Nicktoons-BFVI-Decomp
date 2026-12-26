// Unit 0x7F14ADCC-0x7F14B740: the check for a climb (OpenToshi has nothing
// like it).
#include <new>
#include "toshi/TMemory.h"
#include "game/ACollisionFunctor.h"
#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "game/APropClimbable.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/AAIClimb.h"
#include "game/APlayerEntity.h"
#include "toshi/TMathConstants.h"


// TTRUE for an entity's collision object (a static or a moving one).
static inline TBOOL IsEntityObject(const ACollisionObject *a_pObject)
{
    return a_pObject->m_iType == 1 || a_pObject->m_iType == 2;
}

// Skips the climbable props.
class AIgnoreClimbableFunctor : public ACollisionFunctor {
public:
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
};

AAIClimb::AAIClimb()
{
    m_pOwner = TNULL;
    m_vGoal = TVector4::VEC_ZERO;
    m_iUnused30 = 0;
    m_fUnused34 = -1.0f;
}

AAIClimb::~AAIClimb()
{
}

TBOOL AAIClimb::SetRequestedGoal(const TVector4 &a_rcGoal)
{
    if (m_vRequestedGoal.IsEqual(a_rcGoal))
        return TTRUE;
    m_vRequestedGoal = a_rcGoal;
    return TFALSE;
}

TBOOL AAIClimb::CanClimb(ABaseEntity *a_pOwner, const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TFLOAT a_fUnused34,
                                TUINT a_uiFlags, APathfindingComponent::Obstruction *a_pObstruction)
{
    m_pOwner = a_pOwner;
    m_vRequestedGoal = a_rcGoal;
    m_vGoal = a_rcGoal;
    m_fUnused34 = a_fUnused34;
    if (!SnapToWall(a_pOwner, m_vGoal, 0.5f)) {
        Reset();
        return TFALSE;
    }

    ACollisionManager2 *pWorld = ACollisionManager2::GetSingleton();
    const TVector4 &rcHalfSize = m_pOwner->GetCollisionObject()->GetHalfSize();
    TVector4 vStart = a_rcStart;
    TVector4 vGoal = a_rcGoal;
    TVector4 vNormal = TVector4::VEC_ZERO;
    vStart.y -= rcHalfSize.y;
    vGoal.y -= rcHalfSize.y;
    TVector4 vDirection = vGoal - vStart;
    TFLOAT fDistance = vDirection.Magnitude();
    vDirection.Divide(fDistance);

    TINT iFlags = 2;
    if (a_uiFlags & 2)
        iFlags = 10;

    AIgnoreClimbableFunctor oFunctor;
    TFLOAT fStep;
    ACollisionObject *pHit = pWorld->CollideSweptAABB(vStart, rcHalfSize, vDirection, fDistance, vNormal, 0.0f, fStep,
                                             m_pOwner->GetCollisionObject(), &oFunctor, iFlags,
                                             m_pOwner->GetPathfinding()->GetEntity()->GetCollisionMask(), 0x27);
    if (pHit != TNULL) {
        if (a_pObstruction != TNULL) {
            // Both cases do the same, as in the original (it still compares
            // the type).
            if (IsEntityObject(pHit)) {
                a_pObstruction->m_pObject = pHit;
                a_pObstruction->m_vNormal = vNormal;
            } else {
                a_pObstruction->m_pObject = pHit;
                a_pObstruction->m_vNormal = vNormal;
            }
        }
        return TFALSE;
    }
    return TTRUE;
}

TBOOL AAIClimb::GetVelocity(TVector4 &a_rvVelocity, TFLOAT a_fDeltaTime)
{
    TVector4 vToGoal = m_vGoal - m_pOwner->GetPosition();
    vToGoal.w = 1.0f;
    if (vToGoal.Magnitude() <= g_fEpsilon)
        return TTRUE;
    a_rvVelocity = vToGoal;
    a_rvVelocity.Normalise();
    a_rvVelocity.Multiply(m_pOwner->GetPathfinding()->GetMotor()->m_fSpeed);
    return TFALSE;
}

TBOOL AAIClimb::GetNextPosition(TFLOAT a_fDeltaTime, const TVector4 &a_rcVelocity, TVector4 &a_rvPosition)
{
    if (TVector4::VEC_ZERO.IsEqual(a_rcVelocity))
        return TFALSE;

    TVector4 vMove = a_rcVelocity * a_fDeltaTime;
    a_rvPosition = vMove + m_pOwner->GetPosition();
    return TTRUE;
}

void AAIClimb::Reset()
{
    m_iUnused30 = 0;
    m_vGoal = TVector4::VEC_ZERO;
    m_fUnused34 = -1.0f;
}

TBOOL AAIClimb::SnapToWall(ABaseEntity *a_pOwner, TVector4 &a_rvGoal, TFLOAT a_fDistance)
{
    APlayerEntity *pOwner = (APlayerEntity *)a_pOwner;
    if ((pOwner->GetFlags() & AEntityFlags::FLAG_Player) && pOwner->m_pClimbable) {
        // Back from the goal, against the wall.
        TVector4 vDirection = pOwner->m_vClimbNormal;
        TVector4 vStart = a_rvGoal;
        vStart += vDirection * a_fDistance * 0.5f;
        vDirection.Negate3();
        ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(vStart, vDirection, a_fDistance,
                                                                       pOwner->GetCollisionObject(), TNULL, 0, 2, 0x27);
        if (pHit != TNULL && IsClimbable(pHit->m_pOwner)) {
            a_rvGoal = vStart + vDirection * (a_fDistance + pOwner->GetCollisionObject()->GetHalfSize().x);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL IsClimbable(TObject *a_pObject)
{
    TBOOL bClimbable = TFALSE;
    if (a_pObject != TNULL && a_pObject->IsA(&APropClimbable::ms_oClass))
        bClimbable = TTRUE;
    return bClimbable;
}

TBOOL AIgnoreClimbableFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    if (a_pObject != TNULL && a_pObject->m_pOwner->IsA(&APropClimbable::ms_oClass))
        return TTRUE;
    return TFALSE;
}

TFLOAT AAIClimb::UnkStripped()
{
    return -1.0f;
}
