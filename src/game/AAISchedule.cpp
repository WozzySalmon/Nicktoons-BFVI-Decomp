// Unit 0x7F1603B0-0x7F161D44: AAISchedule, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AAIBehaviour.h"
#include "game/AAINavigator.h"
#include "game/AAISchedule.h"
#include "game/ABuildPathJob.h"
#include "game/ACharEntity.h"
#include "game/AConsoleVar.h"
#include "game/AJobQueue.h"
#include "game/APathfindingComponent.h"
#include "game/ARandom.h"
#include "game/AGndMotorComponent.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TScheduleTable.h"

extern const TFLOAT g_fOnGroundTime __asm__("lbl_80136B44");
extern T2GlobalAllocator lbl_80136388;

// AAIBaseSchedules' table (game/AAIBaseSchedules.cpp).
extern TScheduleTable<10> s_aSchedules __asm__("lbl_800CF9EC");

static AConsoleVar s_cvScheduleShow("schedule_show", false);
static AConsoleVar s_cvScheduleShowTask("schedule_show_task", false);

AAISchedule::AAISchedule(ABaseEntity *a_pEntity)
    : AEntityComponent(a_pEntity), m_pScheduleManager(TNULL), m_bScheduleActive(TFALSE), m_pBehaviour(TNULL), m_pNavigator(TNULL),
      m_fTaskTimeOverride(-1.0f), m_fGotoAttackTimer(0.0f), m_oCustomInterrupts(&lbl_80136388), m_pGroundGoalJob(TNULL)
{
    m_pScheduleManager = new AAIScheduleManager();
    AAISchedule::ResetComponent();
}

AAISchedule::~AAISchedule()
{
    m_oCustomInterrupts.Clear();
    delete m_pScheduleManager;
}

void AAISchedule::ResetComponent()
{
    m_pBehaviour = GetCharOwner()->GetBehaviour();
    m_pNavigator = GetCharOwner()->GetPathfinding()->GetNavigator();
    m_bEnabled = GetCharOwner()->m_iUnk120 ^ 1;
    m_bScheduleActive = TFALSE;
    m_pScheduleManager->Reset();
}

void AAISchedule::Tick(TFLOAT a_fDeltaTime)
{
    if (m_bScheduleActive) {
        m_pScheduleManager->Update(a_fDeltaTime);
        UpdateTask(m_pScheduleManager->GetCurrentTask(), a_fDeltaTime);
    } else {
        m_pBehaviour->SelectSchedule();
    }
}

