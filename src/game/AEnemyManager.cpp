// AEnemyManager: the enemies of the level.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "toshi/TCollision.h"
#include "game/AConsoleVar.h"
#include "game/ACrustyArmoured.h"
#include "game/ACrustyArmouredBehaviour.h"
#include "game/AEnemyBehaviour.h"
#include "game/AEnemyManager.h"
#include "game/AEnemySchedule.h"
#include "game/AEntityIOPacket.h"
#include "game/AInsectGuardBehaviour.h"
#include "game/APropTriggerEnemyGroup.h"
#include "game/AProjectileManager.h"
#include "game/ASandGruntBehaviour.h"
#include "game/ASandGruntMissileBehaviour.h"
#include "game/ASandMonsterBehaviour.h"
#include "game/AVegieBruteBehaviour.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityFactory.h"
#include "game/AEnemyTypes.h"

static AConsoleVar s_oEnemyShowUpdates("enemy_show_updates", false);

AEnemyManager::AEnemyManager()
    : m_iResortTimer(0), m_bCanUpdate(TFALSE), m_pEnvironmentEnemy(TNULL), m_iEnvironmentTimer(0), m_iEnemyListTimer(0), m_bPaused(TFALSE)
{
    m_pTRB = TNULL;
    m_pData = TNULL;
    LoadTRB();
    InitialiseSchedules();
    InitialiseBehaviours();
}

AEnemyManager *AEnemyManager::ms_pSingleton = TNULL;
TINT g_iUnusedEnemyManager0 = 0;
TINT g_iUnusedEnemyManager1 = 0;

AEnemyManager::~AEnemyManager()
{
    DeinitialiseBehaviours();
    DeinitialiseSchedules();
    AEnemyManager::DestroyPools();
    for (TINT i = 0; i < NUM_TARGETS; i++)
        m_aTargets[i].m_oList.DeleteAll();
    m_oFreeAttackers.DeleteAll();
    m_oEnvironmentList.DeleteAll();
    m_oEnemyListList.DeleteAll();
    m_oFreeUpdateNodes.DeleteAll();
    UnloadTRB();
    ACrustyArmoured::DestroyShells();
}

void AEnemyManager::DestroyPools()
{
    for (TINT i = 0; i < NUM_ENEMY_TYPES; i++)
        m_aActiveLists[i].DeleteAll();

    EnemyList::Iterator it;
    EnemyList::Iterator itEnd;
    for (TINT i = 0; i < NUM_ENEMY_TYPES; i++) {
        it = m_aFreeLists[i].Begin();
        itEnd = m_aFreeLists[i].End();
        for (; it != itEnd; ++it)
            delete it->m_pEnemy;
        m_aFreeLists[i].DeleteAll();
    }
}

void AEnemyManager::InitialiseSchedules()
{
    AEnemySchedule::InitialiseStatic();
    ASandGruntSchedule::InitialiseStatic();
    ASandGruntMissileSchedule::InitialiseStatic();
    ACrustyArmouredSchedule::InitialiseStatic();
    ASandMonsterSchedule::InitialiseStatic();
    AVegieBruteSchedule::InitialiseStatic();
    AInsectGuardSchedule::InitialiseStatic();
}

void AEnemyManager::InitialiseBehaviours()
{
    AEnemyBehaviour::InitialiseStatic();
}

void AEnemyManager::DeinitialiseSchedules()
{
}

void AEnemyManager::DeinitialiseBehaviours()
{
    AEnemyBehaviour::DeinitialiseStatic();
}

void AEnemyManager::LoadTRB()
{
    TString8 strFile("data/entities/Enemies/data.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strFile.GetBuffer(), 0) != TTRB::ERROR_OK) {
        delete m_pTRB;
        m_pTRB = TNULL;
        return;
    }
    m_pData = static_cast<EnemiesData *>(m_pTRB->GetSymbolAddress("Main"));
}

void AEnemyManager::UnloadTRB()
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

