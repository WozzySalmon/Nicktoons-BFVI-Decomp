// Unit 0x7F148E00-0x7F14A068: AAISteer, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAISteer.h"
#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// The factors from half a side of an entity's box to its diagonal.
static TFLOAT s_fEntityDiagonal = 1.414f;
static TFLOAT s_fBlockerDiagonal = 1.414f;

// The weight kept by a suggestion that turns back on the last solution.
static TFLOAT s_fTurnBackWeight = 0.1f;

// An entity's path finding component (a helper in OpenToshi's file too).
static inline APathfindingComponent *GetPathfinding(ABaseEntity *a_pEntity)
{
    return a_pEntity->GetPathfinding();
}

AAISteer::AAISteer(ABaseEntity *a_pEntity)
    : AEntityComponent(a_pEntity), m_lSuggestions(&g_oGlobalAllocator, 4, 4), m_pBlocker(TNULL), m_pLastBlocker(TNULL),
      m_fLastSolution(-10000.0f)
{
}

AAISteer::~AAISteer()
{
}

AAIWaypoint *AAISteer::AttemptSteer(TFLOAT a_fDeltaTime, const AIMoveGoal_t &a_rcGoal)
{
    m_oSolver.Reset();
    m_lSuggestions.Clear();

    // The XZ direction to the goal is normalised and never used.
    TVector4 vDirection = a_rcGoal.GetGoal() - GetEntity()->GetPosition();
    TFLOAT fLength = vDirection.MagnitudeXZ();
    vDirection.x /= fLength;
    vDirection.z /= fLength;

    m_vToGoal = a_rcGoal.GetGoal() - GetEntity()->GetPosition();

    AGndMotorComponent *pMotor = GetPathfinding(GetEntity())->GetMotor();
    TFLOAT fDistance = TMath::Max(GetPathfinding(GetEntity())->GetEntity()->GetHalfSize().x,
                                  GetPathfinding(GetEntity())->GetEntity()->GetHalfSize().z) *
                       s_fEntityDiagonal;
    AAIMoveProbe *pProbe = GetPathfinding(GetEntity())->GetMoveProbe();
    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();

    m_uiBlockerSide = 0;
    m_pBlocker = TNULL;

    ACollisionObject *pObject = rObstruction.m_pObject;

    if (pObject != TNULL && (pObject->m_iType == 1 || pObject->m_iType == 2)) {
        ABaseEntity *pBlocker = (ABaseEntity *)pObject->m_pOwner;

        if (!IsSolveable(pBlocker, a_rcGoal)) {
            ResetComponent();
            return TNULL;
        }

        fDistance += TMath::Max(pBlocker->GetCollisionObject()->GetHalfSize().x, pBlocker->GetCollisionObject()->GetHalfSize().z) *
                     s_fBlockerDiagonal;

        TVector4 vToBlocker = pBlocker->GetPosition() - GetEntity()->GetPosition();
        {
            TVector4 vCross;
            vCross.CrossProduct(m_vToGoal, vToBlocker);

            if (vCross.y < 0.0f)
                m_uiBlockerSide |= AAIMoveSolver::SIDE_Right;
            else if (vCross.y > 0.0f)
                m_uiBlockerSide |= AAIMoveSolver::SIDE_Left;
        }

        m_pBlocker = pBlocker;
    }

    m_lMovingBlockers.Reset();
    AddMoveConstraints(fDistance);
    AdjustSuggestions();

    TFLOAT fSolution;

    if (m_oSolver.Solve(m_lSuggestions, fSolution)) {
        AIMoveGoal_t oGoal = a_rcGoal;
        oGoal.m_vGoal = GetEntity()->GetPosition() + AAIMoveSolver::YawToDirection(TINT(fSolution)) * fDistance;
        oGoal.m_fRadius = 0.0f;

        AAIWaypoint *pWaypoint = AAIWaypoint::GetFreeWaypoint();
        pWaypoint->m_vPosition = oGoal.GetGoal();
        pWaypoint->m_fRadius = 0.01f;
        pWaypoint->m_pNode = TNULL;
        pWaypoint->m_uiFlags = AAIWaypoint::FLAG_NoOptimise | AAIWaypoint::FLAG_Steer;

        m_pLastBlocker = m_pBlocker;
        m_fLastSolution = fSolution;
        return pWaypoint;
    }

    ResetComponent();
    return TNULL;
}

