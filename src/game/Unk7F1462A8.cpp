// Unit 0x7F1462A8-0x7F1476D4: AAINavigator, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAINavigator.h"
#include "game/AAINode.h"
#include "game/AAIPath.h"
#include "game/AAIPathFinder.h"
#include "game/AAISteer.h"
#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "game/AStaticCVars.h"
#include "game/TUnk7F07DB04.h"
#include "game/TUnk7F0CFlags.h"
#include "toshi/TMath.h"

// The game's time (0x18 bytes in all).
struct TUnk800AD5A0 {
    TFLOAT m_fTime; // 0x0
    TUINT8 m_aUnk04[0x14];
};

extern TUnk800AD5A0 lbl_800AD5A0;

// The smallest goal radius of a jump and a climb (squared).
static TFLOAT s_fMinRadius = 0.1f * 0.1f;
// How far the entity must move in a frame to reset the stuck time (squared).
static TFLOAT s_fStuckDistanceSq = 0.0001f;

// Read from .sdata2: how long ago the motor may have left the ground to
// build a path, and the local search's range (squared).
extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");
extern const TFLOAT g_fLocalRangeSq __asm__("lbl_80136C3C");

// An entity's path finding component (a helper in OpenToshi's file too).
static inline APathfindingComponent *GetPathfinding(ABaseEntity *a_pEntity)
{
    return a_pEntity->Unk7F0C2928();
}

AAINavigator::AAINavigator(void *a_pEntity) : TUnk7F0C4B38(a_pEntity)
{
    m_eState = STATE_None;
    m_pCurrentWaypoint = TNULL;
    m_pCurrentLink = TNULL;
    m_eResult = RESULT_None;
    m_pPathFinder = TNULL;
    m_pMotor = TNULL;
    m_fUnk8C = 0.0f;
    m_fSteerEndTime = 0.0f;
    m_uiFlags = 0;
    m_vLastPosition = TVector4::VEC_ZERO;
    m_fStuckTime = 0.0f;
    m_iCurrentPath = 0;
    m_apPaths[0] = new AAIPath(a_pEntity);
    m_apPaths[1] = new AAIPath(a_pEntity);
    m_abPathInvalid[0] = TTRUE;
    m_abPathInvalid[1] = TTRUE;
}

AAINavigator::~AAINavigator()
{
    if (m_apPaths[0])
        delete m_apPaths[0];
    if (m_apPaths[1])
        delete m_apPaths[1];
}

void AAINavigator::OnReachedGoal()
{
    if (m_pCurrentWaypoint == CurrentPath()->m_oPath.Back()) {
        m_eResult = RESULT_Reached;
        m_eState = STATE_Finished;
        m_pMotor->StopImmediate();
        m_pCurrentWaypoint = TNULL;
        m_uiFlags &= ~1;
        m_pCurrentLink = TNULL;
        m_abPathInvalid[m_iCurrentPath] = TTRUE;
        return;
    }

    SetGoalWaypoint(static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pNext), CurrentPath(), TNULL);
    if ((m_uiFlags & 1) && !(AAIWaypointIsFlagSet(m_pCurrentWaypoint, AAIWaypoint::FLAG_Steer)))
        m_uiFlags &= ~1;
}

