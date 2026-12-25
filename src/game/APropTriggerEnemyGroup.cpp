// Unit 0x7F129480-0x7F12A6A4: APropTriggerEnemyGroup (OpenToshi's is a later version).
#include <new>
#include "game/ACharEntity.h"
#include "game/AEnemy.h"
#include "game/AEnemyWrapper.h"
#include "game/AEntityIOPacket.h"
#include "game/APropTriggerEnemyGroup.h"
#include "game/ARandom.h"
#include "game/AEntityParams.h"
#include "game/AEntityFactory.h"
#include "game/AEnemyManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator g_oGlobalAllocator;

template <> void T2DynamicVector<APropTriggerEnemyGroup::EnemyInfo>::Clear();

TClass *APropTriggerEnemyGroup::GetClass() const { return &ms_oClass; }
TObject *APropTriggerEnemyGroup::CreateTObject() { return (TObject *)new APropTriggerEnemyGroup(); }
TObject *APropTriggerEnemyGroup::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerEnemyGroup(); }
void APropTriggerEnemyGroup::InitialiseClass() {}
void APropTriggerEnemyGroup::DeinitialiseClass() {}
TClass APropTriggerEnemyGroup::ms_oClass("APropTriggerEnemyGroup", &APropTrigger::ms_oClass, APropTriggerEnemyGroup::CreateTObject, APropTriggerEnemyGroup::CreateTObjectInPlace,
                       APropTriggerEnemyGroup::InitialiseClass, APropTriggerEnemyGroup::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerEnemyGroup), 16);

APropTriggerEnemyGroup::APropTriggerEnemyGroup()
    : m_eState(TRIGGERSTATE_Idle), m_iNumEnemies(0), m_iEnemyToSpawn(0), m_fSpawnTimer(0.01f), m_fConstantDelayTime(1.0f),
      m_oEnemyInfos(&g_oGlobalAllocator, 10, 10), m_iNumWaves(1), m_iCurrentWave(0), m_bSpawnOnTriggerOnly(TFALSE), m_iSpawnCount(1),
      m_fWaveDelay(0.0f), m_fWaveTimer(0.0f), m_bNoSpawn(TFALSE), m_iPickupType(0), m_iPickupCount(1), m_fPickupChance(0.5f),
      m_fHealthChance(0.5f)
{
}

APropTriggerEnemyGroup::~APropTriggerEnemyGroup() { m_oEnemyInfos.Clear(); }

void APropTriggerEnemyGroup::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_iNumWaves, "EnemyWavesCount");
    a_pProperties->GetValue(&m_fConstantDelayTime, "ConstantDelayTime");
    a_pProperties->GetValue(&m_fWaveDelay, "Delay");
    m_fWaveTimer = m_fWaveDelay;
    a_pProperties->GetBoolValue(&m_bSpawnOnTriggerOnly, "SpawnOnTriggerOnly");
    TINT iPickupType;
    a_pProperties->GetValue(&iPickupType, "PickupType");
    m_iPickupType = iPickupType;
    a_pProperties->GetValue(&m_iPickupCount, "PickupCount");
    a_pProperties->GetValue(&m_fPickupChance, "PickupChance");
    a_pProperties->GetValue(&m_fHealthChance, "HealthChance");
    // A negative chance takes the type's.
    if (m_fPickupChance < 0.0f)
        m_fPickupChance = ((TFLOAT *)GetTypeData())[1];
    if (m_fHealthChance < 0.0f)
        m_fHealthChance = ((TFLOAT *)GetTypeData())[2];
}

void APropTriggerEnemyGroup::PostCreate()
{
    APropTrigger::PostCreate();
    TINT i = 0;
    for (List::Iterator it = m_oList.Begin(); it != m_oList.End(); i++, it++) {
        ABaseEntity *pTarget = it->m_pEntity;
        if (pTarget->IsFlagged(AEntityFlags::FLAG_EnemyWrapper))
            AddEnemyInfo(i, ((AEnemyWrapper *)pTarget)->m_iEnemyType, pTarget->GetPosition());
    }
    ReserveEnemies();
}

