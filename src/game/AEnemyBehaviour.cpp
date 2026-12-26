// Unit 0x7F0CF19C-0x7F0D2C6C: AEnemyBehaviour (OpenToshi's and Nicktoons
// Unite!'s, with squads).
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/AEnemySchedule.h"
#include "game/AAINavigator.h"
#include "game/AAISchedule.h"
#include "game/AConsoleVar.h"
#include "game/AEnemyBehaviour.h"
#include "game/AAttackMessage.h"
#include "game/AEntityIOPacket.h"
#include "game/APathfindingComponent.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerManager.h"
#include "game/AEnemyManager.h"
#include "game/APlayerSettings.h"
#include "toshi/TMath.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"


// How many players are playing.

AEnemyLOSCollisionFunctor *AEnemyBehaviour::ms_pLOSCollisionFunctor;
static T2DList<AEnemyBehaviourTask> s_oFreeTasks;
static TBOOL s_bPausedForCutscene = TFALSE;

static AConsoleVar s_cvEnemyShowSurroundPosition("enemy_show_surround_position", false);
static AConsoleVar s_cvEnemyShowLeader("enemy_show_leader", false);
static AConsoleVar s_cvEnemyShowEnemyList("enemy_show_enemy_list", false);

AEnemyBehaviour::AEnemyBehaviour(ABaseEntity *a_pEntity)
    : AAIBehaviour(a_pEntity), m_pSchedule(TNULL), m_pNavigator(TNULL), m_pLeader(TNULL), m_pSquadMember(TNULL),
      m_iNumFollowers(-1), m_iSurroundResult(SURROUNDRESULT_None)
{
}

AEnemyBehaviour::~AEnemyBehaviour()
{
    m_oTasks.DeleteAll();
}

void AEnemyBehaviour::Unk7F0CF250()
{
}

void AEnemyBehaviour::ResetComponent()
{
    AAIBehaviour::ResetComponent();
    m_pLeader = TNULL;
    m_iNumFollowers = -1;
    m_iAttackType = ATTACKTYPE_None;
    m_pSquadMember = TNULL;
    m_iSurroundResult = SURROUNDRESULT_None;
    m_pSchedule = GetEnemyOwner()->GetSchedule();
    m_pNavigator = GetEnemyOwner()->GetPathfinding()->GetNavigator();
    ClearTasks();
}

void AEnemyBehaviour::InitialiseStatic()
{
    ms_pLOSCollisionFunctor = new AEnemyLOSCollisionFunctor();
    TINT iCount = AEnemyManager::ms_pSingleton->m_pData->m_iMaxBehaviourTasks;
    for (TINT i = 0; i < iCount; i++)
        s_oFreeTasks.PushBack(new AEnemyBehaviourTask());
}

void AEnemyBehaviour::DeinitialiseStatic()
{
    s_oFreeTasks.DeleteAll();
    ::operator delete(ms_pLOSCollisionFunctor);
    ms_pLOSCollisionFunctor = TNULL;
}

void AEnemyBehaviour::Tick(TFLOAT a_fDeltaTime)
{
    AAIBehaviour::Tick(a_fDeltaTime);
}

void AEnemyBehaviour::UpdateEnemyList(TFLOAT a_fDeltaTime)
{
    if (s_bPausedForCutscene)
        return;

    AEnemy *pOwner = GetEnemyOwner();
    TFLOAT fMaxDistance = 0.0f;
    TFLOAT fMaxFrustration = 0.0f;
    TFLOAT fRange = pOwner->GetVisualRange();
    // Not used.
    pOwner->GetCollisionObject();

    EnemyList::Iterator it;
    Enemy *pNode;
    EnemyList oUpdated;
    // Not used.
    m_oEnemies.Size();
    m_uiFlags &= ~FLAG_EnemyInSight;
    it = m_oEnemies.Begin();
    while (it != m_oEnemies.End()) {
        pNode = it;
        TBOOL bInSight = TFALSE;
        ++it;

        if (((ACharEntity *)pNode->m_pEnemy)->IsDead()) {
            RemoveFromEnemyList(pNode);
            continue;
        }

        if (pNode->m_fFrustration > 0.0f)
            pNode->m_fFrustration -= a_fDeltaTime;
        if (pNode->m_fFrustration < 0.0f)
            pNode->m_fFrustration = 0.0f;
        if (pNode->m_fFrustration > fMaxFrustration)
            fMaxFrustration = pNode->m_fFrustration;

        TFLOAT fDistance = TVector4::Distance(pNode->m_pEnemy->GetPosition(), GetEntity()->GetPosition());
        if (fDistance < fRange) {
            if (CanSeeEnemy(pNode->m_pEnemy) ||
                ((pNode->m_pEnemy->GetFlags() & AEntityFlags::FLAG_Player) && ((APlayerEntity *)pNode->m_pEnemy)->IsInCatapult()))
                bInSight = TTRUE;
        }

        if (bInSight) {
            pNode->m_fDistance = fDistance;
            pNode->m_fLostTime = 0.0f;
            if (!IsFlagged(FLAG_EnemyInSight))
                m_uiFlags |= FLAG_EnemyInSight;
            OnEnemyInSight(pNode);
            if (fMaxDistance < fDistance)
                fMaxDistance = fDistance;
        } else {
            // Forgotten after a while.
            pNode->m_fLostTime += a_fDeltaTime;
            if (pNode->m_fLostTime > GetLOSMemoryTime()) {
                RemoveFromEnemyList(pNode);
                continue;
            }
        }

        pNode->Remove();
        oUpdated.Push(pNode);
    }

    // Not used.
    oUpdated.Size();
    EnemyList::Iterator itEnd = oUpdated.End();
    for (it = oUpdated.Begin(); it != itEnd; ++it) {
        pNode = it;
        pNode->m_fThreatRating = CalculateEnemyThreat(pNode, fMaxDistance, fMaxFrustration);
    }

    while (!oUpdated.IsEmpty())
        m_oEnemies.Push(oUpdated.PopBack());

    if (!m_oEnemies.IsEmpty())
        m_uiFlags |= FLAG_HasEnemies;
    else
        m_uiFlags &= ~FLAG_HasEnemies;

    ShouldSelectNewEnemy(TTRUE);
}