TBOOL AAINavigator::AttemptSteer(TFLOAT a_fDeltaTime)
{
    if ((m_uiFlags & 1) == 0) {
        TFLOAT fNow = lbl_800AD5A0.m_fTime;
        APathfindingComponent *pPathfinding = GetPathfinding(GetEntity());
        m_fSteerEndTime = fNow + 1.2f;
        m_uiFlags |= 1;
        m_SteerGoal = m_CurrentGoal;
        GetPathfinding(GetEntity())->GetSteer()->Unk7F0C4B90();
    } else if (!(m_fSteerEndTime >= lbl_800AD5A0.m_fTime)) {
        m_uiFlags &= ~1;
        m_fSteerEndTime = 0.0f;
        return TFALSE;
    }

    AAIWaypoint *pWaypoint = GetPathfinding(GetEntity())->GetSteer()->AttemptSteer(a_fDeltaTime, m_SteerGoal);
    if (AStaticCVars::cvShowSteering.GetBool())
        GetPathfinding(GetEntity())->GetSteer()->RenderConstraints();

    if (pWaypoint != TNULL) {
        CurrentPath()->m_oPath.InsertBefore(CurrentPath()->m_oPath.Unk7F1BD934(m_pCurrentWaypoint), pWaypoint);
        // Not used.
        TVector4 vFacing = m_pCurrentWaypoint->m_vPosition - pWaypoint->m_vPosition;
        vFacing.NormaliseXZ();
        SetGoalWaypoint(pWaypoint, CurrentPath(), TNULL);
        return TTRUE;
    }
    return TFALSE;
}

void AAINavigator::CheckProgress()
{
    ABaseEntity *pEntity = GetEntity();
    const TVector4 &rvPosition = pEntity->GetPosition();

    switch (m_CurrentGoal.m_eMoveType) {
    case 0: {
        const TVector4 &rvGoal = m_CurrentGoal.GetGoal();
        TFLOAT fX = rvPosition.x - rvGoal.x;
        TFLOAT fZ = rvPosition.z - rvGoal.z;
        if (!(fX * fX + fZ * fZ > m_CurrentGoal.m_fRadius))
            OnReachedGoal();
        break;
    }
    case 1:
    case 3:
        if (!(TVector4::DistanceSq(m_CurrentGoal.GetGoal(), GetEntity()->GetPosition()) >
              TMath::Max(s_fMinRadius, m_CurrentGoal.m_fRadius)))
            OnReachedGoal();
        break;
    case 2: {
        TFLOAT fDistanceSq = TVector4::DistanceSq(m_CurrentGoal.GetGoal(), rvPosition);
        if (fDistanceSq <= m_CurrentGoal.m_fRadius || !(fDistanceSq > 0.3f))
            OnReachedGoal();
        break;
    }
    }
}

void AAINavigator::Unk7F0C4B8C(TFLOAT a_fDeltaTime)
{
    if (m_eState == STATE_Moving) {
        if (AStaticCVars::cvShowWaypoints.GetBool())
            Unk7F146AAC();
        if (AStaticCVars::cvShowGoal.GetBool())
            Unk7F146AB0();
        CheckProgress();
        if (m_eState != STATE_Moving)
            return;

        TINT eMoveResult = m_pMotor->MoveToGoal(m_CurrentGoal, a_fDeltaTime, m_CurrentGoal.m_eMoveType);

        // Stuck in place: give up.
        m_fStuckTime += a_fDeltaTime;
        if (!(TVector4::DistanceSq(GetEntity()->GetPosition(), m_vLastPosition) <= s_fStuckDistanceSq))
            m_fStuckTime = 0.0f;
        if (!(m_fStuckTime < 1.5f)) {
            m_eResult = RESULT_Failed;
            m_eState = STATE_Finished;
            m_pMotor->StopImmediate();
            m_fStuckTime = 0.0f;
            m_abPathInvalid[m_iCurrentPath] = TTRUE;
            return;
        }

        switch (eMoveResult) {
        case 2:
            if (m_CurrentGoal.m_eMoveType != 1 && AttemptSteer(a_fDeltaTime))
                break;
            // The link of the network can't be used for a while.
            if (m_pCurrentLink != TNULL)
                m_pCurrentLink->SetStale(4.0f);
            m_eState = STATE_Finished;
            m_eResult = RESULT_Failed;
            m_pMotor->StopImmediate();
            m_abPathInvalid[m_iCurrentPath] = TTRUE;
            break;
        case 0:
        case 1:
            if (m_pCurrentLink != TNULL)
                m_pCurrentLink->SetStale(4.0f);
            m_eResult = RESULT_Failed;
            m_eState = STATE_Finished;
            m_pMotor->StopImmediate();
            m_abPathInvalid[m_iCurrentPath] = TTRUE;
            break;
        case 3:
            break;
        }
    }
    m_vLastPosition = GetEntity()->GetPosition();
}