void APropTriggerEnemyGroup::AddEnemyInfo(TINT a_iTarget, TINT a_iEnemyType, const TVector4 &a_rcPosition)
{
    EnemyInfo oInfo;
    oInfo.m_iTarget = a_iTarget;
    oInfo.m_iEnemyType = a_iEnemyType;
    oInfo.m_vPosition = a_rcPosition;
    m_oEnemyInfos.PushBack(oInfo);
    m_iNumEnemies++;
}

void APropTriggerEnemyGroup::Tick(TFLOAT a_fDeltaTime)
{
    APropTrigger::Tick(a_fDeltaTime);
    if (m_eState == TRIGGERSTATE_Spawn) {
        if (!m_bNoSpawn)
            SpawnEnemyGroup(a_fDeltaTime);
    } else if (m_eState == TRIGGERSTATE_Spawned) {
        TBOOL bAllDead = TTRUE;
        for (TINT i = 0; i < MAX_SPAWNED; i++) {
            if (m_aSpawned[i].m_pEnemy) {
                if (m_aSpawned[i].m_pEnemy->HasEnemyFlag(AEnemy::ENEMYFLAG_Active) == TTRUE) {
                    bAllDead = TFALSE;
                } else {
                    m_aSpawned[i].m_pInfo->m_eState = EnemyInfo::STATE_Dead;
                    AEnemyManager::ms_pSingleton->ReleaseEnemy((AEnemy *)m_aSpawned[i].m_pEnemy);
                    m_aSpawned[i].m_pEnemy->SetTrigger(TNULL);
                    m_aSpawned[i].m_pEnemy = TNULL;
                }
            } else if (m_aSpawned[i].m_pInfo) {
                if (m_aSpawned[i].m_pInfo->m_eState == EnemyInfo::STATE_Suicider) {
                    bAllDead = TFALSE;
                } else if (m_aSpawned[i].m_pInfo->m_eState == EnemyInfo::STATE_Waiting) {
                    SpawnEnemy(m_aSpawned[i], m_aSpawned[i].m_pInfo);
                    bAllDead = TFALSE;
                }
            }
        }
        if (bAllDead == TTRUE)
            SpawnGroupAllDeadUpdate(a_fDeltaTime);
    } else if (m_eState == TRIGGERSTATE_Delay) {
        if (AbleToSpawn(a_fDeltaTime) == TTRUE) {
            if (m_bSpawnOnTriggerOnly)
                m_eState = TRIGGERSTATE_Idle;
            else
                m_eState = TRIGGERSTATE_Spawn;
        }
    }
}

void APropTriggerEnemyGroup::ReleaseEnemy(AEnemy *a_pEnemy)
{
    for (TINT i = 0; i < MAX_SPAWNED; i++) {
        if (m_aSpawned[i].m_pEnemy == a_pEnemy) {
            m_aSpawned[i].m_pInfo->m_eState = EnemyInfo::STATE_Dead;
            AEnemyManager::ms_pSingleton->ReleaseEnemy((AEnemy *)m_aSpawned[i].m_pEnemy);
            m_aSpawned[i].m_pEnemy->SetTrigger(TNULL);
            m_aSpawned[i].m_pEnemy = TNULL;
            break;
        }
    }
}

void APropTriggerEnemyGroup::SpawnGroupAllDeadUpdate(TFLOAT a_fDeltaTime)
{
    if (AbleToSpawn(a_fDeltaTime) == TTRUE) {
        if (m_bSpawnOnTriggerOnly)
            m_eState = TRIGGERSTATE_Idle;
        else
            m_eState = TRIGGERSTATE_Spawn;
    } else {
        m_eState = TRIGGERSTATE_Delay;
    }
    if (m_iNumWaves == 0) {
        TriggerAllTargets(this);
    } else {
        m_iCurrentWave++;
        if (m_iCurrentWave >= m_iNumWaves && !m_bSpawnOnTriggerOnly) {
            m_eState = TRIGGERSTATE_Finished;
            TriggerAllTargets(this);
            m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
            m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
        }
    }
}