void AEnemyBehaviour::UpdateEnvironment()
{
    if (!s_bPausedForCutscene) {
        // The visible players in range and sight become known enemies.
        APlayerEntity *apPlayers[4];
        TFLOAT fRange = GetEnemyOwner()->GetVisualRange();
        fRange *= fRange;
        APlayerManager::ms_pSingleton->GetCharacters(apPlayers);
        for (TINT i = 0; i < 4; i++) {
            if (apPlayers[i] != TNULL && apPlayers[i]->IsFlagged(AEntityFlags::FLAG_Visible) &&
                TVector4::DistanceSq(GetEntity()->GetPosition(), apPlayers[i]->GetPosition()) <= fRange &&
                IsEnemy(apPlayers[i]) && !IsKnownEnemy(apPlayers[i]) &&
                (CanSeeEnemy(apPlayers[i]) || apPlayers[i]->IsInCatapult()))
                AddToEnemyList(apPlayers[i]);
        }
    }

    if (WorksInSquad()) {
        if (!HasLeader() || (IsLeader() && m_iNumFollowers <= 0))
            ChooseLeader();
    }
}

void AEnemyBehaviour::ChooseLeader()
{
    AEnemy *pOwner = GetEnemyOwner();
    ACharEntity *pBest = GetEnemyOwner();
    TVector4 vPosition = pOwner->GetPosition();
    TINT iBestHealth = pOwner->m_iHealth;
    TFLOAT fRange = pOwner->GetVisualRange();
    fRange *= fRange;

    AEnemyManager::EnemyList *pSquad = AEnemyManager::ms_pSingleton->GetActiveList(GetEnemyOwner()->GetSquad());
    AEnemyManager::EnemyList::Iterator it = pSquad->Begin();
    AEnemyManager::EnemyList::Iterator itEnd = pSquad->End();
    while (it != itEnd) {
        ACharEntity *pMember = it->m_pEnemy;
        if (TVector4::DistanceSq(pMember->GetPosition(), vPosition) <= fRange) {
            AEnemyBehaviour *pBehaviour = (AEnemyBehaviour *)pMember->GetBehaviour();
            if (pBehaviour->HasLeader()) {
                // The leader of one near, if it has room.
                AEnemyBehaviour *pLeaderBehaviour = (AEnemyBehaviour *)pBehaviour->m_pLeader->GetBehaviour();
                if (pLeaderBehaviour->m_iNumFollowers + 1 <= pLeaderBehaviour->GetMaxMobSquadSize()) {
                    SetLeader(pBehaviour->m_pLeader);
                    return;
                }
            }
            if (!pBehaviour->IsLeader() || pBehaviour->m_iNumFollowers <= 0) {
                if (pMember->m_iHealth > iBestHealth) {
                    pBest = pMember;
                    iBestHealth = pMember->m_iHealth;
                }
            }
        }
        ++it;
    }

    // Else the healthiest one near leads.
    if (pBest != TNULL) {
        if (pBest != GetEnemyOwner())
            ((AEnemyBehaviour *)pBest->GetBehaviour())->SetLeader(pBest);
        SetLeader(pBest);
    }
}

void AEnemyBehaviour::OnEnemyInSight(Enemy *a_pEnemy)
{
    if (!WorksInSquad())
        return;

    if (IsLeader() && m_pSquadMember != TNULL) {
        if (m_pSelectedEnemy != TNULL && a_pEnemy == FindInEnemyList(m_pSelectedEnemy))
            SetSquadMember(TNULL);
    } else if (HasLeader()) {
        AEnemyBehaviour *pLeaderBehaviour = (AEnemyBehaviour *)m_pLeader->GetBehaviour();
        if (a_pEnemy->m_pEnemy == pLeaderBehaviour->m_pSelectedEnemy && pLeaderBehaviour->m_pSquadMember == TNULL)
            pLeaderBehaviour->SetSquadMember(GetEnemyOwner());
    }
}

void AEnemyBehaviour::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Kill: {
        TVector4 vDirection = TVector4::VEC_ZERO;
        GetEnemyOwner()->SetRecoil(ACharEntity::RECOIL_None, vDirection);
        BeenHit(a_pEntity, a_rPacket);
        break;
    }
    case AEntityIOPacket::MESSAGE_EnemyAttack:
        if (!GetEnemyOwner()->IsInvulnerable() && !GetEnemyOwner()->IsRecoilState(GetEntity()->m_iEntityState) &&
            IsHitByMonsterJump(a_pEntity, a_rPacket))
            BeenHit(a_pEntity, a_rPacket);
        break;
    case AEntityIOPacket::MESSAGE_PlayerAttack:
    case AEntityIOPacket::MESSAGE_PropAttack:
        if (!GetEnemyOwner()->IsInvulnerable())
            BeenHit(a_pEntity, a_rPacket);
        break;
    }
}

