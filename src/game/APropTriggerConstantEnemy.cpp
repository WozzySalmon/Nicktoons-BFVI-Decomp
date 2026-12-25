// Unit 0x7F137578-0x7F137E34: APropTriggerConstantEnemy, enemies that a generator keeps firing into the level.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/APropGenerator.h"
#include "game/APropTriggerConstantEnemy.h"
#include "game/ARandom.h"
#include "game/AEntityParams.h"
#include "game/AWaypointData.h"
#include "game/AEnemyTypes.h"

TClass *APropTriggerConstantEnemy::GetClass() const { return &ms_oClass; }
TObject *APropTriggerConstantEnemy::CreateTObject() { return (TObject *)new APropTriggerConstantEnemy(); }
TObject *APropTriggerConstantEnemy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerConstantEnemy(); }
void APropTriggerConstantEnemy::InitialiseClass() {}
void APropTriggerConstantEnemy::DeinitialiseClass() {}
TClass APropTriggerConstantEnemy::ms_oClass("APropTriggerConstantEnemy", &APropTriggerEnemyGroup::ms_oClass, APropTriggerConstantEnemy::CreateTObject, APropTriggerConstantEnemy::CreateTObjectInPlace,
                       APropTriggerConstantEnemy::InitialiseClass, APropTriggerConstantEnemy::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerConstantEnemy), 16);

APropTriggerConstantEnemy::APropTriggerConstantEnemy()
    : m_iNumAlive(0), m_iNumPaths(0), m_pGenerator(TNULL), m_iNumFreePaths(0)
{
}

APropTriggerConstantEnemy::~APropTriggerConstantEnemy() {}

void APropTriggerConstantEnemy::ProcessParams(AEntityParams *a_pProperties)
{
    APropTriggerEnemyGroup::ProcessParams(a_pProperties);
    if (a_pProperties->m_iPairCount > 0) {
        m_iNumPaths = a_pProperties->m_iPairCount;
        for (TINT i = 0; i < a_pProperties->m_iPairCount; i++)
            m_aiPaths[i] = a_pProperties->m_pPairs[i].m_iPath;
    }
}

inline TINT APropTriggerConstantEnemy::GetEnemyType(TINT a_iEnemy) { return m_oEnemyInfos[a_iEnemy].m_iEnemyType; }
inline TINT APropTriggerConstantEnemy::GetEnemyKind()
{
    TINT iKind = -2;
    for (TINT i = 0; i < m_iNumEnemies; i++) {
        if (GetEnemyType(i) == ENEMYTYPE_CrustyArmoured)
            iKind = iKind == -2 || iKind == 0 ? 0 : -1;
        else if (GetEnemyType(i) == ENEMYTYPE_OozeSandGrunt || GetEnemyType(i) == ENEMYTYPE_SandGruntMelee || GetEnemyType(i) == ENEMYTYPE_SandGruntMissile || GetEnemyType(i) == ENEMYTYPE_SandMonster)
            iKind = iKind == -2 || iKind == 2 ? 2 : -1;
        else if (GetEnemyType(i) == ENEMYTYPE_TurfGruntMelee || GetEnemyType(i) == ENEMYTYPE_OozeTurfGrunt)
            iKind = iKind == -2 || iKind == 1 ? 1 : -1;
        else if (GetEnemyType(i) == ENEMYTYPE_RockMonster || GetEnemyType(i) == ENEMYTYPE_VolcanicGruntMelee || GetEnemyType(i) == ENEMYTYPE_VolcanicGruntMissile)
            iKind = iKind == -2 || iKind == 3 ? 3 : -1;
        if (iKind == -2 || iKind == -1)
            break;
    }
    return iKind;
}

void APropTriggerConstantEnemy::PostCreate()
{
    APropTriggerEnemyGroup::PostCreate();
    for (List::Iterator it = m_oList.Begin(); it != m_oList.End(); it++) {
        if (it->m_pEntity->IsA(&APropGenerator::ms_oClass)) {
            m_pGenerator = (APropGenerator *)it->m_pEntity;
            m_pGenerator->m_pTrigger = this;
            break;
        }
    }
    if (m_pGenerator)
        m_pGenerator->m_iDemolitionIndex = GetEnemyKind();
}