TBOOL AAISteer::IsSolveable(ABaseEntity *a_pBlocker, const AIMoveGoal_t &a_rcGoal)
{
    const TVector4 &rcPosition = a_pBlocker->GetPosition();
    const TVector4 &rcGoal = a_rcGoal.GetGoal();
    TFLOAT fX = rcGoal.x - rcPosition.x;
    TFLOAT fZ = rcGoal.z - rcPosition.z;
    TFLOAT fDistSq = fX * fX + fZ * fZ;

    // Solveable when the goal isn't inside both of us.
    const TVector4 &rcBlocker = a_pBlocker->GetCollisionObject()->GetHalfSize();
    const TVector4 &rcBBox = GetPathfinding(GetEntity())->GetEntity()->GetHalfSize();
    TFLOAT fMinDist = TMath::Max(rcBlocker.x, rcBlocker.z) * 1.414f;
    fMinDist += TMath::Max(rcBBox.x, rcBBox.z) * 1.414f;

    return fDistSq >= fMinDist * fMinDist;
}

void AAISteer::AdjustSuggestions()
{
    TBOOL bSameBlocker = TFALSE;

    if (m_pBlocker != TNULL)
        bSameBlocker = m_pBlocker == m_pLastBlocker;

    TFLOAT fSpeed = GetPathfinding(GetEntity())->GetMotor()->GetCurrentSpeed();

    for (TINT i = 0; i < m_lSuggestions.Size(); i++) {
        AAIMoveSolver::Constraint *pSuggestion = &m_lSuggestions[i];

        // Don't turn back on the last solution while the same entity blocks.
        if (bSameBlocker && AAIMoveSolver::YawDelta(pSuggestion->m_oArc.m_fCenter, m_fLastSolution) > 100.0f)
            pSuggestion->m_fWeight *= s_fTurnBackWeight;

        if (pSuggestion->m_fWeight > 0.0f) {
            TVector4 vDirection;
            vDirection = AAIMoveSolver::YawToDirection(pSuggestion->m_oArc.m_fCenter);

            // Don't follow what moves the same way.
            for (TINT j = 0; j < m_lMovingBlockers.Size(); j++) {
                TFLOAT fBlockerSpeed = GetPathfinding(m_lMovingBlockers[j])->GetMotor()->GetCurrentSpeed();

                if (fBlockerSpeed > 0.0f) {
                    TFLOAT fDot = TVector4::DotProduct3(GetPathfinding(m_lMovingBlockers[j])->GetMotor()->GetDesiredFacing(),
                                                        vDirection);

                    if (fDot > 0.85f) {
                        if (TMath::Abs(fBlockerSpeed - fSpeed) < 0.2f)
                            pSuggestion->m_fWeight *= 0.1f;
                        else
                            pSuggestion->m_fWeight *= 0.2f;
                    } else if (fDot > 0.0f) {
                        pSuggestion->m_fWeight *= 0.5f;
                    }
                }
            }
        }
    }
}

TBOOL AAISteer::ProbeYaw(TFLOAT a_fYaw, TFLOAT a_fSpan, const TVector4 &a_rcPosition, TFLOAT a_fDistance, TFLOAT a_fWeight)
{
    TVector4 vGoal = a_rcPosition + AAIMoveSolver::YawToDirection(a_fYaw) * a_fDistance;

    switch (GetPathfinding(GetEntity())->GetMoveProbe()->CheckGroundMove(a_rcPosition, vGoal, 0)) {
    case AAIMoveProbe::PROBERESULT_PushableObject:
    case AAIMoveProbe::PROBERESULT_Object:
        AddNPCConstraint(a_fYaw, a_fSpan, a_fDistance);
        break;
    case 0:
    case AAIMoveProbe::PROBERESULT_Wall:
    case AAIMoveProbe::PROBERESULT_NoGround:
        AddWorldConstraint(a_fYaw, a_fSpan, a_fDistance);
        break;
    // Listing the clear result with the default shapes the case tree.
    case AAIMoveProbe::PROBERESULT_Clear:
    default:
        AAIMoveSolver::Constraint oSuggestion(a_fWeight, AAIMoveSolver::CONSTRAINTTYPE_Suggestion, a_fYaw, a_fSpan, 0,
                                              a_fDistance);
        m_lSuggestions.PushBack(oSuggestion);
        return TTRUE;
    }

    return TFALSE;
}