void AEnemyBehaviour::BeenHit(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (GetEnemyOwner()->IsDead()) {
        OnDeath();
        m_pSchedule->StartSchedule(BASESCHEDULE_Death);
    } else {
        JustBeenAttacked(a_pEntity);
        AAttackMessage *pHit = (AAttackMessage *)a_rPacket.m_pData;
        GetEnemyOwner()->SetRecoil(pHit->m_iRecoil, pHit->m_vDirection);
        m_pSchedule->StartSchedule(BASESCHEDULE_Recoil);
    }
}

TBOOL AEnemyBehaviour::IsHitByMonsterJump(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (a_pEntity == GetEntity())
        return TFALSE;
    TINT eType = ((AAttackMessage *)a_rPacket.m_pData)->m_eType;
    if (eType == AAttackMessage::ATTACK_SandMonsterJump || eType == AAttackMessage::ATTACK_RockMonsterJump)
        return TTRUE;
    return TFALSE;
}

void AEnemyBehaviour::OnDeath()
{
    if (HasLeader())
        ((AEnemyBehaviour *)m_pLeader->GetBehaviour())->RemoveFollower(GetEnemyOwner());
    SetSelectedEnemy(TNULL);
}

void AEnemyBehaviour::JustBeenAttacked(ABaseEntity *a_pAttacker)
{
    if (a_pAttacker->IsA(&ACharEntity::ms_oClass) && !a_pAttacker->IsFlagged(AEntityFlags::FLAG_Enemy)) {
        if (!IsKnownEnemy(a_pAttacker))
            AddToEnemyList(a_pAttacker);
        SetSelectedEnemy(a_pAttacker);
        AAIBehaviour::JustBeenAttacked(a_pAttacker);
    }
}

void AEnemyBehaviour::UpdateFrustration(TBOOL a_bReset)
{
    if (m_pSelectedEnemy == TNULL)
        return;
    Enemy *pNode = FindInEnemyList(m_pSelectedEnemy);
    if (pNode == TNULL)
        return;

    if (a_bReset) {
        pNode->m_fFrustration = 0.0f;
    } else {
        pNode->m_fFrustration += AEnemyManager::ms_pSingleton->m_pData->m_fFrustrationStep;
        pNode->m_fFrustration = TMath::Min(pNode->m_fFrustration, AEnemyManager::ms_pSingleton->m_pData->m_fFrustrationMax);
    }
}

void AEnemyBehaviour::OnScheduleStarted(TINT a_eSchedule)
{
    if (!GetEnemyOwner()->GetMaxTasks() || s_oFreeTasks.IsEmpty())
        return;

    AEnemyBehaviourTask *pTask;
    TINT iNumTasks = m_oTasks.Size() + 1;
    if (iNumTasks >= GetEnemyOwner()->GetMaxTasks()) {
        pTask = m_oTasks.Back();
        pTask->Remove();
    } else {
        pTask = s_oFreeTasks.PopBack();
    }
    pTask->m_eSchedule = a_eSchedule;
    pTask->m_eState = AEnemyBehaviourTask::STATE_Running;
    m_oTasks.InsertAfter(pTask);
}

void AEnemyBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    if (!m_oTasks.IsEmpty() && m_oTasks.Front()->m_eSchedule == a_eSchedule)
        m_oTasks.Front()->m_eState = a_iResult == 0 ? AEnemyBehaviourTask::STATE_Finished : AEnemyBehaviourTask::STATE_Failed;
    AAIBehaviour::OnScheduleFinished(a_eSchedule, a_iResult);
}

void AEnemyBehaviour::ClearTasks()
{
    // The running one stays.
    TINT iCount;
    if (m_pSchedule->m_bScheduleActive)
        iCount = m_oTasks.Size() - 1;
    else
        iCount = m_oTasks.Size();
    for (TINT i = 0; i < iCount; i++) {
        AEnemyBehaviourTask *pTask = m_oTasks.Back();
        pTask->Remove();
        pTask->Reset();
        s_oFreeTasks.PushBack(pTask);
    }
}

TINT AEnemyBehaviour::GetNumFinished(TINT a_eSchedule, TINT *a_pSince)
{
    if (m_oTasks.IsEmpty())
        return 0;

    T2DList<AEnemyBehaviourTask>::Iterator it = m_oTasks.Begin();
    TINT iCount = 0;
    T2DList<AEnemyBehaviourTask>::Iterator itEnd = m_oTasks.End();
    TINT iSince = 0;
    while (it != itEnd) {
        if (it->m_eSchedule == a_eSchedule) {
            if (it->m_eState == AEnemyBehaviourTask::STATE_Finished) {
                if (a_pSince != TNULL)
                    *a_pSince = iSince;
                return iCount;
            }
            iCount++;
        }
        iSince++;
        ++it;
    }
    if (a_pSince != TNULL)
        *a_pSince = -1;
    return iCount;
}