void AAINavigator::Unk7F146AAC() {}
void AAINavigator::Unk7F146AB0() {}
void AAINavigator::Unk7F146AB4(const TVector4 &a_rvGoal, TINT a_iUnk) {}

void AAINavigator::ClearGoal(TBOOL a_bStopMotor)
{
    m_CurrentGoal.Reset();
    m_eState = STATE_None;
    m_pCurrentWaypoint = TNULL;
    m_pCurrentLink = TNULL;
    m_eResult = RESULT_None;
    m_uiFlags &= ~1;
    m_fSteerEndTime = 0.0f;
    m_fStuckTime = 0.0f;
    SetCurrentPathInvalid(TTRUE);
    if (a_bStopMotor)
        m_pMotor->StopImmediate();
}

TBOOL AAINavigator::BuildPathCheckGround(BuildPathState &a_rState, const TVector4 &a_rvGoal, TINT a_eGroundGoal)
{
    if (!GetPathfinding(GetEntity())->GetMotor()->Unk7F0BF3E0(g_fOnGroundTime)) {
        Unk7F146AB4(a_rvGoal, 0);
        return TFALSE;
    }

    a_rState.m_vGoal = a_rvGoal;

    if (a_eGroundGoal == GROUNDGOAL_Ground) {
        // The ground under the goal.
        TFLOAT fDistance = 3.5f;
        TVector4 vRayStart = a_rvGoal;
        vRayStart.y -= 0.5f;
        TUnk7F082750 *pGround = TUnk7F07DB04::GetSingleton()->Unk7F07D228(vRayStart, TVector4::VEC_POSY, fDistance,
                                                                         GetEntity()->Unk7F0EE788(), TNULL, 0, -0xB1, 0x27);
        if (pGround == TNULL) {
            Unk7F146AB4(a_rvGoal, 2);
            return TFALSE;
        }
        a_rState.m_vGoal = vRayStart + TVector4::VEC_POSY * fDistance;
    }

    return TTRUE;
}