void AEnemyManager::InitEnemyPool(TINT a_iType, TINT a_iCount)
{
    const TCHAR *szName;
    switch (a_iType) {
    case ENEMYTYPE_SandGruntMelee:
        szName = "ASandGruntMelee";
        break;
    case ENEMYTYPE_SandGruntMissile:
        szName = "ASandGruntMissile";
        break;
    case ENEMYTYPE_SandMonster:
        szName = "ASandMonster";
        break;
    case ENEMYTYPE_TurfGruntMelee:
        szName = "ATurfGruntMelee";
        break;
    case ENEMYTYPE_TurfMonster:
        szName = "ATurfMonster";
        break;
    case ENEMYTYPE_RockMonster:
        szName = "ARockMonster";
        break;
    case ENEMYTYPE_VolcanicGruntMelee:
        szName = "AVolcanicGruntMelee";
        break;
    case ENEMYTYPE_VolcanicGruntMissile:
        szName = "AVolcanicGruntMissile";
        break;
    case ENEMYTYPE_InsectGuard:
        szName = "AInsectGuard";
        break;
    case ENEMYTYPE_FuriousFlora:
        szName = "AFuriousFlora";
        break;
    case ENEMYTYPE_CrustyArmoured:
        szName = "ACrustyArmoured";
        break;
    case ENEMYTYPE_DamnBird:
        szName = "ADamnBird";
        break;
    case ENEMYTYPE_OozeSandGrunt:
        szName = "AOozeSandGrunt";
        break;
    case ENEMYTYPE_OozeTurfGrunt:
        szName = "AOozeTurfGrunt";
        break;
    case ENEMYTYPE_GreatCarapace:
        szName = "AGreatCarapace";
        break;
    case ENEMYTYPE_SavageCabbage:
        szName = "ASavageCabbage";
        break;
    case ENEMYTYPE_VortexMonster:
        szName = "AVortexMonster";
        break;
    case ENEMYTYPE_WildBoar:
        szName = "AWildBoar";
        break;
    case ENEMYTYPE_VegieBrute:
        szName = "AVegieBrute";
        break;
    default:
        return;
    }

    switch (a_iType) {
    case ENEMYTYPE_SandGruntMissile:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_SandGruntBall, a_iCount);
        break;
    case ENEMYTYPE_TurfGruntMelee:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_GroundEruption, a_iCount);
        break;
    case ENEMYTYPE_CrustyArmoured:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_CrustyBoomerang, a_iCount);
        ACrustyArmoured::CreateShells(a_iCount);
        break;
    case ENEMYTYPE_SandMonster:
        break;
    case ENEMYTYPE_VolcanicGruntMissile:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_VolcanicGrunt, a_iCount);
        break;
    case ENEMYTYPE_FuriousFlora:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_SeedPod, a_iCount);
        break;
    case ENEMYTYPE_OozeSandGrunt:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_SandGruntBall2, a_iCount);
        break;
    case ENEMYTYPE_OozeTurfGrunt:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_OozeGroundEruption, a_iCount);
        break;
    case ENEMYTYPE_VegieBrute:
        AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_VegieBruteSeedPod, a_iCount);
        break;
    }

    for (TINT i = 0; i < a_iCount; i++) {
        AEnemyListNode *pNode = new AEnemyListNode();
        pNode->m_pEnemy = static_cast<AEnemy *>(AEntityFactory::ms_pSingleton->CreateEntity(szName));
        pNode->m_pEnemy->SetActive(TFALSE, TFALSE);
        pNode->m_pEnemy->SetHash(0);
        pNode->m_pEnemy->SetVisible(TFALSE);
        AEntityFactory::ms_pSingleton->RemoveEntity(pNode->m_pEnemy);
        m_aFreeLists[a_iType].PushBack(pNode);
    }
}