void AEnemyBehaviour::SelectSchedule()
{
    if (m_fScheduleTimer > 0.0f)
        return;
    if (GetEnemyOwner()->IsDead())
        return;
    if (GetEnemyOwner()->IsStunned()) {
        GetEnemyOwner()->GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Stunned);
        return;
    }

    TINT eSchedule;
    switch (GetSituation()) {
    case SITUATION_Idle:
        eSchedule = SelectIdleSchedule();
        break;
    case SITUATION_Attack:
        eSchedule = SelectAttackSchedule();
        break;
    case SITUATION_Attacked:
        eSchedule = SelectAttackedSchedule();
        break;
    default:
        return;
    }
    GetEnemyOwner()->GetSchedule()->StartSchedule(eSchedule);
}

TBOOL AEnemyBehaviour::CanChooseSchedule()
{
    TBOOL bResult = TFALSE;
    if (m_fScheduleTimer <= 0.0f && !GetEnemyOwner()->IsDead())
        bResult = !GetEnemyOwner()->IsStunned();
    return bResult;
}

TINT AEnemyBehaviour::GetSituation()
{
    if (m_pSelectedEnemy != TNULL) {
        if (IsFlagged(FLAG_BeenAttacked) == TTRUE)
            return SITUATION_Attacked;
        return SITUATION_Attack;
    }
    return SITUATION_Idle;
}

TINT AEnemyBehaviour::SelectIdleSchedule()
{
    if (s_bPausedForCutscene && TVector4::VEC_ZERO.IsEqual(GetEnemyOwner()->GetPathPoint()))
        return BASESCHEDULE_Idle;

    switch (GetIdleType()) {
    case IDLETYPE_Stand:
        return BASESCHEDULE_Idle;
    case IDLETYPE_Fidget:
        if (GetEnemyOwner()->GetFidgetFreq() >= ARandom::GetSingleton()->m_oRandom.GetFloat())
            return BASESCHEDULE_Fidget;
        return BASESCHEDULE_Idle;
    case IDLETYPE_FidgetOrPatrol:
        if (TVector4::VEC_ZERO.IsEqual(GetEnemyOwner()->GetPathPoint()) != TTRUE)
            return AEnemySchedule::ENEMYSCHEDULE_ChargeWayPoints;
        if (GetEnemyOwner()->GetFidgetFreq() >= ARandom::GetSingleton()->m_oRandom.GetFloat())
            return BASESCHEDULE_Fidget;
        // Fall through
    case IDLETYPE_Patrol:
        if (TVector4::VEC_ZERO.IsEqual(GetEnemyOwner()->GetPathPoint()) != TTRUE)
            return AEnemySchedule::ENEMYSCHEDULE_ChargeWayPoints;
        if (HasLeader() && !IsLeader())
            return !IsNearLeader() ? BASESCHEDULE_GotoLeader : BASESCHEDULE_Patrol;
        if (ARandom::GetSingleton()->m_oRandom.GetFloat() > 0.5f)
            return BASESCHEDULE_Idle;
        return BASESCHEDULE_Patrol;
    }
    return BASESCHEDULE_Idle;
}