void AAISteer::AddMoveConstraints(TFLOAT a_fDistance)
{
    TVector4 vFacing = GetPathfinding(GetEntity())->GetMotor()->GetDesiredFacing();
    // DEADLOCAL: 16 bytes of the original's frame that no instruction touches
    // (Nicktoons Unite!'s version has them too). The type and name are guesses.
    TVector4 vUnused;

    if (vFacing.MagnitudeSqXZ() > 0.0f) {
        AAIMoveProbe *pProbe = GetPathfinding(GetEntity())->GetMoveProbe();
        const TVector4 &rcPosition = GetEntity()->GetPosition();

        // The original sets this up at run time (a guard and an int-to-float
        // conversion of 30), so its initialiser is not a constant.
        TINT iProbesPerSide = 6;
        static TFLOAT cfObstructionArc = 180 / iProbesPerSide;

        TINT iYaw = AAIMoveSolver::DirectionToYaw(vFacing);
        TFLOAT fYaw = iYaw;
        TFLOAT fProbed = 0.0f;
        TBOOL bFound = TFALSE;
        TFLOAT fWeight = (m_uiBlockerSide & AAIMoveSolver::SIDE_Left) ? 1.0f : 0.5f;

        // Probe to one side until a free direction is found...
        while (fProbed < 180.0f && !bFound) {
            bFound = ProbeYaw(fYaw, cfObstructionArc, rcPosition, a_fDistance, fWeight);
            fYaw -= 30.0f;
            fProbed += 30.0f;

            if (fYaw < 0.0f)
                fYaw += 360.0f;
        }

        // ... and to the other one.
        fWeight = (m_uiBlockerSide & AAIMoveSolver::SIDE_Right) ? 1.0f : 0.5f;
        fYaw = iYaw;
        fProbed = 0.0f;
        bFound = TFALSE;

        while (fProbed < 180.0f && !bFound) {
            bFound = ProbeYaw(fYaw, cfObstructionArc, rcPosition, a_fDistance, fWeight);
            fYaw += 30.0f;
            fProbed += 30.0f;

            if (fYaw >= 360.0f)
                fYaw -= 360.0f;
        }
    }
}

void AAISteer::AddWorldConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance)
{
    TUINT8 uiSide = 0;
    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();

    if (rObstruction.m_vNormal.IsEqual(TVector4::VEC_ZERO) != TTRUE) {
        TVector4 vCross;
        vCross.CrossProduct(rObstruction.m_vNormal, m_vToGoal);
        if (vCross.y < 0.0f)
            uiSide = AAIMoveSolver::SIDE_Right;
        else if (vCross.y > 0.0f)
            uiSide = AAIMoveSolver::SIDE_Left;
    }

    AAIMoveSolver::Constraint oConstraint(1.0f, AAIMoveSolver::CONSTRAINTTYPE_World, a_fYaw, a_fSpan, uiSide, a_fDistance);
    m_oSolver.AddConstraint(oConstraint);
}

void AAISteer::AddNPCConstraint(TFLOAT a_fYaw, TFLOAT a_fSpan, TFLOAT a_fDistance)
{
    TUINT8 uiSide = 0;
    APathfindingComponent::Obstruction &rObstruction = GetPathfinding(GetEntity())->GetObstruction();
    ABaseEntity *pBlocker = (ABaseEntity *)rObstruction.m_pObject->m_pOwner;

    TVector4 vToBlocker = pBlocker->GetPosition() - GetEntity()->GetPosition();
    TVector4 vCross;
    vCross.CrossProduct(m_vToGoal, vToBlocker);

    if (vCross.y < 0.0f)
        uiSide = AAIMoveSolver::SIDE_Right;
    else if (vCross.y > 0.0f)
        uiSide = AAIMoveSolver::SIDE_Left;

    AAIMoveSolver::Constraint oConstraint(1.0f, AAIMoveSolver::CONSTRAINTTYPE_NPC, a_fYaw, a_fSpan, uiSide, a_fDistance);
    m_oSolver.AddConstraint(oConstraint);

    // Remember the ones that move (AdjustSuggestions).
    if (rObstruction.m_pObject->m_iType == 2 && !m_lMovingBlockers.IsFull())
        m_lMovingBlockers.Push(pBlocker);
}

void AAISteer::ResetComponent()
{
    m_pLastBlocker = TNULL;
    m_pBlocker = TNULL;
    m_fLastSolution = -10000.0f;
}

// Left out by the original linker; only its constant is left.
static TSTRIPPED TFLOAT AAISteer_Stripped()
{
    return -1.0f;
}

void AAISteer::RenderConstraints()
{
}
