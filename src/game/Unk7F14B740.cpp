// Unit 0x7F14B740-0x7F14D294: AAIJumpTrajectory, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAIJumpTrajectory.h"
#include "game/ABaseEntity.h"
#include "game/AConsoleVar.h"
#include "game/TUnk7F07B414.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F082750.h"
#include "toshi/TMath.h"

// sqrtf.
TFLOAT Unk7F1E897C(TFLOAT a_fValue) __asm__("fn_7F1E897C");

// Is the object an APropClimbable (game/Unk7F14ADCC.cpp)?
TBOOL Unk7F14B670(TObject *a_pObject) __asm__("fn_7F14B670");

extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");
extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");

static AConsoleVar s_cvShowTrajectory("ai_jump_trajectory", false);

// The hit lists of the jump tests.
static TUnk7F07B414 *s_pHitsPool = TNULL;

// An entity's path finding component (a helper in OpenToshi's file too).
static inline APathfindingComponent *GetPathfinding(ABaseEntity *a_pEntity)
{
    return a_pEntity->Unk7F0C2928();
}

AAIJumpTrajectory::AAIJumpTrajectory()
{
    m_pOwner = TNULL;
    m_vCreateAcceleration = TVector4::VEC_ZERO;
    m_vCreateVelocity = TVector4::VEC_ZERO;
    m_vCreateStart = TVector4::VEC_ZERO;
    m_fCreateTotalTime = 0.0f;
    m_fTimeScale = 1.0f;
    m_bActive = TFALSE;
    m_bUnk50 = TFALSE;
    m_oTrajectory.Reset();
}

// Stand-ins for the functions the linker removed (TSTRIPPED): OpenToshi's
// second constructor and Create. Only their constants are left.
static TSTRIPPED TFLOAT AAIJumpTrajectory_StrippedConstructor(TFLOAT a_fUnk)
{
    if (a_fUnk == 0.0f)
        return 1.0f;
    return a_fUnk == -1.0f ? -1.0f : a_fUnk;
}

static TSTRIPPED TFLOAT AAIJumpTrajectory_StrippedCreate(TFLOAT a_fUnk)
{
    if (a_fUnk == 0.0f)
        return 1.0f;
    return a_fUnk * -2.0f;
}

AAIJumpTrajectory::~AAIJumpTrajectory()
{
}

void AAIJumpTrajectory::Init()
{
    s_pHitsPool = new TUnk7F07B414;
}

void AAIJumpTrajectory::Destroy()
{
    s_pHitsPool->Unk7F07B650();
    if (s_pHitsPool)
        delete s_pHitsPool;
    s_pHitsPool = TNULL;
}

TBOOL AAIJumpTrajectory::CheckSingleJump(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fGravity,
                                         TFLOAT a_fJumpSpeed, TFLOAT a_fDistance, TFLOAT a_fSpeed, TUINT a_uiFlags,
                                         APathfindingComponent::Obstruction *a_pObstruction, TUnk7F07B414 *a_pHits)
{
    // The top of the jump has to reach the higher end.
    TFLOAT fHighest = TMath::Max(a_rvStart.y, a_rvGoal.y);
    TFLOAT fJumpHeight = a_fJumpSpeed * a_fJumpSpeed * 0.5f / a_fGravity;
    if (fHighest - a_rvStart.y > fJumpHeight)
        return TFALSE;

    TFLOAT fFallTime = Unk7F1E897C(2.0f * (a_rvStart.y + fJumpHeight - a_rvGoal.y) / a_fGravity);
    TFLOAT fMoveTime = a_fDistance / a_fSpeed;
    TFLOAT fTotalTime = a_fJumpSpeed / a_fGravity + fFallTime;
    if (!(fMoveTime <= fTotalTime))
        return TFALSE;

    m_oTrajectory.m_fTotalTime = fTotalTime;
    TVector4 vDirection = a_rvGoal - a_rvStart;
    vDirection.NormaliseXZ();
    m_oTrajectory.m_vVelocity.y = -a_fJumpSpeed;

    switch (m_oTrajectory.m_eJumpType) {
    case JUMPTYPE_MoveThenStop:
        m_oTrajectory.m_vVelocity.x = vDirection.x * a_fSpeed;
        m_oTrajectory.m_vVelocity.z = vDirection.z * a_fSpeed;
        m_oTrajectory.m_fHorizontalTime = fMoveTime;
        break;
    case JUMPTYPE_JumpAndMove: {
        TFLOAT fSpeed = a_fDistance / m_oTrajectory.m_fTotalTime;
        m_oTrajectory.m_vVelocity.x = vDirection.x * fSpeed;
        m_oTrajectory.m_vVelocity.z = vDirection.z * fSpeed;
        m_oTrajectory.m_fHorizontalTime = -1.0f;
        break;
    }
    case JUMPTYPE_JumpThenMove:
        m_oTrajectory.m_vVelocity.x = 0.0f;
        m_oTrajectory.m_vVelocity.z = 0.0f;
        m_oTrajectory.m_vHorizontalVelocity = vDirection * a_fSpeed;
        m_oTrajectory.m_fHorizontalTime = m_oTrajectory.m_fTotalTime - fMoveTime;
        break;
    }

    if (a_pObstruction != TNULL)
        m_bActive = CheckFullJumpCollision(a_uiFlags, a_pObstruction, a_pHits);
    else
        m_bActive = TTRUE;
    return m_bActive;
}