TINT AEnemyBehaviour::SelectAttackSchedule()
{
    switch (GetSelectEnemyType()) {
    case 1:
    case 2:
        // Lost the enemy: to the leader, or to the one that sees it.
        if (FindInEnemyList(m_pSelectedEnemy)->m_fLostTime > 0.0f) {
            if (!IsLeader()) {
                if (HasLeader() && ((AEnemyBehaviour *)m_pLeader->GetBehaviour())->m_pSelectedEnemy != TNULL)
                    return BASESCHEDULE_GotoLeader;
            } else if (m_pSquadMember != TNULL) {
                return AEnemySchedule::ENEMYSCHEDULE_GotoScout;
            }
        }
        break;
    }

    switch (GetAttackType()) {
    case REACTION_Attack:
        return BASESCHEDULE_Attack;
    case REACTION_Stare:
    case REACTION_Taunt:
        if (ChooseAttack(GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1)
            return AEnemySchedule::ENEMYSCHEDULE_StationaryAttack;
        return GetAttackType() == REACTION_Stare ? AEnemySchedule::ENEMYSCHEDULE_StareAtEnemy : AEnemySchedule::ENEMYSCHEDULE_Taunt;
    case REACTION_None:
    case REACTION_Patrol:
        return BASESCHEDULE_Patrol;
    }
    return BASESCHEDULE_Idle;
}

TINT AEnemyBehaviour::SelectAttackedSchedule()
{
    switch (GetAttackedType()) {
    case REACTION_Attack:
        return BASESCHEDULE_Attack;
    case REACTION_Stare:
    case REACTION_Taunt:
        if (ChooseAttack(GetEnemyPredictedPosition(TNULL, 0.5f, TNULL), TTRUE, TFALSE) != -1)
            return BASESCHEDULE_Flee;
        return GetAttackType() == REACTION_Stare ? AEnemySchedule::ENEMYSCHEDULE_StareAtEnemy : AEnemySchedule::ENEMYSCHEDULE_Taunt;
    case REACTION_Flee:
        return BASESCHEDULE_Flee;
    case REACTION_Patrol:
        return BASESCHEDULE_Patrol;
    case REACTION_None:
        break;
    }
    return BASESCHEDULE_Idle;
}

void AEnemyBehaviour::AddedNewEnemy(Enemy *a_pEnemy)
{
    if (a_pEnemy->m_fDistance < GetEnemyOwner()->m_fClosestEnemyDist)
        GetEnemyOwner()->m_fClosestEnemyDist = a_pEnemy->m_fDistance;
}

TBOOL AEnemyBehaviour::ShouldSelectNewEnemy(TBOOL a_bSelect)
{
    if (!a_bSelect && m_pSelectedEnemy == TNULL)
        return TTRUE;
    if (!GetEnemyOwner()->CanChangeEnemy())
        return TFALSE;
    // Keeps the one in its attack range.
    if (m_pSelectedEnemy != TNULL && WithinAttackRange(m_pSelectedEnemy->GetPosition(), -1))
        return TFALSE;

    ABaseEntity *pEnemy = SelectEnemy();
    if (pEnemy != m_pSelectedEnemy) {
        if (a_bSelect)
            SetSelectedEnemy(pEnemy);
        return TTRUE;
    }
    return TFALSE;
}

void AEnemyBehaviour::ChangeSelectedEnemy(ABaseEntity *a_pEnemy, TBOOL a_bUnused)
{
    if (IsEnemy(a_pEnemy) && !IsKnownEnemy(a_pEnemy))
        AddToEnemyList(a_pEnemy);
    AEnemyManager::ms_pSingleton->OnTargetChanged(GetEnemyOwner(), a_pEnemy, a_bUnused);
    m_pSelectedEnemy = a_pEnemy;
}

ABaseEntity *AEnemyBehaviour::SelectEnemy()
{
    Enemy *pNode = SelectEnemyNode();
    ABaseEntity *pEnemy = TNULL;
    if (pNode != TNULL)
        pEnemy = pNode->m_pEnemy;
    return pEnemy;
}

AAIBehaviour::Enemy *AEnemyBehaviour::SelectEnemyNode()
{
    if (m_oEnemies.IsEmpty())
        return TNULL;

    switch (GetSelectEnemyType()) {
    case 3:
        return GetFreeEnemy();
    case 1:
    case 2:
        return GetSquadEnemy();
    }

    switch (GetMobBehaviourType()) {
    case 1:
    case 2:
        return m_oEnemies.Front();
    case 0:
        break;
    }
    return GetClosestEnemyNode(TFALSE);
}

// The first enemy that is already the selected one or nobody else's.
AAIBehaviour::Enemy *AEnemyBehaviour::GetFreeEnemy()
{
    EnemyList::Iterator it;
    EnemyList::Iterator itEnd;
    TINT iSquad = GetEnemyOwner()->GetSquad();
    it = m_oEnemies.Begin();
    itEnd = m_oEnemies.End();
    while (it != itEnd) {
        if (m_pSelectedEnemy == it->m_pEnemy || AEnemyManager::ms_pSingleton->GetNumAttackers(it->m_pEnemy, iSquad) == 0)
            return it;
        ++it;
    }
    return TNULL;
}

// The leader chooses freely; the others the first enemy (from the last with
// type 1) that some of the squad have but not too many.
AAIBehaviour::Enemy *AEnemyBehaviour::GetSquadEnemy()
{
    EnemyList::Iterator it;
    EnemyList::Iterator itEnd;
    Enemy *pFree = TNULL;
    TINT iSquad = GetEnemyOwner()->GetSquad();
    if (IsLeader()) {
        switch (GetMobBehaviourType()) {
        case 1:
        case 2:
            return m_oEnemies.Front();
        case 0:
            return GetClosestEnemyNode(TFALSE);
        }
    }

    if (GetMobBehaviourType() == 1) {
        it = m_oEnemies.RBegin();
        itEnd = m_oEnemies.REnd();
        while (it != itEnd) {
            TINT iCount = AEnemyManager::ms_pSingleton->GetNumAttackers(it->m_pEnemy, iSquad);
            if (iCount < GetMaxMobSquadSize()) {
                if (iCount > 0)
                    return it;
                if (pFree == TNULL)
                    pFree = it;
            }
            it.m_pNode = it.m_pNode->m_pPrev;
        }
    } else {
        it = m_oEnemies.Begin();
        itEnd = m_oEnemies.End();
        while (it != itEnd) {
            TINT iCount = AEnemyManager::ms_pSingleton->GetNumAttackers(it->m_pEnemy, iSquad);
            if (iCount < GetMaxMobSquadSize()) {
                if (iCount > 0)
                    return it;
                if (pFree == TNULL)
                    pFree = it;
            }
            ++it;
        }
    }
    return pFree;
}

TFLOAT AEnemyBehaviour::CalculateEnemyThreat(Enemy *a_pEnemy, TFLOAT a_fMaxDistance, TFLOAT a_fMaxFrustration)
{
    TINT iType = GetMobBehaviourType();
    if (iType != 1 && iType != 2)
        return AAIBehaviour::CalculateEnemyThreat(a_pEnemy, a_fMaxDistance, a_fMaxFrustration);

    TFLOAT fHitFactor, fHumanFactor, fHealthFactor, fDistanceFactor, fFrustrationFactor, fTargetFactor;
    GetThreatFactors(&fHitFactor, &fHumanFactor, &fHealthFactor, &fDistanceFactor, &fFrustrationFactor, &fTargetFactor);

    APlayerEntity *pPlayer = (APlayerEntity *)a_pEnemy->m_pEnemy;
    TINT iSquad = GetEnemyOwner()->GetSquad();
    TFLOAT fHits = 0.0f;
    TFLOAT fHuman = 0.0f;
    TFLOAT fHealth = 0.0f;
    fHuman = pPlayer->m_bHuman ? fHumanFactor : 0.0f;
    TFLOAT fDistance = fDistanceFactor * AAIBehaviour::CalculateEnemyThreat(a_pEnemy, a_fMaxDistance, a_fMaxFrustration);
    TFLOAT fFrustration;
    if (a_fMaxFrustration > 0.0f)
        fFrustration = fFrustrationFactor * (1.0f - a_pEnemy->m_fFrustration / a_fMaxFrustration);
    else
        fFrustration = 0.0f;

    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2 && pPlayer->m_bHuman) {
        APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
        APlayer *pData = pPlayers->GetPlayerAt(pPlayers->GetPlayerIndex(pPlayer));
        fHits = fHitFactor * ((TFLOAT)pData->m_iHealth / (TFLOAT)APlayerEntity::ms_pData->m_iMaxHealth);
        fHealth = fHealthFactor * (pData->m_fEnergy / APlayerEntity::ms_pData->m_fMaxEnergy);
    }

    TFLOAT fTarget;
    if (AEnemyManager::ms_pSingleton->GetNumAttackers(pPlayer, iSquad) == (m_pSelectedEnemy == pPlayer))
        fTarget = fTargetFactor;
    else
        fTarget = 0.0f;

    if (GetMobBehaviourType() == 2)
        return fDistance + fFrustration + fTarget + fHits + fHuman + fHealth;
    return fDistance + fFrustration + fTarget - fHits - fHuman - fHealth;
}