AEnemy *AEnemyManager::FindTimedOutEnemy(TINT a_iType)
{
    AEnemy *pFound = TNULL;
    EnemyList::Iterator it = m_aActiveLists[a_iType].Begin();
    EnemyList::Iterator itEnd = m_aActiveLists[a_iType].End();
    for (; it != itEnd; ++it) {
        AEnemyListNode *pNode = it;
        AEnemy *pEnemy = pNode->m_pEnemy;
        if (pEnemy->HasLODFlag(AEnemy::LODFLAG_InactiveTimedOut) && pEnemy->m_pTrigger) {
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyTimedOut, TNULL);
            pEnemy->m_pTrigger->HandleEntityIO(pEnemy, oPacket);
            pFound = pEnemy;
            pNode->Remove();
            AEntityFactory::ms_pSingleton->AddEntity(pFound);
            m_aActiveLists[a_iType].PushBack(pNode);
            break;
        }
    }
    return pFound;
}

AEnemy *AEnemyManager::CreateEnemy(TINT a_iType, const TVector4 &a_rcPosition, const TVector4 &a_rcFacing, TINT a_iPickupType,
                                   TINT a_iNumPickups, TBOOL a_bHidden, TINT a_iSource, AWaypointDataPath *a_pPath, TINT a_iPathPoint)
{
    AEnemy *pEnemy = TNULL;
    if (!m_aFreeLists[a_iType].IsEmpty()) {
        AEnemyListNode *pNode = m_aFreeLists[a_iType].PopBack();
        AEntityFactory::ms_pSingleton->AddEntity(pNode->m_pEnemy);
        m_aActiveLists[a_iType].PushBack(pNode);
        pEnemy = pNode->m_pEnemy;
    }
    if (pEnemy == TNULL)
        pEnemy = FindTimedOutEnemy(a_iType);
    if (pEnemy != TNULL) {
        if (!m_oFreeUpdateNodes.IsEmpty()) {
            AEnemyUpdateNode *pNode = m_oFreeUpdateNodes.PopBack();
            pNode->m_pEnemy = pEnemy;
            pNode->m_fTime = 0.0f;
            m_oEnvironmentList.Push(pNode);
        }
        if (!m_oFreeUpdateNodes.IsEmpty()) {
            AEnemyUpdateNode *pNode = m_oFreeUpdateNodes.PopBack();
            pNode->m_pEnemy = pEnemy;
            pNode->m_fTime = 0.0f;
            m_oEnemyListList.Push(pNode);
        }

        if (pEnemy) {
            pEnemy->SetPosition(a_rcPosition);
            pEnemy->SetFacing(a_rcFacing);
            pEnemy->GetMotor()->m_vFacing = a_rcFacing;
            pEnemy->SetPath(a_pPath, a_iPathPoint);
            pEnemy->SetActive(TTRUE, a_bHidden);
            pEnemy->m_iPickupType = a_iPickupType;
            pEnemy->m_iNumPickups = a_iNumPickups;
            ABaseEntity *pSource;
            if (a_iSource != -1)
                pSource = ABaseEntity::sm_EntityHash[a_iSource];
            else
                pSource = TNULL;
            pEnemy->m_pSpawner = pSource;
            return pEnemy;
        }
    }
    return TNULL;
}

void AEnemyManager::ReleaseEnemy(AEnemy *a_pEnemy)
{
    AEnemyListNode *pNode = FindEnemyNode(a_pEnemy);
    if (pNode) {
        pNode->Remove();
        CheckTargets();
        ResetEnemy(a_pEnemy);
        CheckTargets();
        a_pEnemy->SetActive(TFALSE, TFALSE);
        RemoveFromUpdateList(m_oEnvironmentList, a_pEnemy);
        RemoveFromUpdateList(m_oEnemyListList, a_pEnemy);
        AEntityFactory::ms_pSingleton->RemoveEntity(a_pEnemy);
        m_aFreeLists[a_pEnemy->GetSquad()].PushBack(pNode);
    }
}

void AEnemyManager::ReleaseActiveEnemies(TINT a_iType)
{
    for (EnemyList::Iterator it = m_aActiveLists[a_iType].Begin(); it != m_aActiveLists[a_iType].End();) {
        AEnemyListNode *pNode = it;
        ++it;
        ReleaseEnemy(pNode->m_pEnemy);
    }
}