TBOOL AAISchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case 0:
        // Patrol: somewhere around.
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(
            GetEntity()->GetPosition(), GetRandMoveLocation(3.0f, 0.0f), 0.01f, TFALSE, TNULL, 0, 0);
        break;
    case 1:
        return TFALSE;
    case 5:
        GetCharOwner()->StartInvalidTask();
        m_pNavigator->ClearGoal(TTRUE);
        break;
    case 3:
    case 4:
        if (m_pGroundGoalJob != TNULL)
            break;
        if (!m_pNavigator->IsMoving())
            OnTaskFinished(a_eTask, TFALSE);
        GetCharOwner()->StartStatesForTask(a_eTask);
        break;
    case 2: {
        // Flee: away from the selected enemy, out of the owner's flee range.
        TVector4 vAway = GetEntity()->GetPosition() - m_pBehaviour->GetSelectedEnemy()->GetPosition();
        TFLOAT fRange = GetCharOwner()->GetFleeRange();
        if (vAway.MagnitudeSq() >= fRange * fRange) {
            OnTaskFinished(a_eTask, TFALSE);
            break;
        }

        vAway.Normalise();
        vAway.Multiply(fRange);
        TVector4 vGoal = m_pBehaviour->GetSelectedEnemy()->GetPosition() + vAway;
        m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vGoal, 0.01f,
                                                                               TFALSE, TNULL, 0, 0);
        break;
    }
    case 10: {
        ABaseEntity *pEnemy = m_pBehaviour->GetSelectedEnemy();
        if (pEnemy == TNULL)
            return TFALSE;
        return m_pBehaviour->ChooseAttack(pEnemy->GetPosition(), TTRUE, TTRUE) != -1;
    }
    case 8: {
        // Goto attack: to the optimal attack range of the selected enemy.
        ABaseEntity *pEnemy = m_pBehaviour->GetSelectedEnemy();
        if (pEnemy == TNULL)
            return TFALSE;
        if (m_pBehaviour->WithinAttackRange(pEnemy->GetPosition(), -1)) {
            OnTaskFinished(8, TFALSE);
            break;
        }

        TVector4 vGoal;
        if (m_pBehaviour->GetOptimalAttackPosition(vGoal))
            m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(GetEntity()->GetPosition(), vGoal,
                                                                                   0.01f, TFALSE, TNULL, 0, 0);
        break;
    }
    case 12:
        m_fTaskTimeOverride = GetAttackRecoverTime();
        GetCharOwner()->StartStatesForTask(12);
        break;
    case 9:
        GetCharOwner()->StartStatesForTask(a_eTask);
        return m_pBehaviour->FaceSelectedEnemy(TFALSE);
    case 6:
    case 7:
    case 13:
    case 15:
    case 16:
    case 17:
        // Tasks that only run the owner's states.
        GetCharOwner()->StartStatesForTask(a_eTask);
        break;
    case 11:
        GetCharOwner()->StartStatesForTask(a_eTask);
        if (GetCharOwner()->m_bAttackFailed) {
            GetCharOwner()->m_bAttackFailed = TFALSE;
            OnTaskFailed(a_eTask);
        }
        break;
    case 14:
        if (GetCharOwner()->GetMotor()->IsOnGround(g_fOnGroundTime))
            OnTaskFinished(14, TFALSE);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}

void AAISchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case 0:
        if (m_pGroundGoalJob->IsReady()) {
            TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
            CancelPathBuildJob();
            if (!bSuccessful)
                OnTaskFailed(0);
            else
                OnTaskFinished(0, TFALSE);
        }
        break;
    case 7:
    case 12:
    case 13:
        // Finished once their time is up.
        if (IsTaskTimedOut())
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case 8:
        if (m_pGroundGoalJob != TNULL) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                if (bSuccessful)
                    GetCharOwner()->StartStatesForTask(8);
                else
                    OnTaskFailed(8);
            }
        } else if (IsTaskTimedOut()) {
            OnTaskFailed(8);
        } else {
            // The goal follows the selected enemy.
            m_fGotoAttackTimer -= a_fDeltaTime;
            if (m_fGotoAttackTimer > 0.0f) {
                UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
            } else {
                m_fGotoAttackTimer = GetGotoAttackTimeUpdate();
                TVector4 vGoal;
                if (m_pBehaviour->GetOptimalAttackPosition(vGoal))
                    m_pGroundGoalJob = GetEntity()->GetPathfinding()->GetNavigator()->BuildPath(
                        GetEntity()->GetPosition(), vGoal, 0.01f, TFALSE, TNULL, 0, 0);
                else
                    OnTaskFailed(8);
            }
        }
        break;
    case 2:
        if (m_pGroundGoalJob != TNULL) {
            if (m_pGroundGoalJob->IsReady()) {
                TBOOL bSuccessful = m_pGroundGoalJob->IsSuccessful();
                CancelPathBuildJob();
                if (bSuccessful)
                    GetCharOwner()->StartStatesForTask(2);
                else
                    OnTaskFailed(2);
            }
        } else if (IsTaskTimedOut()) {
            OnTaskFinished(2, TFALSE);
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    case 6:
    case 11:
    case 15:
    case 16:
    case 17: {
        // Until the owner's states are done with it.
        TBOOL bDone = GetCharOwner()->m_eCurrentTask != a_eTask;
        if (bDone)
            OnTaskFinished(a_eTask, TFALSE);
        break;
    }
    case 4:
        if (IsTaskTimedOut()) {
            OnTaskFailed(m_pScheduleManager->GetCurrentTask());
        } else if (m_pGroundGoalJob != TNULL) {
            if (m_pGroundGoalJob->IsReady()) {
                CancelPathBuildJob();
                if (!m_pNavigator->IsMoving())
                    OnTaskFinished(4, TFALSE);
                GetCharOwner()->StartStatesForTask(4);
            }
        } else {
            UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        }
        break;
    case 3:
        UpdateNavigatorGoal(a_fDeltaTime, TTRUE, TFALSE);
        break;
    case 9:
        // Faces the selected enemy until it's turned.
        if (m_pBehaviour->GetSelectedEnemy() == TNULL)
            OnTaskFailed(a_eTask);
        else if (IsTaskTimedOut() || !GetCharOwner()->m_iTurnFlags)
            OnTaskFinished(a_eTask, TFALSE);
        break;
    case 5:
    case 10:
        OnTaskFinished(a_eTask, TFALSE);
        break;
    case 14:
        if (GetCharOwner()->GetMotor()->IsOnGround(g_fOnGroundTime))
            OnTaskFinished(14, TFALSE);
        break;
    }
}