void AEnemyBehaviour::RemoveLeader(ACharEntity *a_pLeader)
{
    if (m_pLeader == a_pLeader) {
        m_pLeader = TNULL;
        m_iNumFollowers = -1;
    }
}

void AEnemyBehaviour::SetLeader(ACharEntity *a_pLeader)
{
    if (m_pLeader == a_pLeader)
        return;

    AEnemyManager::ms_pSingleton->OnLeaderChanged(GetEnemyOwner(), a_pLeader);
    m_iNumFollowers = -1;
    m_pLeader = a_pLeader;
    if (a_pLeader != TNULL)
        ((AEnemyBehaviour *)a_pLeader->GetBehaviour())->AddFollower(GetEnemyOwner());
}

TBOOL AEnemyBehaviour::IsInLeaderRange()
{
    if (m_pSquadMember == TNULL)
        return TTRUE;
    TFLOAT fRange = GetEnemyOwner()->GetLeaderRange() + 1.0f;
    return GetDistanceSqTo(m_pSquadMember) <= fRange * fRange;
}

TBOOL AEnemyBehaviour::IsNearLeader()
{
    if (!HasLeader() || IsLeader())
        return TTRUE;
    TFLOAT fRange = GetEnemyOwner()->GetLeaderRange() + 1.0f;
    return GetDistanceSqTo(m_pLeader) <= fRange * fRange;
}

void AEnemyBehaviour::SetSquadMember(ACharEntity *a_pMember)
{
    m_pSquadMember = a_pMember;
}

TBOOL AEnemyBehaviour::IsEnemy(ABaseEntity *a_pEntity)
{
    if (a_pEntity == TNULL || !a_pEntity->IsA(&ACharEntity::ms_oClass))
        return TFALSE;
    return a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) ^ 1;
}

TVector4 AEnemyBehaviour::GetEnemyPredictedPosition(ACharEntity *a_pEnemy, TFLOAT a_fTime, const TVector4 *a_pFrom)
{
    if (a_pEnemy == TNULL) {
        a_pEnemy = (ACharEntity *)m_pSelectedEnemy;
        if (a_pEnemy == TNULL)
            return TVector4::VEC_ZERO;
    }

    TVector4 vOffset = a_pEnemy->GetMotor()->GetVelocity();
    vOffset.Multiply(a_fTime);
    TVector4 vPosition = a_pEnemy->GetPosition();
    TVector4 vPredicted = vOffset + (a_pFrom != TNULL ? *a_pFrom : vPosition);

    // Not to the other side of the owner.
    TVector4 vOwner = GetEntity()->GetPosition();
    if (TVector4::DotProduct3(vPredicted - vOwner, vPosition - vOwner) > 0.0f)
        return vPredicted;
    return vPosition;
}

// The points alternate: 0, 1, -1, 2, -2...
static inline TINT GetSideOffset(TINT a_iIndex)
{
    if (a_iIndex % 2 == 1)
        return (a_iIndex + 1) / 2;
    return -(a_iIndex / 2);
}