void AEnemyManager::ResetEnemy(AEnemy *a_pEnemy)
{
    AEnemyBehaviour *pBehaviour = static_cast<AEnemyBehaviour *>(a_pEnemy->GetBehaviour());
    if (pBehaviour->IsLeader()) {
        pBehaviour->SetLeader(TNULL);
        ReplaceLeader(a_pEnemy);
    } else {
        pBehaviour->SetLeader(TNULL);
    }
    pBehaviour->SetSelectedEnemy(TNULL);
    FindAttacker(a_pEnemy, -1);
    FindTarget(a_pEnemy);
}

void AEnemyManager::ReplaceLeader(AEnemy *a_pEnemy)
{
    AEnemyBehaviour *pBehaviour = static_cast<AEnemyBehaviour *>(a_pEnemy->GetBehaviour());
    if (pBehaviour->IsLeader()) {
        TINT iType = a_pEnemy->GetSquad();
        EnemyList::Iterator it = m_aActiveLists[iType].Begin();
        EnemyList::Iterator itEnd = m_aActiveLists[iType].End();
        for (; it != itEnd; ++it)
            static_cast<AEnemyBehaviour *>(it->m_pEnemy->GetBehaviour())->RemoveLeader(a_pEnemy);
        RemoveTarget(a_pEnemy);
    }
}

void AEnemyManager::Tick(TFLOAT a_fDeltaTime)
{
    m_bCanUpdate = TTRUE;
    if (--m_iResortTimer <= 0) {
        m_iResortTimer = 60;
        ResortUpdateLists();
    }

    for (TINT i = 0; i < NUM_TARGETS; i++) {
        if (m_aTargets[i].m_pAttacker) {
            m_aTargets[i].m_pAttacker->m_fTime -= a_fDeltaTime;
            if (m_aTargets[i].m_pAttacker->m_fTime <= 0.0f) {
                m_aTargets[i].m_pAttacker->m_pEnemy->OnAttackTimedOut(m_aTargets[i].m_pTarget);
                m_aTargets[i].m_pAttacker = TNULL;
            }
        }
    }

    UpdateEnvironments(a_fDeltaTime);
    UpdateEnemyList(a_fDeltaTime);
    if (s_oEnemyShowUpdates.GetBool() == TTRUE)
        Unk7F0D62A0();
}

void AEnemyManager::InitEnemyUpdatePool(TINT a_iNumEnemies)
{
    TINT iCount = a_iNumEnemies * 2;
    for (TINT i = 0; i < iCount; i++)
        m_oFreeUpdateNodes.PushBack(new AEnemyUpdateNode());
}

void AEnemyManager::RemoveFromUpdateList(UpdateList &a_rList, AEnemy *a_pEnemy)
{
    UpdateList::Iterator it;
    a_rList.Size();
    AEnemyUpdateNode *pNode = TNULL;
    for (it = a_rList.Begin(); it != a_rList.End();) {
        pNode = it;
        ++it;
        if (pNode->m_pEnemy == a_pEnemy) {
            pNode->Remove();
            break;
        }
    }
    m_oFreeUpdateNodes.PushBack(pNode);
}

void AEnemyManager::UpdateEnvironments(TFLOAT a_fDeltaTime)
{
    if (m_oEnvironmentList.IsEmpty()) {
        m_iEnvironmentTimer = 0;
        return;
    }

    m_iEnvironmentTimer--;
    UpdateList::Iterator it = m_oEnvironmentList.Begin();
    UpdateList::Iterator itEnd = m_oEnvironmentList.End();
    for (; it != itEnd; ++it)
        it->m_fTime += a_fDeltaTime;

    if (m_bCanUpdate && m_iEnvironmentTimer <= 0) {
        AEnemyUpdateNode *pNode = m_oEnvironmentList.PopFront();
        Unk7F0D62A8(TTRUE, 0, pNode);
        pNode->m_pEnemy->GetBehaviour()->UpdateEnvironment();
        pNode->m_fTime = 0.0f;
        PushEnvironmentNode(pNode);
        m_pEnvironmentEnemy = pNode->m_pEnemy;
        m_iEnvironmentTimer = m_pData->m_iEnvironmentFrames;
        m_bCanUpdate = TFALSE;
    }
}