TBOOL AAIJumpTrajectory::CheckDoubleJump(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fGravity,
                                         TFLOAT a_fJumpSpeed, TFLOAT a_fDistance, TFLOAT a_fSpeed, TUINT a_uiFlags,
                                         APathfindingComponent::Obstruction *a_pObstruction, TUnk7F07B414 *a_pHits)
{
    if (!GetPathfinding(m_pOwner)->IsFlagged(APathfindingComponent::FLAG_DoubleJump))
        return TFALSE;

    // The first jump has to reach the middle.
    TVector4 vMiddle = a_rvGoal - a_rvStart;
    vMiddle *= 0.5f;
    vMiddle += a_rvStart;
    TFLOAT fJumpHeight = a_fJumpSpeed * a_fJumpSpeed * 0.5f / a_fGravity;
    if (vMiddle.y - a_rvStart.y > fJumpHeight)
        return TFALSE;

    TFLOAT fMoveTime = a_fDistance * 0.5f / a_fSpeed;
    TFLOAT fJumpTime = a_fJumpSpeed / a_fGravity;
    if (!(fMoveTime <= fJumpTime + Unk7F1E897C(2.0f * (a_rvStart.y + fJumpHeight - vMiddle.y) / a_fGravity)))
        return TFALSE;

    m_oTrajectory.m_fSecondJumpSpeed = a_fJumpSpeed;
    m_oTrajectory.m_fSecondJumpTime = fJumpTime;
    m_oTrajectory.m_fTotalTime =
        m_oTrajectory.m_fSecondJumpTime +
        (fJumpTime + Unk7F1E897C(2.0f * (a_rvStart.y + fJumpHeight + fJumpHeight - a_rvGoal.y) / a_fGravity));

    TVector4 vDirection = a_rvGoal - a_rvStart;
    vDirection.NormaliseXZ();
    m_oTrajectory.m_vVelocity.y = -a_fJumpSpeed;

    switch (m_oTrajectory.m_eJumpType) {
    case JUMPTYPE_MoveThenStop:
        m_oTrajectory.m_vVelocity.x = vDirection.x * a_fSpeed;
        m_oTrajectory.m_vVelocity.z = vDirection.z * a_fSpeed;
        m_oTrajectory.m_fHorizontalTime = a_fDistance / a_fSpeed;
        break;
    case JUMPTYPE_JumpAndMove: {
        TFLOAT fSpeed = a_fDistance / m_oTrajectory.m_fTotalTime;
        m_oTrajectory.m_vVelocity.x = vDirection.x * fSpeed;
        m_oTrajectory.m_vVelocity.z = vDirection.z * fSpeed;
        break;
    }
    case JUMPTYPE_JumpThenMove:
        m_oTrajectory.m_vVelocity.x = 0.0f;
        m_oTrajectory.m_vVelocity.z = 0.0f;
        m_oTrajectory.m_vHorizontalVelocity = vDirection * a_fSpeed;
        m_oTrajectory.m_fHorizontalTime = m_oTrajectory.m_fTotalTime - a_fDistance / a_fSpeed;
        break;
    }

    if (a_pObstruction != TNULL)
        m_bActive = CheckFullJumpCollision(a_uiFlags, a_pObstruction, a_pHits);
    else
        m_bActive = TTRUE;
    return m_bActive;
}