TINT AEnemyBehaviour::GetSurroundPoint(TVector4 &a_rvOutPoint, ABaseEntity *a_pEnemy, TFLOAT a_fDistance,
                                       TBOOL a_bCheckGround, TBOOL a_bCheckView, TBOOL a_bCheckSpace, TBOOL a_bCheckFree,
                                       const TVector4 &a_rcDirection)
{
    if (!AEnemyManager::ms_pSingleton->m_bCanUpdate) {
        m_iSurroundResult = SURROUNDRESULT_NotThisFrame;
        return SURROUNDRESULT_NotThisFrame;
    }

    if (a_pEnemy == TNULL) {
        a_pEnemy = m_pSelectedEnemy;
        if (a_pEnemy == TNULL) {
            m_iSurroundResult = SURROUNDRESULT_NoEnemy;
            return SURROUNDRESULT_NoEnemy;
        }
    }

    AEnemy *pOwner = GetEnemyOwner();
    TVector4 vSize = pOwner->GetScaledHalfSize();
    TVector4 vTarget;
    TINT iNumPoints = GetNumSurroundPoints(a_fDistance, vSize.z * 2.0f);
    TFLOAT fAngle = (g_fPi * 2.0f) / (TFLOAT)iNumPoints;
    if (!GetAttackPoint(a_pEnemy, &vTarget, 6.0f)) {
        m_iSurroundResult = SURROUNDRESULT_NoEnemy;
        return SURROUNDRESULT_NoEnemy;
    }

    TVector4 vDirection = TVector4::VEC_ZERO.IsEqual(a_rcDirection) ? pOwner->GetPosition() - vTarget : a_rcDirection;
    vDirection.NormaliseXZ();
    vDirection.Multiply(a_fDistance);

    ACollisionObject *pCollision = pOwner->GetCollisionObject();
    TFLOAT fHalfHeight = pOwner->GetHalfSize().y;
    TVector4 vOffset;
    TVector4 vPoint;
    TVector4 vCentre;
    for (TINT i = 0; i < iNumPoints; i++) {
        vOffset = vDirection;
        vOffset.RotateY((TFLOAT)GetSideOffset(i) * fAngle);
        vPoint = vTarget + vOffset;
        if (a_bCheckGround && !GetGroundPoint(a_pEnemy, vPoint, vSize, a_bCheckView))
            continue;

        ACollisionObject *pHit = TNULL;
        if (a_bCheckSpace) {
            vCentre = vPoint;
            vCentre.y -= fHalfHeight;
            pHit = ACollisionManager2::GetSingleton()->CollideAABB(vCentre, vSize, pCollision, TNULL, 2,
                                                             GetEnemyOwner()->GetCollisionMask(), 0x27);
        }

        TObject *pObject;
        if (pHit == TNULL || (pObject = pHit->m_pOwner) == a_pEnemy ||
            pObject == pOwner->GetMotor()->m_pGroundObject) {
            if (a_bCheckFree && !AEnemyManager::ms_pSingleton->TakePoint(pOwner, a_pEnemy, vPoint)) {
                Unk7F0D2794(&vTarget, &vPoint, 0, 3);
                continue;
            }

            a_rvOutPoint = vPoint;
            Unk7F0D2794(&vTarget, &vPoint, 1, 0);
            AEnemyManager::ms_pSingleton->m_bCanUpdate = TFALSE;
            m_iSurroundResult = SURROUNDRESULT_Found;
            return SURROUNDRESULT_Found;
        }
        Unk7F0D2794(&vTarget, &vPoint, 0, 2);
    }

    AEnemyManager::ms_pSingleton->m_bCanUpdate = TFALSE;
    m_iSurroundResult = SURROUNDRESULT_NoPoint;
    return SURROUNDRESULT_NoPoint;
}

TBOOL AEnemyBehaviour::GetGroundPoint(ABaseEntity *a_pEnemy, TVector4 &a_rvPoint, const TVector4 &a_rcSize, TBOOL a_bCheckView)
{
    TFLOAT fHeight = a_rcSize.y;
    TVector4 vStart;
    TVector4 vPoint = a_rvPoint;
    vPoint.y -= fHeight * 2.0f;
    vStart = vPoint;
    if (!EntityGroundPosition(&vPoint, fHeight * 4.0f + g_fProbeSkin * 2.0f, GetEntity()->GetCollisionObject(), 0)) {
        Unk7F0D2794(&TVector4(a_pEnemy->GetPosition()), &a_rvPoint, 0, 0);
        return TFALSE;
    }

    if (a_bCheckView == TTRUE) {
        TVector4 vEnemy = a_pEnemy->GetPosition();
        vEnemy.y -= a_pEnemy->GetCollisionObject()->GetHalfSize().y;
        TVector4 vDirection = vEnemy - vStart;
        TFLOAT fDistance = vDirection.Magnitude();
        vDirection /= fDistance;
        if (ACollisionManager2::GetSingleton()->CollideRaySolidFast(vStart, vDirection, fDistance, GetEntity()->GetCollisionObject(), TNULL, 1,
                                                      -0xB1, 0x27) != TNULL) {
            Unk7F0D2794(&TVector4(a_pEnemy->GetPosition()), &vPoint, 0, 1);
            return TFALSE;
        }
    }

    a_rvPoint = vPoint;
    return TTRUE;
}

TBOOL AEnemyBehaviour::GetAttackPoint(ABaseEntity *a_pEntity, TVector4 *a_pPoint, TFLOAT a_fGroundDistance)
{
    if ((a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) && ((APlayerEntity *)a_pEntity)->IsInCatapult()) {
        const TVector4 &rcPosition = a_pEntity->GetPosition();
        *a_pPoint = rcPosition;
        if (ACollisionManager2::GetSingleton()->CollideRaySolidFast(rcPosition, TVector4::VEC_POSY, a_fGroundDistance,
                                                      a_pEntity->GetCollisionObject(), TNULL, 1, a_pEntity->GetCollisionMask(),
                                                      4) != TNULL) {
            a_pPoint->y += a_fGroundDistance;
            return TTRUE;
        }
    }
    return AAIBehaviour::GetAttackPoint(a_pEntity, a_pPoint, a_fGroundDistance);
}