void AEnemyManager::UpdateEnemyList(TFLOAT a_fDeltaTime)
{
    if (m_oEnemyListList.IsEmpty()) {
        m_iEnemyListTimer = 0;
        return;
    }

    AEnemyUpdateNode *pCurrent = TNULL;
    AEnemyUpdateNode *pNode = TNULL;
    for (UpdateList::Iterator it = m_oEnemyListList.Begin(); it != m_oEnemyListList.End();) {
        pCurrent = it;
        ++it;
        pCurrent->m_fTime += a_fDeltaTime;
        // The one whose environment has just been updated.
        if (m_bCanUpdate == TTRUE && m_pEnvironmentEnemy && m_pEnvironmentEnemy == pCurrent->m_pEnemy) {
            pNode = pCurrent;
            pNode->Remove();
            m_pEnvironmentEnemy = TNULL;
        }
    }

    m_iEnemyListTimer--;
    if (m_bCanUpdate) {
        TBOOL bUpdate = TFALSE;
        if (pNode) {
            bUpdate = TTRUE;
        } else if (m_iEnemyListTimer <= 0) {
            bUpdate = TTRUE;
            pNode = m_oEnemyListList.PopFront();
        }
        if (bUpdate == TTRUE) {
            Unk7F0D62A8(TFALSE, 0, pCurrent);
            static_cast<AEnemyBehaviour *>(pNode->m_pEnemy->GetBehaviour())->UpdateEnemyList(pNode->m_fTime);
            pNode->m_fTime = 0.0f;
            PushEnemyListNode(pNode);
            m_iEnemyListTimer = m_pData->m_iEnemyListFrames;
            m_bCanUpdate = TFALSE;
        }
    }
}

void AEnemyManager::PushEnvironmentNode(AEnemyUpdateNode *a_pNode)
{
    m_oEnvironmentList.Push(a_pNode);
    Unk7F0D62A4(1);
}

void AEnemyManager::PushEnemyListNode(AEnemyUpdateNode *a_pNode)
{
    m_oEnemyListList.Push(a_pNode);
    Unk7F0D62A4(0);
}

void AEnemyManager::ResortUpdateLists()
{
    UpdateList oList;
    AEnemyUpdateNode *pNode = TNULL;
    UpdateList::Iterator it;

    for (it = m_oEnvironmentList.Begin(); it != m_oEnvironmentList.End();) {
        pNode = it;
        ++it;
        pNode->Remove();
        oList.Push(pNode);
    }
    while (!oList.IsEmpty())
        m_oEnvironmentList.Push(oList.PopBack());

    for (it = m_oEnemyListList.Begin(); it != m_oEnemyListList.End();) {
        pNode = it;
        ++it;
        pNode->Remove();
        oList.Push(pNode);
    }
    while (!oList.IsEmpty())
        m_oEnemyListList.Push(oList.PopBack());

    Unk7F0D62A4(-1);
}

void AEnemyManager::OnLODChanging(AEnemy *a_pEnemy, TINT a_iLOD)
{
    UpdateList oList;
    AEnemyUpdateNode *pNode = TNULL;
    UpdateList::Iterator it;

    for (it = m_oEnvironmentList.Begin(); it != m_oEnvironmentList.End();) {
        pNode = it;
        ++it;
        if (pNode->m_pEnemy == a_pEnemy) {
            pNode->Remove();
            m_oEnvironmentList.Push(pNode);
            break;
        }
    }
    for (it = m_oEnemyListList.Begin(); it != m_oEnemyListList.End();) {
        pNode = it;
        ++it;
        if (pNode->m_pEnemy == a_pEnemy) {
            pNode->Remove();
            m_oEnemyListList.Push(pNode);
            break;
        }
    }
}

void AEnemyManager::Unk7F0D62A0()
{
}

