// Unit 0x7F1424D4-0x7F1430BC: AWildBoarSchedule.
#include <new>
#include "game/AAINavigator.h"
#include "game/ABuildPathJob.h"
#include "game/APathfindingComponent.h"
#include "game/ARandom.h"
#include "game/AWildBoar.h"
#include "game/AWildBoarBehaviour.h"
#include "game/AGndMotorComponent.h"
#include "game/ACameraManager.h"
#include "toshi/TTextureNames.h"
#include "toshi/TMathConstants.h"


AWildBoarSchedule::AWildBoarSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity),
      m_iNumFailedPaths(0)
{
}

AWildBoarSchedule::~AWildBoarSchedule() {}

TBOOL AWildBoarSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_Flee:
        if (!m_pGroundGoalJob) {
            TVector4 vPoint = m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
            TFLOAT fDistanceSq = TVector4::DistanceSq(vPoint, GetEntity()->GetPosition());
            TFLOAT fFleeRange = GetEnemy()->GetFleeRange();
            if (fDistanceSq >= fFleeRange * fFleeRange) {
                OnTaskFinished(BASETASK_Flee, TFALSE);
            } else {
                TBOOL bFound = GetFleePoint(vPoint);
                if (bFound)
                    m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                         TNULL, 0, 0);
                return bFound;
            }
        }
        break;
    case BASETASK_GotoGoal: {
        TVector4 vPoint = GetEnemy()->GetPathPoint();
        if (TVector4::VEC_ZERO.IsEqual(vPoint))
            return TFALSE;
        GetEnemy()->StartStatesForTask(BASETASK_GotoGoal);
        break;
    }
    default:
        return AEnemySchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void AWildBoarSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case ENEMYTASK_Appear:
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                if (m_pGroundGoalJob->IsSuccessful())
                    m_iNumFailedPaths = 0;
                else
                    m_iNumFailedPaths++;
            }
        } else {
            TVector4 vPoint;
            if (GetFleePoint(vPoint))
                m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                         TNULL, 0, 0);
        }
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    case BASETASK_Flee:
        if (m_pGroundGoalJob) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                if (bSuccessful) {
                    m_iNumFailedPaths = 0;
                    GetEnemy()->StartStatesForTask(BASETASK_Flee);
                } else {
                    m_iNumFailedPaths++;
                    OnTaskFailed(BASETASK_Flee);
                }
            }
        } else {
            if (m_pNavigator->IsNearEndGoal(0.2f)) {
                TVector4 vPoint;
                if (GetFleePoint(vPoint)) {
                    CancelPathBuildJob();
                    m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vPoint, 0.01f, TFALSE,
                                                                                         TNULL, 0, 0);
                    break;
                }
                OnTaskFinished(BASETASK_Flee, TFALSE);
            }
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    case BASETASK_Idle:
        OnTaskFinished(BASETASK_Idle, TFALSE);
        break;
    case BASETASK_GotoGoal: {
        const TVector4 &vPoint = GetEnemy()->GetPathPoint();
        if (TVector4::VEC_ZERO.IsEqual(vPoint)) {
            OnTaskFinished(BASETASK_GotoGoal, TFALSE);
            break;
        }
        TVector4 vDirection = vPoint - GetEntity()->GetPosition();
        vDirection.Normalise();
        if (TVector4::DistanceSqXZ(GetEntity()->GetPosition(), vPoint) <= 0.1f) {
            if (GetEnemy()->IsAtLastPathPoint())
                OnTaskFinished(BASETASK_GotoGoal, TFALSE);
            else
                GetEnemy()->NextPathPoint();
            break;
        }
        GetEnemy()->GetMotor()->SetFacing(vDirection);
        GetEnemy()->GetMotor()->SetVelocity(vDirection * GetEnemy()->GetRunSpeed());
        break;
    }
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

void AWildBoarSchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    if (a_eTask == BASETASK_GotoGoal) {
        TVector4 vPoint = GetEnemy()->GetPathPoint();
        if (!TVector4::VEC_ZERO.IsEqual(vPoint) && GetEnemy()->IsAtLastPathPoint())
            GetEnemy()->ReleaseToWrapper();
    } else {
        AEnemySchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
    }
}

static inline TFLOAT CrossXZ(const TVector4 &a, const TVector4 &b)
{
    return a.x * b.z - a.z * b.x;
}

static inline void Get1(TVector4 &o, const TVector4 &v)
{
    o = v;
    o.w = 1.0f;
}

TBOOL AWildBoarSchedule::GetFleePoint(TVector4 &a_rvOut)
{
    TVector4 vForward = m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
    TVector4 vRight;
    TVector4 vCamera;
    TVector4 vRun;
    TVector4 vFromCamera;
    TFLOAT fDistance = TVector4::Distance(vForward, GetEntity()->GetPosition());
    GetEnemy()->GetFleeRange();
    const TMatrix44 &rcCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix();
    rcCamera.GetTranslation(vCamera);
    Get1(vForward, rcCamera.AsBasisVector4(BASISVECTOR_FORWARD));
    Get1(vRight, rcCamera.AsBasisVector4(BASISVECTOR_RIGHT));
    vFromCamera = GetEnemy()->GetEyePosition() - vCamera;
    // On which side of the screen it is.
    TFLOAT fSide = CrossXZ(vFromCamera, vForward);
    TFLOAT fRun;
    if (fDistance > 10.0f)
        fRun = 3.0f;
    else if (fDistance > 5.0f)
        fRun = 4.5f;
    else
        fRun = 6.0f;
    if (m_iNumFailedPaths > 2) {
        // Towards the camera.
        vRun = vForward * -fRun;
        vRun.y = 0.0f;
        m_iNumFailedPaths = 0;
    } else {
        if (m_iNumFailedPaths == 1)
            fRun = -fRun;
        if (fSide <= 0.0f)
            vRun = vRight * -fRun;
        else
            vRun = vRight * fRun;
    }
    vRun.RotateY(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-g_fPi * 0.25f, g_fPi * 0.25f));
    a_rvOut = GetEnemy()->GetPosition() + vRun;
    TVector4 vGround = a_rvOut;
    vGround.y -= GetEnemy()->GetHalfSize().y * 4.0f;
    TFLOAT fHeight = GetEnemy()->GetHalfSize().y * 8.0f;
    if (m_pEnemyBehaviour->EntityGroundPosition(&vGround, fHeight, GetEntity()->GetCollisionObject(), 0))
        a_rvOut = vGround;
    return TTRUE;
}

TScheduleEntry *AWildBoarSchedule::TranslateSchedule(TINT a_eSchedule) { return AEnemySchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWildBoarSchedule_Stripped()
{
    return -1.0f;
}