TINT AEnemyBehaviour::GetNumSurroundPoints(TFLOAT &a_rfDistance, TFLOAT a_fWidth)
{
    if (a_rfDistance == -1.0f)
        a_rfDistance = GetAttackRangeOptimal();
    TINT iCount = (TINT)(g_fPi * 2.0f * a_rfDistance / (a_fWidth * 2.0f));
    if (iCount & 1)
        iCount--;
    if (iCount <= 1)
        iCount = 2;
    return iCount;
}

TBOOL AEnemyBehaviour::FaceEnemyPredictedPosition(TFLOAT a_fTime, TBOOL a_bInstant, ACharEntity *a_pEnemy)
{
    if (a_pEnemy == TNULL) {
        a_pEnemy = (ACharEntity *)m_pSelectedEnemy;
        if (a_pEnemy == TNULL)
            return TFALSE;
    }

    TVector4 vFacing = GetEnemyPredictedPosition(a_pEnemy, a_fTime, TNULL) - GetEntity()->GetPosition();
    vFacing.NormaliseXZ();
    if (a_bInstant) {
        GetEnemyOwner()->GetMotor()->SetFacing(vFacing);
        return TTRUE;
    }
    return !GetEnemyOwner()->GetPathfinding()->GetNavigator()->FaceDirection(vFacing);
}

TBOOL AEnemyBehaviour::CanSeeEnemy(ABaseEntity *a_pEnemy)
{
    TVector4 vEye = GetEnemyOwner()->GetEyePosition();
    TVector4 vTarget = a_pEnemy->GetPosition();
    vTarget.y -= a_pEnemy->GetCollisionObject()->GetHalfSize().y * 2.0f;
    TVector4 vDirection = vTarget - vEye;
    TFLOAT fDistance = TVector4::Distance(vEye, vTarget);
    vDirection /= fDistance;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(
        vEye, vDirection, fDistance, GetEnemyOwner()->GetCollisionObject(), GetLOSCollisionFunctor(), 0, -0xB1, 0x27);
    if (pHit == TNULL || pHit->m_pOwner == a_pEnemy)
        return TTRUE;
    return TFALSE;
}

AEnemy *AEnemyBehaviour::GetEnemyOwner()
{
    return (AEnemy *)m_pOwner;
}

void AEnemyBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor,
                                       TFLOAT *a_pTargetFactor)
{
    AEnemyManager::EnemiesData *pData = AEnemyManager::ms_pSingleton->m_pData;
    *a_pHitFactor = pData->m_afThreatFactors[0];
    *a_pHumanFactor = pData->m_afThreatFactors[4];
    *a_pHealthFactor = pData->m_afThreatFactors[1];
    *a_pDistanceFactor = pData->m_afThreatFactors[5];
    *a_pFrustrationFactor = pData->m_afThreatFactors[2];
    *a_pTargetFactor = pData->m_afThreatFactors[3];
}

TBOOL AEnemyBehaviour::WorksInSquad()
{
    TBOOL bResult = TFALSE;
    if (GetSelectEnemyType() == 2 || GetSelectEnemyType() == 1)
        bResult = TTRUE;
    return bResult;
}

void AEnemyBehaviour::PauseForCutscene(TBOOL a_bPause)
{
    s_bPausedForCutscene = a_bPause;
}

void AEnemyBehaviour::Unk7F0D2794(const TVector4 *a_pTarget, const TVector4 *a_pPoint, TINT a_iUnused1, TINT a_iUnused2)
{
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AEnemyBehaviour_Stripped()
{
    return -1.0f;
}

// Inline (only the vtables need them), so GCC writes them last.
inline TUINT32 AEnemyBehaviour::IsEnabled() const
{
    TBOOL bEnabled = TFALSE;
    if (!AStaticCVars::cvDisableEnemyAI.GetBool() && m_bEnabled)
        bEnabled = TTRUE;
    return bEnabled;
}

inline void AEnemyBehaviour::SetSelectedEnemy(ABaseEntity *a_pEnemy)
{
    ChangeSelectedEnemy(a_pEnemy, TFALSE);
}

inline TINT AEnemyBehaviour::GetSelectEnemyType()
{
    return 0;
}

inline ACollisionFunctor *AEnemyBehaviour::GetLOSCollisionFunctor()
{
    return ms_pLOSCollisionFunctor;
}

inline TINT AEnemyBehaviour::GetMaxMobSquadSize()
{
    return 5;
}

inline TINT AEnemyBehaviour::GetMobBehaviourType()
{
    return 0;
}

inline AEnemyLOSCollisionFunctor::~AEnemyLOSCollisionFunctor()
{
}

inline TBOOL AEnemyLOSCollisionFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    if (a_pObject != TNULL && a_pObject->m_pOwner != TNULL && a_pObject->m_pOwner->IsA(&ABaseEntity::ms_oClass)) {
        ABaseEntity *pEntity = (ABaseEntity *)a_pObject->m_pOwner;
        return !(!pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) && !(pEntity->GetFlags() & AEntityFlags::FLAG_Player) && pEntity->IsFlagged(AEntityFlags::FLAG_Visible));
    }
    return TFALSE;
}