void AEnemyManager::Unk7F0D62A4(TINT a_iList)
{
}

void AEnemyManager::Unk7F0D62A8(TBOOL a_bEnvironment, TINT a_iUnused, AEnemyUpdateNode *a_pNode)
{
}

void AEnemyManager::SetTarget(AEnemy *a_pEnemy, ABaseEntity *a_pOld, ABaseEntity *a_pNew)
{
    if (a_pOld == a_pNew)
        return;

    CheckTargets();
    if (a_pNew == TNULL) {
        RemoveAttacker(a_pEnemy, a_pOld);
        CheckTargets();
        return;
    }
    if (a_pOld)
        RemoveAttacker(a_pEnemy, a_pOld);

    TINT iTarget;
    if (!HasTarget(a_pNew))
        iTarget = AddTarget(a_pNew);
    else
        iTarget = FindTarget(a_pNew);
    if (iTarget == -1 || FindAttacker(a_pEnemy, iTarget) != TNULL) {
        CheckTargets();
        return;
    }
    if (!m_oFreeAttackers.IsEmpty()) {
        AEnemyAttackerNode *pNode = m_oFreeAttackers.PopBack();
        pNode->m_pEnemy = a_pEnemy;
        pNode->m_fTime = 0.0f;
        pNode->m_vPoint = TVector4::VEC_ZERO;
        pNode->m_vHalfSize = a_pEnemy->GetScaledHalfSize();
        m_aTargets[iTarget].m_oList.PushBack(pNode);
        CheckTargets();
    }
}

void AEnemyManager::RemoveAttacker(AEnemy *a_pEnemy, ABaseEntity *a_pTarget)
{
    CheckTargets();
    if (a_pTarget) {
        TINT iTarget = FindTarget(a_pTarget);
        if (iTarget != -1) {
            StopAttack(a_pEnemy, a_pTarget);
            ReleasePoint(a_pEnemy, a_pTarget);
            AEnemyAttackerNode *pNode = FindAttacker(a_pEnemy, iTarget);
            pNode->Remove();
            m_oFreeAttackers.PushBack(pNode);
            if (m_aTargets[iTarget].m_oList.Size() == 0)
                RemoveTarget(a_pTarget);
            CheckTargets();
        }
    }
}

void AEnemyManager::CheckTargets()
{
    T2DList<AEnemyAttackerNode>::Iterator it;
    for (TINT i = 0; i < NUM_TARGETS; i++) {
        if (m_aTargets[i].m_pTarget) {
            for (it = m_aTargets[i].m_oList.Begin(); it != m_aTargets[i].m_oList.End(); ++it) {
            }
        }
    }
}

void AEnemyManager::OnTargetChanged(AEnemy *a_pEnemy, ABaseEntity *a_pTarget, TBOOL a_bUnused)
{
    SetTarget(a_pEnemy, a_pEnemy->GetBehaviour()->GetSelectedEnemy(), a_pTarget);
}

TINT AEnemyManager::GetNumAttackers(ABaseEntity *a_pTarget, TINT a_iType)
{
    TINT iTarget = FindTarget(a_pTarget);
    if (iTarget == -1)
        return 0;
    if (a_iType == -1)
        return m_aTargets[iTarget].m_oList.Size();

    TINT iCount = 0;
    T2DList<AEnemyAttackerNode>::Iterator it = m_aTargets[iTarget].m_oList.Begin();
    T2DList<AEnemyAttackerNode>::Iterator itEnd = m_aTargets[iTarget].m_oList.End();
    for (; it != itEnd; ++it) {
        if (it->m_pEnemy->GetSquad() == a_iType)
            iCount++;
    }
    return iCount;
}

void AEnemyManager::OnLeaderChanged(AEnemy *a_pEnemy, ABaseEntity *a_pLeader)
{
    ReplaceLeader(a_pEnemy);
    SetTarget(a_pEnemy, static_cast<AEnemyBehaviour *>(a_pEnemy->GetBehaviour())->m_pLeader, a_pLeader);
}

