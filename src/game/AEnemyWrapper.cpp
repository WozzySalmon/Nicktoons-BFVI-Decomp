// Unit 0x7F0E7890-0x7F0E7CCC: AEnemyWrapper, a place in the level where an enemy comes from.
#include <new>
#include "game/AEnemyWrapper.h"
#include "game/AEntityParams.h"
#include "game/AWaypointData.h"
#include "game/AEnemyManager.h"

TClass *AEnemyWrapper::GetClass() const { return &ms_oClass; }
TObject *AEnemyWrapper::CreateTObject() { return (TObject *)new AEnemyWrapper(); }
TObject *AEnemyWrapper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AEnemyWrapper(); }
void AEnemyWrapper::InitialiseClass() {}
void AEnemyWrapper::DeinitialiseClass() {}
TClass AEnemyWrapper::ms_oClass("AEnemyWrapper", &ABaseEntity::ms_oClass, AEnemyWrapper::CreateTObject, AEnemyWrapper::CreateTObjectInPlace,
                       AEnemyWrapper::InitialiseClass, AEnemyWrapper::DeinitialiseClass, 0x10000,
                       sizeof(AEnemyWrapper), 16);

AEnemyWrapper::AEnemyWrapper()
    : m_iEnemyType(-1), m_bStartHidden(TFALSE), m_iLink(-1), m_pPath(TNULL), m_iPathPoint(-1)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_EnemyWrapper;
    SetHash(0);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
}

AEnemyWrapper::~AEnemyWrapper() {}

void AEnemyWrapper::ProcessParams(AEntityParams *a_pProperties)
{
    ABaseEntity::ProcessParams(a_pProperties);
    TINT iType;
    a_pProperties->GetValue(&iType, "EnemyType");
    m_iEnemyType = iType;
    a_pProperties->GetBoolValue(&m_bStartHidden, "StartHidden");
    if (a_pProperties->m_iPairCount > 0) {
        m_pPath = &g_pWaypointData->GetPath(a_pProperties->m_pPairs[0].m_iPath);
        m_iPathPoint = a_pProperties->m_pPairs[0].m_iPoint;
    }
    if (a_pProperties->m_iNumLinks > 0)
        m_iLink = a_pProperties->m_piLinks[0];
}

AEnemy *AEnemyWrapper::SpawnEnemy(TINT a_iPickupType, TINT a_iPickupCount, AWaypointDataPath *a_pPath)
{
    TVector4 vPosition = GetPosition();
    if (a_pPath) {
        vPosition = a_pPath->GetPoint(a_pPath->FindStart()).m_pNode->m_vPosition;
        m_pPath = a_pPath;
        m_iPathPoint = a_pPath->FindStart();
    }
    TVector4 vFacing = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
    vFacing.w = 1.0f;
    return (AEnemy *)AEnemyManager::ms_pSingleton->CreateEnemy(m_iEnemyType, vPosition, vFacing, a_iPickupType, a_iPickupCount, m_bStartHidden, m_iLink,
                                               m_pPath, m_iPathPoint);
}

TFLOAT AEnemyWrapper::UnkStripped() { return -1.0f; }