TBOOL AAINavigator::BuildPathLocal(BuildPathState &a_rState, TFLOAT a_fRadius, const TVector4 *a_pFacing, TINT a_eDoubleBuffer)
{
    if (a_eDoubleBuffer == DOUBLEBUFFER_Current)
        ClearGoal(TFALSE);

    AAIPath *pPath = a_eDoubleBuffer != DOUBLEBUFFER_Current ? m_apPaths[m_iCurrentPath == 0] : CurrentPath();
    TBOOL *pPathInvalid = a_eDoubleBuffer != DOUBLEBUFFER_Current ? &m_abPathInvalid[m_iCurrentPath == 0] : &m_abPathInvalid[m_iCurrentPath];
    *pPathInvalid = TTRUE;

    if (!(TVector4::DistanceSq(a_rState.m_vGoal, a_rState.m_vStart) > g_fLocalRangeSq)) {
        TINT eResult = m_pPathFinder->PathFindLocal(a_rState.m_vStart, a_rState.m_vGoal, pPath, a_fRadius);
        if (eResult == 1) {
            *pPathInvalid = TFALSE;
            if (a_eDoubleBuffer == DOUBLEBUFFER_Current) {
                SetGoalWaypoint(CurrentPath()->m_oPath.Begin(), pPath, a_pFacing);
                m_eState = STATE_Moving;
                Unk7F146AB4(a_rState.m_vGoal, 4);
            }
            return TTRUE;
        }
        if (eResult == 2) {
            // Already there.
            if (a_eDoubleBuffer == DOUBLEBUFFER_Current) {
                m_pMotor->StopImmediate();
                m_eState = STATE_Finished;
                m_eResult = RESULT_Reached;
                if (a_pFacing != TNULL)
                    FaceDirection(*a_pFacing);
                Unk7F146AB4(a_rState.m_vGoal, 6);
            }
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AAINavigator::BuildPathNetwork(BuildPathState &a_rState, TFLOAT a_fRadius, const TVector4 *a_pFacing, TINT a_eDoubleBuffer)
{
    AAIPath *pPath = a_eDoubleBuffer != DOUBLEBUFFER_Current ? m_apPaths[m_iCurrentPath == 0] : CurrentPath();
    TBOOL *pPathInvalid = a_eDoubleBuffer != DOUBLEBUFFER_Current ? &m_abPathInvalid[m_iCurrentPath == 0] : &m_abPathInvalid[m_iCurrentPath];
    *pPathInvalid = TTRUE;

    if (GetPathfinding(GetEntity())->IsFlagged(APathfindingComponent::FLAG_Network)) {
        TINT eResult = m_pPathFinder->PathFindNetwork(a_rState.m_vStart, a_rState.m_vGoal, pPath, a_fRadius);
        if (eResult == 1) {
            *pPathInvalid = TFALSE;
            if (a_eDoubleBuffer == DOUBLEBUFFER_Current) {
                SetGoalWaypoint(pPath->m_oPath.Begin(), pPath, TNULL);
                m_eState = STATE_Moving;
                Unk7F146AB4(a_rState.m_vGoal, 5);
            }
            return TTRUE;
        }
    }

    Unk7F146AB4(a_rState.m_vGoal, 3);
    return TFALSE;
}

void AAINavigator::Unk7F0C4B90()
{
    m_pPathFinder = GetPathfinding(GetEntity())->GetPathFinder();
    m_pMotor = GetPathfinding(GetEntity())->GetMotor();
    m_apPaths[0]->Unk7F0C4B90();
    m_apPaths[1]->Unk7F0C4B90();
    ClearGoal(TTRUE);
}

TBOOL AAINavigator::FaceDirection(const TVector4 &a_rvFacing)
{
    if (m_eState == STATE_Moving)
        return TTRUE;
    m_pMotor->SetFacing(a_rvFacing);
    return TFALSE;
}

TBOOL AAINavigator::IsNearEndGoal(TFLOAT a_fDistance)
{
    if (m_eState == STATE_Moving) {
        TINT iSize = CurrentPath()->m_oPath.Size();
        if (iSize > 0)
            return TVector4::DistanceSq(CurrentPath()->m_oPath.Back()->m_vPosition, GetEntity()->GetPosition()) <=
                   a_fDistance * a_fDistance;
        return TFALSE;
    }
    return TTRUE;
}

TBOOL AAINavigator::GetEndGoal(TVector4 &a_rvOutGoal)
{
    if ((m_eState != STATE_Moving && m_eState != STATE_Finished) || CurrentPath()->m_oPath.IsEmpty())
        return TFALSE;
    a_rvOutGoal = CurrentPath()->m_oPath.Back()->m_vPosition;
    return TTRUE;
}

// The queue of the path build jobs (OpenToshi's ABuildPathJobQueue).
class TUnk7F156340 {
public:
    ABuildPathJob *AddNewJob(AAINavigator *a_pNavigator, const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius,
                    TBOOL a_bUnk, const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer) __asm__("fn_7F156340");
};

extern TUnk7F156340 *lbl_801350F0 __asm__("_9AJobQueue.ms_Instance");

ABuildPathJob *AAINavigator::BuildPath(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius, TBOOL a_bUnk,
                              const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer)
{
    return lbl_801350F0->AddNewJob(this, a_rvStart, a_rvGoal, a_fRadius, a_bUnk, a_pFacing, a_eGroundGoal, a_eDoubleBuffer);
}

void AAINavigator::SetGoalWaypoint(AAIWaypoint *a_pWaypoint, AAIPath *a_pPath, const TVector4 *a_pFacing)
{
    m_pCurrentLink = TNULL;
    m_pCurrentWaypoint = a_pWaypoint;

    if (a_pWaypoint != TNULL) {
        if (AStaticCVars::cvOptimisePath.GetBool() && (((TUnk7F0CFlags *)GetEntity()->m_pFlags)->m_uFlags & 0xE00) == 0x800) {
            TBOOL bOptimise = !(AAIWaypointIsFlagSet(a_pWaypoint, AAIWaypoint::FLAG_Unk1));

            if (bOptimise) {
                // Not across a jump link.
                if (a_pWaypoint->m_pNode != TNULL && a_pWaypoint->m_pNext != TNULL) {
                    AAIWaypoint *pNext = static_cast<AAIWaypoint *>(a_pWaypoint->m_pNext);
                    if (pNext->m_pNode != TNULL) {
                        AAILink *pLink = a_pWaypoint->m_pNode->GetLinkTo(pNext->m_pNode);
                        if (pLink != TNULL && pLink->m_uiMoveType == AAILink::MOVETYPE_Jump)
                            bOptimise = TFALSE;
                    }
                }

                if (bOptimise)
                    m_pCurrentWaypoint = a_pPath->OptimisePath(m_pCurrentWaypoint);
            }
        }

        m_CurrentGoal.m_vGoal = m_pCurrentWaypoint->m_vPosition;
        m_CurrentGoal.m_iUnk20 = 0;

        TBOOL bFromFlags = TTRUE;
        TBOOL bHasPrevious = TFALSE;

        if (m_pCurrentWaypoint->m_pNode != TNULL) {
            T2DList<AAIWaypoint>::Iterator oBegin = a_pPath->m_oPath.Begin();
            if (m_pCurrentWaypoint != oBegin && static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pPrev)->m_pNode != TNULL)
                bHasPrevious = TTRUE;
        }

        if (bHasPrevious) {
            AAILink *pLink =
                m_pCurrentWaypoint->m_pNode->GetLinkTo(static_cast<AAIWaypoint *>(m_pCurrentWaypoint->m_pPrev)->m_pNode);
            if (pLink != TNULL) {
                m_CurrentGoal.m_eMoveType = (TINT8)pLink->m_uiMoveType;
                m_pCurrentLink = pLink;
                bFromFlags = TFALSE;
            }
        }

        if (bFromFlags) {
            if (AAIWaypointIsFlagSet(m_pCurrentWaypoint, AAIWaypoint::FLAG_Jump))
                m_CurrentGoal.m_eMoveType = 1;
            else if (AAIWaypointIsFlagSet(m_pCurrentWaypoint, AAIWaypoint::FLAG_Fly))
                m_CurrentGoal.m_eMoveType = 2;
            else if (AAIWaypointIsFlagged(m_pCurrentWaypoint, AAIWaypoint::FLAG_Climb))
                m_CurrentGoal.m_eMoveType = 3;
            else
                m_CurrentGoal.m_eMoveType = 0;
        }

        if (m_CurrentGoal.m_eMoveType == 0 && !GetPathfinding(GetEntity())->IsFlagged(APathfindingComponent::FLAG_Walk))
            m_CurrentGoal.m_eMoveType = 2;

        m_CurrentGoal.m_fRadius = m_pCurrentWaypoint->m_fRadius;
        if (a_pFacing != TNULL)
            m_CurrentGoal.m_vFacing = *a_pFacing;
    } else {
        m_CurrentGoal.Reset();
    }
}

void AAINavigator::ActivateAuxPath()
{
    ClearGoal(TTRUE);

    // The other path becomes the current one.
    m_iCurrentPath = m_iCurrentPath == 0;
    m_abPathInvalid[m_iCurrentPath == 0] = TTRUE;

    SetGoalWaypoint(CurrentPath()->m_oPath.Begin(), CurrentPath(), TNULL);
    m_eState = STATE_Moving;
}

void AAINavigator::Unk7F147628()
{
    m_abPathInvalid[m_iCurrentPath] = TTRUE;
    m_abPathInvalid[m_iCurrentPath == 0] = TTRUE;
}

// The original's last constant, -1.0f, is read by no code: a constant of a
// function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT AAINavigator_StrippedConstant()
{
    return -1.0f;
}