void AAISchedule::OnTaskFailed(TINT a_eTask)
{
    m_fTaskTimeOverride = -1.0f;
    m_pNavigator->ClearGoal(TTRUE);
    CancelPathBuildJob();
    m_bScheduleActive = TFALSE;
    m_pBehaviour->OnScheduleFinished(m_pScheduleManager->GetSchedule(), 1);
    GetCharOwner()->HandleTaskFailed(a_eTask);
}

void AAISchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    m_fTaskTimeOverride = -1.0f;
    if (!m_bScheduleActive)
        return;

    if (a_eTask == 1 || a_eTask == 8)
        m_pNavigator->ClearGoal(TTRUE);
    CancelPathBuildJob();

    if (m_pScheduleManager->IsLastTask() || a_bNoAdvance == TTRUE) {
        // The schedule is done.
        m_bScheduleActive = TFALSE;
        m_pBehaviour->OnScheduleFinished(m_pScheduleManager->GetSchedule(), 0);
        GetCharOwner()->HandleTaskFinished(a_eTask, TTRUE);
    } else {
        m_pScheduleManager->AdvanceTask();
        m_pScheduleManager->ResetTaskTime();
        if (!StartTask(m_pScheduleManager->GetCurrentTask())) {
            OnTaskFailed(m_pScheduleManager->GetCurrentTask());
            m_pBehaviour->OnScheduleFinished(m_pScheduleManager->GetSchedule(), 1);
            GetCharOwner()->HandleTaskFinished(a_eTask, TFALSE);
        }
    }
}

TBOOL AAISchedule::StartSchedule(TINT a_eSchedule)
{
    if (m_bScheduleActive && !CanScheduleInterrupt(a_eSchedule))
        return TFALSE;

    TScheduleEntry *pList = TranslateSchedule(a_eSchedule);
    m_pScheduleManager->SetScheduleList(pList, a_eSchedule);
    m_bScheduleActive = TTRUE;
    CancelPathBuildJob();
    m_pBehaviour->OnScheduleStarted(a_eSchedule);
    m_pScheduleManager->ResetTaskTime();
    if (!StartTask(m_pScheduleManager->GetCurrentTask())) {
        m_bScheduleActive = TFALSE;
        m_pBehaviour->OnScheduleFinished(m_pScheduleManager->GetSchedule(), 1);
    }
    return m_bScheduleActive;
}

TBOOL AAISchedule::CanScheduleInterrupt(TINT a_eSchedule)
{
    if (!m_bScheduleActive)
        return TTRUE;

    // The custom interrupts of the current schedule.
    CustomInterruptMap::Iterator it = m_oCustomInterrupts.Find(m_pScheduleManager->GetSchedule());
    if (it != m_oCustomInterrupts.End()) {
        CustomInterruptList &rList = it.GetNode()->m_Value.m_Second;
        for (TINT i = 0; i < rList.Size(); i++) {
            CustomInterrupt &rInterrupt = rList.m_aItems[i];
            for (TINT j = 0; j < rInterrupt.m_iNumSchedules; j++) {
                if (rInterrupt.m_pSchedules[j] == a_eSchedule)
                    return TTRUE;
            }
        }
    }

    // Else one of a higher (or the same) priority.
    TScheduleEntry *pList = TranslateSchedule(a_eSchedule);
    if (pList == TNULL)
        return TFALSE;
    return m_pScheduleManager->GetScheduleList()->m_iPriority <= pList->m_iPriority;
}

