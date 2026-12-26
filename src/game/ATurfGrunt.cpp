// Unit 0x7F0DCEC8-0x7F0DD324: ATurfGrunt.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAISchedule.h"
#include "game/ATurfGrunt.h"
#include "game/ACollisionObject.h"
#include "game/AEnemySchedule.h"
#include "game/ACollisionMasks.h"

TDEFINE_CLASS_NORUNTIME(ATurfGrunt, AEnemy, 0x10000, 1);

ATurfGrunt::ATurfGrunt()
{
    m_bHidden = TFALSE;
}

ATurfGrunt::~ATurfGrunt() {}

void ATurfGrunt::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    if (a_bActive) {
        if (a_bHidden) {
            m_bHidden = TTRUE;
            GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Hidden);
        } else {
            GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Spawn);
        }
    }
}

TBOOL ATurfGrunt::IsInvulnerable()
{
    switch (m_iEntityState) {
    case STATE_Die:
    case STATE_Dead:
    case STATE_Hidden:
    case STATE_Appear:
        return TTRUE;
    default:
        return TFALSE;
    }
}

void ATurfGrunt::StartStatesForTask(TINT a_eTask)
{
    if (a_eTask == AEnemySchedule::ENEMYTASK_Hidden)
        InitHiddenState();
    AEnemy::StartStatesForTask(a_eTask);
}

TBOOL ATurfGrunt::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case AEnemySchedule::ENEMYTASK_Hidden:
        return UpdateHiddenState(a_fDeltaTime);
    default:
        return AEnemy::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void ATurfGrunt::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Hidden:
        SetVisible(TFALSE);
        m_pCollision->m_iGroups = 0;
        break;
    case STATE_Appear:
        SetVisible(TTRUE);
        m_pCollision->m_iGroups = CollisionMask_Solid;
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void ATurfGrunt::OnLeaveState(TINT a_iState)
{
    if (a_iState == STATE_Appear)
        m_bHidden = TFALSE;
    else
        AEnemy::OnLeaveState(a_iState);
}

void ATurfGrunt::InitAppearState() { SetState(STATE_Appear); }

TBOOL ATurfGrunt::UpdateAppearState(TFLOAT a_fDeltaTime) { return HasStateTimedOut(); }

void ATurfGrunt::InitHiddenState() { SetState(STATE_Hidden); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfGrunt_Stripped()
{
    return -1.0f;
}

inline TBOOL ATurfGrunt::UpdateHiddenState(TFLOAT a_fDeltaTime) { return TFALSE; }