void APropTriggerConstantEnemy::Tick(TFLOAT a_fDeltaTime)
{
    APropTrigger::Tick(a_fDeltaTime);
    if (m_eState == TRIGGERSTATE_Spawn && (!m_pGenerator || m_pGenerator->IsWorking())) {
        m_fSpawnTimer -= a_fDeltaTime;
        if (m_fSpawnTimer <= 0.0f) {
            m_fSpawnTimer = m_fConstantDelayTime;
            if (m_iNumAlive < m_iNumEnemies && m_oEnemyInfos.Size()) {
                for (TINT i = 0; i < m_iNumEnemies; i++) {
                    EnemyInfo &rInfo = m_oEnemyInfos[i];
                    if (rInfo.m_eState != EnemyInfo::STATE_Spawned && rInfo.m_eState != EnemyInfo::STATE_Fired) {
                        m_iEnemyToSpawn = i;
                        AWaypointDataPath *pPath = PickPath();
                        AWaypointDataPoint &rStart = pPath->GetPoint(pPath->FindStart());
                        rInfo.m_vPosition = rStart.m_pNode->m_vPosition;
                        rInfo.m_pPath = pPath;
                        rInfo.m_eState = EnemyInfo::STATE_Fired;
                        TVector4 vTarget = rStart.m_pNode->m_vPosition;
                        m_pGenerator->Fire(vTarget);
                        break;
                    }
                }
            }
        }
    }
}

AWaypointDataPath *APropTriggerConstantEnemy::PickPath()
{
    if (m_iNumPaths <= 0)
        return TNULL;
    if (m_iNumFreePaths <= 0) {
        m_iNumFreePaths = m_iNumPaths;
        for (TINT i = 0; i < m_iNumFreePaths; i++)
            m_abPathUsed[i] = TFALSE;
    }
    TINT iPick = ARandom::GetSingleton()->m_oRandom.GetInt(m_iNumFreePaths);
    TINT iFree = 0;
    for (TINT i = 0; i < m_iNumPaths; i++) {
        if (!m_abPathUsed[i]) {
            if (iFree == iPick) {
                m_iNumFreePaths--;
                m_abPathUsed[i] = TTRUE;
                return &g_pWaypointData->GetPath(m_aiPaths[i]);
            }
            iFree++;
        }
    }
    return TNULL;
}

void APropTriggerConstantEnemy::ReleaseEnemy(AEnemy *a_pEnemy)
{
    APropTriggerEnemyGroup::ReleaseEnemy(a_pEnemy);
    m_iNumAlive--;
}

void APropTriggerConstantEnemy::OnLanded(const TVector4 &a_rcPosition)
{
    for (TINT i = 0; i < m_iNumEnemies; i++) {
        EnemyInfo &rInfo = m_oEnemyInfos[i];
        if (rInfo.m_vPosition.IsEqual(a_rcPosition) && rInfo.m_eState == EnemyInfo::STATE_Fired) {
            SpawnEnemy(m_aSpawned[i], &m_oEnemyInfos[i]);
            m_iNumAlive++;
            break;
        }
    }
}

void APropTriggerConstantEnemy::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    APropTriggerEnemyGroup::HandleEntityIO(a_pCaller, a_rcPacket);
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_TurnOff) {
        m_eState = TRIGGERSTATE_Finished;
        TriggerAllTargets(this);
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        m_iNumAlive = 0;
        if (m_pGenerator)
            m_pGenerator->HandleEntityIO(this, a_rcPacket);
    }
}

void APropTriggerConstantEnemy::Trigger()
{
    if (m_eState == TRIGGERSTATE_Idle)
        m_eState = TRIGGERSTATE_Spawn;
}

TFLOAT APropTriggerConstantEnemy::UnkStripped() { return -1.0f; }