TBOOL APropTriggerEnemyGroup::AbleToSpawn(TFLOAT a_fDeltaTime)
{
    m_fWaveTimer -= a_fDeltaTime;
    if (m_fWaveTimer > 0.0f)
        return TFALSE;
        m_fWaveTimer = m_fWaveDelay;
    return TTRUE;
}

void APropTriggerEnemyGroup::SpawnEnemyGroup(TFLOAT a_fDeltaTime)
{
    m_fSpawnTimer -= a_fDeltaTime;
    if (m_fSpawnTimer <= 0.0f) {
        m_fSpawnTimer = m_fConstantDelayTime / m_iSpawnCount;
        m_iSpawnCount++;
        if (m_oEnemyInfos.Size()) {
            EnemyInfo &rInfo = m_oEnemyInfos[m_iEnemyToSpawn];
            if (rInfo.m_eState != EnemyInfo::STATE_Spawned && (!m_bTriggerOnce || m_iCurrentWave < m_iNumWaves || m_iNumWaves == 0))
                SpawnEnemy(m_aSpawned[m_iEnemyToSpawn], &rInfo);
            m_iEnemyToSpawn++;
            if (m_iEnemyToSpawn >= m_iNumEnemies) {
                m_eState = TRIGGERSTATE_Spawned;
                m_fSpawnTimer = 0.01f;
                m_iSpawnCount = 1;
                m_iEnemyToSpawn = 0;
            }
        }
    }
}

void APropTriggerEnemyGroup::SpawnEnemy(SpawnedEnemy &a_rSpawned, EnemyInfo *a_pInfo)
{
    AEnemyWrapper *pWrapper = (AEnemyWrapper *)GetEntityTarget(a_pInfo->m_iTarget);
    TINT iPickupType;
    TINT iPickupCount;
    GetPickupAttribs(iPickupType, iPickupCount);
    a_rSpawned.m_pEnemy = pWrapper->SpawnEnemy(iPickupType, iPickupCount, a_pInfo->m_pPath);
    if (!a_rSpawned.m_pInfo)
        a_rSpawned.m_pInfo = a_pInfo;
    if (a_rSpawned.m_pEnemy) {
        a_rSpawned.m_pInfo->m_eState = EnemyInfo::STATE_Spawned;
        a_rSpawned.m_pEnemy->SetTrigger(this);
    } else {
        a_rSpawned.m_pInfo->m_eState = EnemyInfo::STATE_Waiting;
    }
}

void APropTriggerEnemyGroup::FlagEnemyAsSuicider(AEnemy *a_pEnemy)
{
    for (TINT i = 0; i < MAX_SPAWNED; i++) {
        if (m_aSpawned[i].m_pEnemy == a_pEnemy) {
            m_aSpawned[i].m_pInfo->m_eState = EnemyInfo::STATE_Suicider;
            AEnemyManager::ms_pSingleton->ReleaseEnemy((AEnemy *)m_aSpawned[i].m_pEnemy);
            m_aSpawned[i].m_pEnemy->SetTrigger(TNULL);
            m_aSpawned[i].m_pEnemy = TNULL;
            break;
        }
    }
}

// How many enemies of each type the group has: cleared when it is made (the
// original clears it through its own pointer). The name is a guess.
struct AEnemyTypeCounts {
    AEnemyTypeCounts() { TUtil::MemClear(m_aiCounts, sizeof(m_aiCounts)); }
    TINT &operator[](TINT a_iType) { return m_aiCounts[a_iType]; }

    TINT m_aiCounts[APropTriggerEnemyGroup::NUM_ENEMYTYPES];
};

void APropTriggerEnemyGroup::ReserveEnemies()
{
    AEnemyTypeCounts oCounts;
    for (TINT i = 0; i < m_oEnemyInfos.Size(); i++)
        oCounts[m_oEnemyInfos.At(i).m_iEnemyType]++;
    for (TINT i = 0; i < NUM_ENEMYTYPES; i++) {
        TINT iCount = oCounts[i];
        if (iCount > 0)
            AEntityFactory::ms_pSingleton->AddEnemyCount(i, iCount + 4, TFALSE);
    }
}

