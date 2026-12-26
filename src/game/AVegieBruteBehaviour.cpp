// An AVegieBrute: its behaviour (AVegieBruteBehaviour).
#include <new>
#include "game/AVegieBruteBehaviour.h"
#include "game/APlayerEntity.h"

AVegieBruteBehaviour::AVegieBruteBehaviour(ABaseEntity *a_pEntity)
    : AFuriousFloraBehaviour(a_pEntity),
      m_iNumRecoils(0)
{
}

AVegieBruteBehaviour::~AVegieBruteBehaviour() {}

void AVegieBruteBehaviour::ResetComponent()
{
    AEnemyBehaviour::ResetComponent();
    m_iNumRecoils = 0;
}

void AVegieBruteBehaviour::JustBeenAttacked(ABaseEntity *a_pAttacker)
{
    AEnemyBehaviour::JustBeenAttacked(a_pAttacker);
    if ((a_pAttacker->GetFlags() & AEntityFlags::FLAG_Player) && m_pSchedule->GetActiveSchedule() == BASESCHEDULE_Recoil) {
        m_iNumRecoils++;
        if (m_iNumRecoils + 1 >= GetData()->m_iMaxRecoils)
            m_pSchedule->StartSchedule(AVegieBruteSchedule::VEGIEBRUTESCHEDULE_BlockCounter);
    }
}

void AVegieBruteBehaviour::BeenAttackedTimedout()
{
    AAIBehaviour::BeenAttackedTimedout();
    m_iNumRecoils = 0;
}

TINT AVegieBruteBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AVegieBruteBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AVegieBruteBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AVegieBruteBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AVegieBruteBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TINT AVegieBruteBehaviour::ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange)
{
    if (m_pSelectedEnemy && ((APlayerEntity *)m_pSelectedEnemy)->IsTrapped()) {
        if (a_bSet)
            m_iAttackType = ATTACKTYPE_Bite;
        return m_iAttackType;
    }
    return AFuriousFloraBehaviour::ChooseAttack(a_rcPosition, a_bSet, a_bChooseRange);
}

TBOOL AVegieBruteBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Bite:
        *a_pMin = GetData()->m_fChooseAttackRange0Min;
        *a_pMax = GetData()->m_fChooseAttackRange0Max;
        return TTRUE;
    case ATTACKTYPE_Spit:
        *a_pMin = GetData()->m_fChooseAttackRange1Min;
        *a_pMax = GetData()->m_fChooseAttackRange1Max;
        return TTRUE;
    default:
        return AFuriousFloraBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AVegieBruteBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Bite:
        *a_pMin = GetData()->m_fAttackRange0Min;
        *a_pMax = GetData()->m_fAttackRange0Max;
        return TTRUE;
    case ATTACKTYPE_Spit:
        *a_pMin = GetData()->m_fAttackRange1Min;
        *a_pMax = GetData()->m_fAttackRange1Max;
        return TTRUE;
    default:
        return AFuriousFloraBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT AVegieBruteBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Bite:
        return GetData()->m_fAttackRangeOptimal0;
    case ATTACKTYPE_Spit:
        return GetData()->m_fAttackRangeOptimal1;
    default:
        return AFuriousFloraBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AVegieBruteBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AVegieBruteBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AVegieBruteBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AVegieBruteBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AVegieBruteBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
{
    *a_pHitFactor = GetData()->m_afThreat[0];
    *a_pHumanFactor = GetData()->m_afThreat[4];
    *a_pHealthFactor = GetData()->m_afThreat[1];
    *a_pDistanceFactor = GetData()->m_afThreat[5];
    *a_pFrustrationFactor = GetData()->m_afThreat[2];
    *a_pTargetFactor = GetData()->m_afThreat[3];
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVegieBruteBehaviour_Stripped()
{
    return -1.0f;
}