void AAISchedule::FinishCurrentTask()
{
    if (m_bScheduleActive)
        OnTaskFinished(m_pScheduleManager->GetCurrentTask(), TTRUE);
}

TScheduleEntry *AAISchedule::TranslateSchedule(TINT a_eSchedule)
{
    TINT iIndex = a_eSchedule - s_aSchedules.m_iBase;
    return &s_aSchedules.m_aEntries[iIndex];
}

TINT AAISchedule::UpdateNavigatorGoal(TFLOAT a_fDeltaTime, TBOOL a_bFinishTask, TBOOL a_bAuxPath)
{
    TINT iResult = 0;
    if (!m_pNavigator->IsMoving() || m_pNavigator->GetState() == AAINavigator::STATE_Finished) {
        iResult = m_pNavigator->GetResult() != AAINavigator::RESULT_Reached ? -1 : 1;
        m_pNavigator->ClearGoal(TTRUE);
    }

    if (a_bFinishTask) {
        switch (iResult) {
        case 0:
            break;
        case -1:
            OnTaskFailed(m_pScheduleManager->GetCurrentTask());
            break;
        case 1:
            if (a_bAuxPath && m_pNavigator->IsOtherPathValid()) {
                m_pNavigator->ActivateAuxPath();
                return 2;
            }
            OnTaskFinished(m_pScheduleManager->GetCurrentTask(), TFALSE);
            break;
        }
    }
    return iResult;
}

TVector4 AAISchedule::GetRandMoveLocation(TFLOAT a_fMax, TFLOAT a_fMin)
{
    TFLOAT fRange = a_fMax - a_fMin;
    TVector4 vLocation = GetCharOwner()->GetPosition();
    vLocation.x += a_fMin + ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-fRange, fRange);
    vLocation.z += a_fMin + ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-fRange, fRange);
    return vLocation;
}

void AAISchedule::OverrideTaskTime(TFLOAT a_fTime)
{
    m_pScheduleManager->m_fTaskTime = -1.0f;
    m_fTaskTimeOverride = a_fTime;
}

TBOOL AAISchedule::IsTaskTimedOut() const
{
    if (m_pScheduleManager->GetTaskLimit() == -1.0f) {
        TBOOL bTimedOut = TFALSE;
        if (m_fTaskTimeOverride != -1.0f)
            bTimedOut = m_pScheduleManager->GetTaskTime() > m_fTaskTimeOverride;
        return bTimedOut;
    }

    TBOOL bTimedOut = TFALSE;
    if (m_pScheduleManager->GetTaskLimit() > 0.0f &&
        m_pScheduleManager->GetTaskTime() > m_pScheduleManager->GetTaskLimit())
        bTimedOut = TTRUE;
    return bTimedOut;
}

TBOOL AAISchedule::IsScheduleActive(TINT a_eSchedule) const
{
    return a_eSchedule == m_pScheduleManager->GetSchedule();
}

TINT AAISchedule::GetActiveSchedule() const
{
    return m_pScheduleManager->GetSchedule();
}

ACharEntity *AAISchedule::GetCharOwner() const
{
    return (ACharEntity *)m_pOwner;
}

void AAISchedule::CancelPathBuildJob()
{
    if (m_pGroundGoalJob != TNULL) {
        m_pGroundGoalJob->SetDone();
        AJobQueue::GetInstance()->RemoveJob(m_pGroundGoalJob);
        m_pGroundGoalJob = TNULL;
    }
}

// Stand-ins for functions the linker removed (TSTRIPPED). Only their
// constants, -1.0f and 0.0f, are left.
static TSTRIPPED TFLOAT AAISchedule_Stripped1()
{
    return -1.0f;
}

static TSTRIPPED TFLOAT AAISchedule_Stripped2()
{
    return 0.0f;
}