TBOOL AAIJumpTrajectory::CheckValidJump(ABaseEntity *a_pOwner, TVector4 a_vStart, TVector4 a_vGoal, TUINT a_uiFlags,
                                        APathfindingComponent::Obstruction *a_pObstruction, TINT a_eJumpType,
                                        TBOOL a_bCheckGoal, TBOOL a_bForce)
{
    m_pOwner = a_pOwner;
    m_oTrajectory.m_eJumpType = JUMPTYPE_None;

    if (!a_bForce && TVector4::DistanceSqXZ(a_vGoal, a_vStart) <= 0.02f)
        return TFALSE;

    // The start has to be on the ground.
    TUnk7F0BE9A4 *pMotor = GetPathfinding(m_pOwner)->GetMotor();
    if (!m_pOwner->GetPosition().IsEqual(a_vStart) || !pMotor->Unk7F0BF3E0(g_fOnGroundTime)) {
        if (!IsValidPosition(a_vStart, m_pOwner->m_fUnk68 * 1.1917535f))
            return TFALSE;
    }

    if (a_bCheckGoal == TTRUE && !IsValidPosition(a_vGoal, -1.0f))
        return TFALSE;

    TFLOAT fSpeed = pMotor->m_fUnk40;
    TFLOAT fJumpSpeed = GetPathfinding(m_pOwner)->m_fUnk28;
    TFLOAT fGravity = TMath::Abs(pMotor->Unk7F0C1214());

    m_oTrajectory.m_vAcceleration.x = 0.0f;
    m_oTrajectory.m_vAcceleration.y = pMotor->Unk7F0C1214() * 0.5f;
    m_oTrajectory.m_vAcceleration.z = 0.0f;
    m_oTrajectory.m_vStart = a_vStart;
    m_fTime = 0.0f;
    m_oTrajectory.m_fHorizontalTime = -1.0f;
    m_oTrajectory.m_fSecondJumpTime = -1.0f;

    if (a_pObstruction != TNULL)
        Unk7F14CD74(s_pHitsPool, a_pOwner, a_vStart, a_vGoal, a_uiFlags, fJumpSpeed * (fJumpSpeed * 0.5f) / fGravity);

    // The heights above the lower end.
    a_vStart.y = -a_vStart.y;
    a_vGoal.y = -a_vGoal.y;
    TFLOAT fLowest = a_vGoal.y;
    if (!(fLowest <= a_vStart.y))
        fLowest = a_vStart.y;
    a_vStart.y -= fLowest;
    a_vGoal.y -= fLowest;

    if (m_oTrajectory.m_eJumpType == JUMPTYPE_None) {
        if (a_eJumpType == JUMPTYPE_Auto)
            m_oTrajectory.m_eJumpType = !(a_vStart.y < a_vGoal.y) ? JUMPTYPE_JumpAndMove : JUMPTYPE_JumpThenMove;
        else
            m_oTrajectory.m_eJumpType = a_eJumpType;
    }

    TFLOAT fDistance = TVector4::DistanceXZ(a_vStart, a_vGoal);
    if (CheckSingleJump(a_vStart, a_vGoal, fGravity, fJumpSpeed, fDistance, fSpeed, a_uiFlags, a_pObstruction, s_pHitsPool) ||
        CheckDoubleJump(a_vStart, a_vGoal, fGravity, fJumpSpeed, fDistance, fSpeed, a_uiFlags, a_pObstruction, s_pHitsPool)) {
        if (a_pObstruction != TNULL)
            Unk7F14D1D8(a_pObstruction->m_pObject == TNULL);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AAIJumpTrajectory::Update(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime * m_fTimeScale;

    // The second jump starts from where the first one is.
    if (m_oTrajectory.m_fSecondJumpTime != -1.0f && !(m_fTime < m_oTrajectory.m_fSecondJumpTime)) {
        GetPosition(m_oTrajectory.m_vStart, m_oTrajectory.m_fSecondJumpTime - m_fTime);
        m_oTrajectory.m_vVelocity =
            m_oTrajectory.m_vVelocity + m_oTrajectory.m_vAcceleration * 2.0f * m_oTrajectory.m_fSecondJumpTime;
        m_oTrajectory.m_vVelocity.y -= m_oTrajectory.m_fSecondJumpSpeed;
        m_fTime -= m_oTrajectory.m_fSecondJumpTime;
        m_oTrajectory.m_fTotalTime -= m_oTrajectory.m_fSecondJumpTime;
        if (m_oTrajectory.m_fHorizontalTime != -1.0f)
            m_oTrajectory.m_fHorizontalTime -= m_oTrajectory.m_fSecondJumpTime;
        m_oTrajectory.m_fSecondJumpTime = -1.0f;
        m_oTrajectory.m_fSecondJumpSpeed = 0.0f;
    }

    // The horizontal move stops or starts.
    if (m_oTrajectory.m_fHorizontalTime != -1.0f && !(m_fTime < m_oTrajectory.m_fHorizontalTime)) {
        GetPosition(m_oTrajectory.m_vStart, m_oTrajectory.m_fHorizontalTime - m_fTime);
        m_oTrajectory.m_vVelocity =
            m_oTrajectory.m_vVelocity + m_oTrajectory.m_vAcceleration * 2.0f * m_oTrajectory.m_fHorizontalTime;
        if (m_oTrajectory.m_eJumpType == JUMPTYPE_MoveThenStop) {
            m_oTrajectory.m_vVelocity.x = 0.0f;
            m_oTrajectory.m_vVelocity.z = 0.0f;
        } else if (m_oTrajectory.m_eJumpType == JUMPTYPE_JumpThenMove) {
            m_oTrajectory.m_vVelocity.x = m_oTrajectory.m_vHorizontalVelocity.x;
            m_oTrajectory.m_vVelocity.z = m_oTrajectory.m_vHorizontalVelocity.z;
        }
        m_fTime -= m_oTrajectory.m_fHorizontalTime;
        m_oTrajectory.m_fTotalTime -= m_oTrajectory.m_fHorizontalTime;
        if (m_oTrajectory.m_fSecondJumpTime != -1.0f)
            m_oTrajectory.m_fSecondJumpTime -= m_oTrajectory.m_fHorizontalTime;
        m_oTrajectory.m_fHorizontalTime = -1.0f;
    }

    return m_fTime <= m_oTrajectory.m_fTotalTime;
}

void AAIJumpTrajectory::GetPosition(TVector4 &a_rvPosition, TFLOAT a_fTime)
{
    TFLOAT fTime = m_fTime + a_fTime;
    if (!(fTime <= m_oTrajectory.m_fTotalTime))
        fTime = m_oTrajectory.m_fTotalTime;
    a_rvPosition = m_oTrajectory.m_vAcceleration * (fTime * fTime) + m_oTrajectory.m_vVelocity * fTime + m_oTrajectory.m_vStart;
}

void AAIJumpTrajectory::GetVelocity(TVector4 &a_rvVelocity)
{
    a_rvVelocity = m_oTrajectory.m_vAcceleration * (m_fTime * 2.0f) + m_oTrajectory.m_vVelocity;
}

TBOOL AAIJumpTrajectory::IsValidPosition(TVector4 &a_rvPosition, TFLOAT a_fHeight)
{
    if (a_fHeight == -1.0f)
        a_fHeight = 1.0f;

    TFLOAT fDistance = a_fHeight;
    a_rvPosition.y -= a_fHeight * 0.5f;
    TUnk7F082750 *pHit = TUnk7F07DB04::GetSingleton()->Unk7F07D228(a_rvPosition, TVector4::VEC_POSY, fDistance,
                                                                   m_pOwner->Unk7F0EE788(), TNULL, 0, -0xB1, 4);
    if (TUnk7F0BE9A4::Unk7F0C1964(pHit, TVector4::VEC_ZERO)) {
        a_rvPosition.y += fDistance;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AAIJumpTrajectory::CheckJumpCollision(TFLOAT a_fTime)
{
    TVector4 vPosition;
    GetPosition(vPosition, a_fTime);
    vPosition.y -= m_pOwner->Unk7F0EE788()->GetHalfSize().y;

    TUnk7F082750 *pHit = TUnk7F07DB04::GetSingleton()->Unk7F07C0D8(
        vPosition, m_pOwner->Unk7F0EE788()->GetHalfSize(), m_pOwner->Unk7F0EE788(), TNULL, 2, m_pOwner->GetCollisionMask(), 0x27);
    if (pHit != TNULL && (!m_bUnk50 || !Unk7F14B670(pHit->m_pOwner))) {
        m_bActive = TFALSE;
        return m_fTime > m_oTrajectory.m_fTotalTime * 0.98f;
    }
    return TFALSE;
}

TBOOL AAIJumpTrajectory::CheckFullJumpCollision(TUINT a_uiFlags, APathfindingComponent::Obstruction *a_pObstruction,
                                                TUnk7F07B414 *a_pHits)
{
    // The jump is played through and restored afterwards.
    Trajectory oSaved = m_oTrajectory;
    const TVector4 &rcHalfSize = m_pOwner->GetHalfSize();
    // Not used.
    TVector4 vStart = m_oTrajectory.m_vStart;
    TVector4 vPrevious;
    GetPosition(vPrevious, 0.0f);
    vPrevious.y -= rcHalfSize.y;

    TVector4 vPosition;
    TVector4 vDirection;
    TVector4 vNormal;
    TFLOAT fStep = 0.1f;
    if (!(m_fTime > m_oTrajectory.m_fTotalTime)) {
        do {
            Update(fStep);
            GetPosition(vPosition, 0.0f);
            vPosition.y -= rcHalfSize.y;
            vDirection = vPosition - vPrevious;
            TFLOAT fDistance = vDirection.Magnitude();
            TFLOAT fLength = fDistance;
            if (fLength <= g_fEpsilon)
                break;

            vDirection /= fLength;
            TFLOAT fUnk;
            TUnk7F082750 *pHit = fn_7F07BB60(vPrevious, rcHalfSize, vDirection, fDistance, a_pHits, TNULL, vNormal, 0.0f,
                                             a_uiFlags, fUnk);

            // Only landing at the end of the jump on standable ground is fine.
            if (pHit != TNULL && (m_fTime < m_oTrajectory.m_fTotalTime * 0.98f || fDistance <= fLength * 0.5f ||
                                  !TUnk7F0BE9A4::Unk7F0C1964(pHit, TVector4::VEC_ZERO))) {
                a_pObstruction->m_pObject = pHit;
                a_pObstruction->m_vNormal = vNormal;
                return TFALSE;
            }

            vPrevious = vPosition;
        } while (m_fTime <= m_oTrajectory.m_fTotalTime);
    }

    m_oTrajectory = oSaved;
    m_fTime = 0.0f;
    return TTRUE;
}

// Tests one of a_uiFlags's bits.
static inline TBOOL IsFlagSet(TUINT a_uiFlags, TUINT a_uiFlag)
{
    return (a_uiFlags & a_uiFlag) != 0;
}

void AAIJumpTrajectory::Unk7F14CD74(TUnk7F07B414 *a_pHits, ABaseEntity *a_pOwner, const TVector4 &a_rvStart,
                                    const TVector4 &a_rvGoal, TUINT a_uiFlags, TFLOAT a_fHeight)
{
    TVector4 vExtents;
    TVector4 vCentre;
    {
        // The corners of the box around the jump (y points down).
        TVector4 vHalfSize = a_pOwner->GetHalfSize();
        TVector4 vMin = TVector4::VEC_ZERO;
        vMin.x = TMath::Min(a_rvStart.x, a_rvGoal.x) - vHalfSize.x;
        vMin.y = TMath::Max(a_rvStart.y, a_rvGoal.y);
        vMin.z = TMath::Min(a_rvStart.z, a_rvGoal.z) - vHalfSize.z;
        TVector4 vMax = TVector4::VEC_ZERO;
        vMax.x = TMath::Max(a_rvStart.x, a_rvGoal.x) + vHalfSize.x;
        vMax.y = TMath::Min(a_rvStart.y - 2.0f * a_fHeight, a_rvGoal.y) - 2.0f * vHalfSize.y;
        vMax.z = TMath::Max(a_rvStart.z, a_rvGoal.z) + vHalfSize.z;

        vExtents = vCentre = vMax - vMin;
        vExtents.Multiply(0.5f);
        vExtents.y = TMath::Abs(vExtents.y);
        TFLOAT fLength = vCentre.NormaliseMag();
        vCentre = vMin + vCentre * (fLength * 0.5f);
    }

    TINT iFlags = 0;
    a_pHits->Unk7F07B5E0();
    if (IsFlagSet(a_uiFlags, 2))
        iFlags = 8;
    if (IsFlagSet(a_uiFlags, 0x20))
        iFlags |= 0x28;
    if (IsFlagSet(a_uiFlags, 4))
        iFlags |= 1;
    if (IsFlagSet(a_uiFlags, 8))
        iFlags |= 2;

    TUnk7F07DB04BoxQuery oQuery;
    oQuery.m_pUnk40 = TNULL;
    oQuery.m_iUnk00 = 2;
    oQuery.m_vCentre = vCentre;
    oQuery.m_vExtents = vExtents;
    oQuery.m_iMask = GetPathfinding(a_pOwner)->GetEntity()->GetCollisionMask();
    oQuery.m_iFlags = iFlags;
    oQuery.m_pIgnored = a_pOwner->Unk7F0EE788();
    oQuery.m_iMask |= 4;
    TUnk7F07DB04::GetSingleton()->Unk7F07DB28(a_pHits, &oQuery, 1);
}

void AAIJumpTrajectory::Unk7F14D1D8(TBOOL a_bClear)
{
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AAIJumpTrajectory_StrippedConstant()
{
    return -1.0f;
}