inline void APropTriggerEnemyGroup::ReleaseAllEnemies()
{
    for (TINT i = 0; i < MAX_SPAWNED; i++) {
        if (m_aSpawned[i].m_pEnemy) {
            m_aSpawned[i].m_pInfo->m_eState = EnemyInfo::STATE_Dead;
            AEnemyManager::ms_pSingleton->ReleaseEnemy((AEnemy *)m_aSpawned[i].m_pEnemy);
            m_aSpawned[i].m_pEnemy->SetTrigger(TNULL);
            m_aSpawned[i].m_pEnemy = TNULL;
        }
    }
}

void APropTriggerEnemyGroup::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_TurnOff) {
        m_bNoSpawn = TTRUE;
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EnemyTimedOut) {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        FlagEnemyAsSuicider((AEnemy *)a_pCaller);
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone) {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        if (m_eState != TRIGGERSTATE_Idle)
            ReleaseAllEnemies();
        m_iCurrentWave = m_iNumWaves;
        SpawnGroupAllDeadUpdate(0.0f);
        return;
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        if (m_eState != TRIGGERSTATE_Idle)
            ReleaseAllEnemies();
        m_iCurrentWave = 0;
        Untrigger();
        m_bTriggered = TFALSE;
        m_eState = TRIGGERSTATE_Idle;
        return;
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
        if (m_bNoSpawn == TTRUE)
            return;
    }
    APropTrigger::HandleEntityIO(a_pCaller, a_rcPacket);
}

void APropTriggerEnemyGroup::Trigger()
{
    if ((m_iCurrentWave < m_iNumWaves || m_iNumWaves == 0 || m_bSpawnOnTriggerOnly) && m_eState == TRIGGERSTATE_Idle)
        m_eState = TRIGGERSTATE_Spawn;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
}

TBOOL APropTriggerEnemyGroup::CanObjectTrigger(TObject *a_pObject)
{
    TBOOL bCanTrigger = APropTrigger::CanObjectTrigger(a_pObject);
    // Only the player that is played, not the other one.
    if (bCanTrigger && a_pObject->IsA(&ACharEntity::ms_oClass))
        bCanTrigger = ((ACharEntity *)a_pObject)->m_bHuman;
    return bCanTrigger;
}

void APropTriggerEnemyGroup::GetPickupAttribs(TINT &a_riType, TINT &a_riCount)
{
    a_riCount = ARandom::GetSingleton()->m_oRandom.GetFloat() <= m_fPickupChance ? m_iPickupCount : 0;
    a_riType = a_riCount && ARandom::GetSingleton()->m_oRandom.GetFloat() <= m_fHealthChance ? 14 : 15;
}

// Written out only for its place in the file: the original has the template's
// copy before EnemyInfo's copy constructor (which the compiler made itself).
template <>
void T2DynamicVector<APropTriggerEnemyGroup::EnemyInfo>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((APropTriggerEnemyGroup::EnemyInfo *)m_poElements + i)->~EnemyInfo();
    m_iNumElements = 0;
}

APropTriggerEnemyGroup::EnemyInfo::EnemyInfo(const EnemyInfo &a_rcOther)
    : m_iTarget(a_rcOther.m_iTarget), m_iEnemyType(a_rcOther.m_iEnemyType), m_vPosition(a_rcOther.m_vPosition),
      m_qRotation(a_rcOther.m_qRotation), m_uiUnused30(a_rcOther.m_uiUnused30), m_strUnused34(a_rcOther.m_strUnused34), m_iUnused38(a_rcOther.m_iUnused38),
      m_eState(a_rcOther.m_eState), m_pPath(a_rcOther.m_pPath)
{
}

template void T2DynamicVector<APropTriggerEnemyGroup::EnemyInfo>::PushBack(const APropTriggerEnemyGroup::EnemyInfo &a_rItem);
template TINT T2DynamicVector<APropTriggerEnemyGroup::EnemyInfo>::Size() const;

TFLOAT APropTriggerEnemyGroup::UnkStripped() { return -1.0f; }