void AEnemyManager::InitAttackerPool(TINT a_iNumEnemies)
{
    TINT iCount = a_iNumEnemies * 2 + 5;
    for (TINT i = 0; i < iCount; i++)
        m_oFreeAttackers.PushBack(new AEnemyAttackerNode());
}

TINT AEnemyManager::AddTarget(ABaseEntity *a_pTarget)
{
    TINT iTarget = FindTarget(TNULL);
    m_aTargets[iTarget].m_pTarget = a_pTarget;
    m_aTargets[iTarget].m_pAttacker = TNULL;
    return iTarget;
}

void AEnemyManager::RemoveTarget(ABaseEntity *a_pTarget)
{
    TINT iTarget = FindTarget(a_pTarget);
    if (iTarget != -1) {
        for (T2DList<AEnemyAttackerNode>::Iterator it = m_aTargets[iTarget].m_oList.Begin(); it != m_aTargets[iTarget].m_oList.End();) {
            AEnemyAttackerNode *pNode = it;
            ++it;
            pNode->Remove();
            m_oFreeAttackers.PushBack(pNode);
        }
        m_aTargets[iTarget].m_pTarget = TNULL;
        m_aTargets[iTarget].m_pAttacker = TNULL;
    }
}

TBOOL AEnemyManager::HasTarget(ABaseEntity *a_pTarget)
{
    return FindTarget(a_pTarget) != -1;
}

TINT AEnemyManager::FindTarget(ABaseEntity *a_pTarget)
{
    for (TINT i = 0; i < NUM_TARGETS; i++) {
        if (a_pTarget == m_aTargets[i].m_pTarget)
            return i;
    }
    return -1;
}

TBOOL AEnemyManager::StartAttack(AEnemy *a_pEnemy, ABaseEntity *a_pTarget)
{
    if (a_pTarget == TNULL)
        a_pTarget = a_pEnemy->GetBehaviour()->GetSelectedEnemy();
    TINT iTarget;
    if (!HasTarget(a_pTarget))
        iTarget = AddTarget(a_pTarget);
    else
        iTarget = FindTarget(a_pTarget);
    if (IsAttackedByOther(a_pEnemy, a_pTarget, iTarget))
        return TFALSE;

    AEnemyAttackerNode *pNode = FindAttacker(a_pEnemy, iTarget);
    pNode->m_fTime = m_pData->m_fMaxAttackTime;
    m_aTargets[iTarget].m_pAttacker = pNode;
    return TTRUE;
}

void AEnemyManager::StopAttack(AEnemy *a_pEnemy, ABaseEntity *a_pTarget)
{
    if (a_pTarget == TNULL) {
        a_pTarget = a_pEnemy->GetBehaviour()->GetSelectedEnemy();
        if (a_pTarget == TNULL)
            return;
    }
    TINT iTarget = FindTarget(a_pTarget);
    AEnemyTarget &rTarget = m_aTargets[iTarget];
    if (rTarget.m_pAttacker && a_pEnemy == rTarget.m_pAttacker->m_pEnemy) {
        FindAttacker(a_pEnemy, iTarget)->m_fTime = 0.0f;
        rTarget.m_pAttacker = TNULL;
    }
}

TFLOAT AEnemyManager::UnkStripped()
{
    return -1.0f;
}

TBOOL AEnemyManager::IsAttackedByOther(AEnemy *a_pEnemy, ABaseEntity *a_pTarget, TINT a_iTarget)
{
    if (a_iTarget == -1) {
        a_iTarget = FindTarget(a_pTarget);
        if (a_iTarget == -1)
            return TFALSE;
    }
    if (m_aTargets[a_iTarget].m_pAttacker == TNULL)
        return TFALSE;
    return a_pEnemy != m_aTargets[a_iTarget].m_pAttacker->m_pEnemy;
}

TBOOL AEnemyManager::TakePoint(AEnemy *a_pEnemy, ABaseEntity *a_pTarget, const TVector4 &a_rcPoint)
{
    TINT iTarget = FindTarget(a_pTarget);
    if (iTarget == -1)
        return TTRUE;

    TVector4 vPoint = a_rcPoint - a_pTarget->GetPosition();
    AEnemyAttackerNode *pNode = FindAttacker(a_pEnemy, iTarget);
    T2DList<AEnemyAttackerNode>::Iterator it = m_aTargets[iTarget].m_oList.Begin();
    T2DList<AEnemyAttackerNode>::Iterator itEnd = m_aTargets[iTarget].m_oList.End();
    for (; it != itEnd; ++it) {
        if (!it->m_vPoint.IsEqual(TVector4::VEC_ZERO) && (AEnemyAttackerNode *)it != pNode && TCollision::AABBvsAABB(it->m_vPoint, it->m_vHalfSize, vPoint, pNode->m_vHalfSize))
            return TFALSE;
    }
    pNode->m_vPoint = vPoint;
    return TTRUE;
}

void AEnemyManager::ReleasePoint(AEnemy *a_pEnemy, ABaseEntity *a_pTarget)
{
    if (a_pTarget == TNULL)
        a_pTarget = a_pEnemy->GetBehaviour()->GetSelectedEnemy();
    AEnemyAttackerNode *pNode = FindAttacker(a_pEnemy, -1);
    if (pNode)
        pNode->m_vPoint = TVector4::VEC_ZERO;
}

AEnemyManager::EnemyList *AEnemyManager::GetActiveList(TINT a_iType)
{
    return &m_aActiveLists[a_iType];
}

TINT AEnemyManager::GetNumActive(TINT a_iType)
{
    if (a_iType == -1) {
        TINT iCount = 0;
        for (TINT i = 0; i < NUM_ENEMY_TYPES; i++)
            iCount += GetNumActive(i);
        return iCount;
    }
    return m_aActiveLists[a_iType].Size();
}

TINT AEnemyManager::GetNumFree(TINT a_iType)
{
    return m_aFreeLists[a_iType].Size();
}

TINT AEnemyManager::GetNumEnemies(TINT a_iType)
{
    return GetNumActive(a_iType) + GetNumFree(a_iType);
}

AEnemyListNode *AEnemyManager::FindEnemyNode(AEnemy *a_pEnemy)
{
    TINT iType = a_pEnemy->GetSquad();
    for (EnemyList::Iterator it = m_aActiveLists[iType].Begin(); it != m_aActiveLists[iType].End(); ++it) {
        if (it->m_pEnemy == a_pEnemy)
            return it;
    }
    return TNULL;
}

AEnemyAttackerNode *AEnemyManager::FindAttacker(AEnemy *a_pEnemy, TINT a_iTarget)
{
    T2DList<AEnemyAttackerNode>::Iterator it;
    T2DList<AEnemyAttackerNode>::Iterator itEnd;
    if (a_iTarget != -1) {
        it = m_aTargets[a_iTarget].m_oList.Begin();
        itEnd = m_aTargets[a_iTarget].m_oList.End();
        for (; it != itEnd; ++it) {
            if (it->m_pEnemy == a_pEnemy)
                return it;
        }
    } else {
        for (TINT i = 0; i < NUM_TARGETS; i++) {
            it = m_aTargets[i].m_oList.Begin();
            itEnd = m_aTargets[i].m_oList.End();
            for (; it != itEnd; ++it) {
                if (it->m_pEnemy == a_pEnemy)
                    return it;
            }
        }
    }
    return TNULL;
}

void AEnemyManager::PauseForCutscene(TBOOL a_bPause)
{
    if (m_bPaused == a_bPause)
        return;

    m_bPaused = a_bPause;
    AEnemyBehaviour::PauseForCutscene(a_bPause);
    if (m_bPaused) {
        for (TINT i = 0; i < NUM_ENEMY_TYPES; i++) {
            for (EnemyList::Iterator it = m_aActiveLists[i].Begin(); it != m_aActiveLists[i].End(); ++it)
                it->m_pEnemy->GetBehaviour()->SetSelectedEnemy(TNULL);
        }
    }
}
