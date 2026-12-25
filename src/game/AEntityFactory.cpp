// Unit 0x7F0C50AC-0x7F0C6230: the entity system (include/game/AEntityFactory.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/ABaseEntity.h"
#include "game/APlayerEntity.h"
#include "game/AStaticCVars.h"
#include "game/AEntityData.h"
#include "game/AEntityFactory.h"
#include "game/AEntityHash.h"
#include "game/AEnemyManager.h"
#include "game/APlayerManager.h"
#include "game/TResetMonitor.h"
#include "game/AEntityFramework.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TTRB.h"

AEntityFactory *AEntityFactory::ms_pSingleton = TNULL;

extern T2GlobalAllocator g_oGlobalAllocator;

// Prepares what an enemy of this kind needs.
void GetEnemyClass_(TINT a_iKind) __asm__("GetEnemyClass__Fi");

AEntityFactory::AEntityFactory()
    : m_oTypes(-1), m_oEnemyCounts(&g_oGlobalAllocator), m_iFlagsCount(0)
{
    m_pFlags = (AEntityFlags *)TMemalign(16, MAX_ENTITIES * sizeof(AEntityFlags));
}

AEntityFactory::~AEntityFactory()
{
    m_oEnemyCounts.Clear();
    while (!m_oEntities.IsEmpty())
        DestroyEntity(m_oEntities.Back());
    for (TINT i = 0; i < m_oTypes.Count(); i++)
        delete m_oTypes.AtUnsafe(i);
    m_oTypes.Reset();
    TFree(m_pFlags);
}

ABaseEntity *AEntityFactory::CreateEntity(const TCHAR *a_szName)
{
    TString8 strPath("data/entities/");
    strPath += a_szName;
    AEntityTypeData *pType = AddPrecachedTypeData(strPath.GetBuffer());
    ABaseEntity *pEntity = (ABaseEntity *)pType->m_pClass->CreateObject();
    pEntity->m_pTypeData = pType;
    pEntity->Create();
    pEntity->OnDataLoad();
    AddEntity(pEntity);
    AEntityHash::ms_pSingleton->Add(pEntity, 0);
    return pEntity;
}

void AEntityFactory::AddEntity(ABaseEntity *a_pEntity)
{
    m_oEntities.PushBack(a_pEntity);
    if (m_oOctree.IsReady() == TTRUE)
        m_oOctree.Insert(a_pEntity);
    // DEADCODE: nothing reads bFound (an assert's, probably). Its 0 is what the
    // original's first test and first store use (RemoveEntity).
    TBOOL bFound = TFALSE;
    for (TINT i = 0; i < m_iFlagsCount; i++) {
        if (m_pFlags[i].m_pOwner == a_pEntity) {
            m_pFlags[i].m_iUsed = TTRUE;
            bFound = TTRUE;
            break;
        }
    }
}

void AEntityFactory::RemoveEntity(ABaseEntity *a_pEntity)
{
    if (m_oOctree.IsReady() == TTRUE)
        m_oOctree.Remove(a_pEntity);
    a_pEntity->Remove();
    // DEADCODE: nothing reads bFound, as above.
    TBOOL bFound = TFALSE;
    for (TINT i = 0; i < m_iFlagsCount; i++) {
        if (m_pFlags[i].m_pOwner == a_pEntity) {
            m_pFlags[i].m_iUsed = TFALSE;
            bFound = TTRUE;
            break;
        }
    }
}

void AEntityFactory::DestroyEntity(ABaseEntity *a_pEntity)
{
    RemoveEntity(a_pEntity);
    a_pEntity->Destroy();
    delete a_pEntity;
}

void AEntityFactory::DestroyAllEntities()
{
    while (!m_oEntities.IsEmpty())
        DestroyEntity(m_oEntities.Back());
}

void AEntityFactory::Tick(TFLOAT a_fDelta, TUINT a_uiFlags)
{
    UpdateEntitiesLOD();
    AEntityFramework::PreTick();
    AEntityHash *pGrid = AEntityHash::ms_pSingleton;
    for (TINT i = 0; i < m_iFlagsCount; i++) {
        AEntityFlags &rFlags = GetEntityFlags(m_pFlags, i);
        if (!rFlags.m_iUsed)
            continue;
        ABaseEntity *pEntity = rFlags.m_pOwner;
        if ((a_uiFlags & 1) && !(rFlags.m_uFlags & AEntityFlags::FLAG_Pickup))
            continue;
        if (!(rFlags.m_uFlags & AEntityFlags::FLAG_LODDone)) {
            if (!(rFlags.m_uFlags & AEntityFlags::LOD_Low))
                pEntity->OnLODChanging(AEntityFlags::LOD_Low);
            rFlags.m_uFlags = (rFlags.m_uFlags & ~AEntityFlags::LOD_Mask) | AEntityFlags::LOD_Low | AEntityFlags::FLAG_LODDone;
        }
        if (rFlags.m_uFlags & (AEntityFlags::FLAG_AlwaysUpdate | AEntityFlags::LOD_Medium | AEntityFlags::LOD_High)) {
            if (!(rFlags.m_uFlags & AEntityFlags::FLAG_Asleep))
                pEntity->Tick(a_fDelta);
            if (pEntity->IsFlagged(AEntityFlags::FLAG_Hashed) && pEntity->IsFlagged(AEntityFlags::FLAG_Moved))
                pGrid->Add(pEntity, 0);
        }
    }
    if (AStaticCVars::cvEntityOctTree.GetBool() == TTRUE)
        m_oOctree.DebugDraw();
}

void AEntityFactory::PreRenderUpdate()
{
    AEntityFlags *pFlags = m_pFlags;
    for (TINT i = 0; i < m_iFlagsCount; i++) {
        if (pFlags[i].m_iUsed) {
            if (pFlags[i].m_uFlags & AEntityFlags::LOD_High)
                pFlags[i].m_pOwner->PreRenderUpdate();
            if (pFlags[i].m_uFlags & AEntityFlags::FLAG_Moved)
                m_oOctree.Update(pFlags[i].m_pOwner);
            pFlags[i].m_uFlags &= ~(AEntityFlags::FLAG_LODDone | AEntityFlags::FLAG_Moved);
        }
    }
}

AEntityTypeData *AEntityFactory::AddPrecachedTypeData(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_oTypes.Count(); i++) {
        if (m_oTypes.AtUnsafe(i)->m_strName.CompareNoCase(a_szName, -1) == 0)
            return m_oTypes.AtUnsafe(i);
    }
    return AddTypeData(a_szName, AEntityData::ms_pSingleton->GetEntityData(a_szName));
}

AEntityTypeData *AEntityFactory::AddTypeData(const TCHAR *a_szName, TTRB *a_pTRB)
{
    AEntityTypeData *pType = new AEntityTypeData();
    pType->m_strName = a_szName;
    pType->m_pTRB = a_pTRB;
    pType->m_pMain = a_pTRB->GetSymbolAddress("Main");
    pType->m_pClass = TClass::Find(*(const TCHAR **)pType->m_pTRB->GetSymbolAddress("Main"), &ABaseEntity::ms_oClass);
    m_oTypes.Push(pType);
    return pType;
}

void AEntityFactory::SetAllUnitTimeStamps(TUINT a_uiSearch)
{
    T2DList<ABaseEntity>::Iterator it = m_oEntities.Begin();
    T2DList<ABaseEntity>::Iterator itEnd = m_oEntities.End();
    for (; it != itEnd; ++it)
        it->m_uiSearch = a_uiSearch;
}

void AEntityFactory::SendReset()
{
    T2DList<ABaseEntity>::Iterator it = m_oEntities.Begin();
    T2DList<ABaseEntity>::Iterator itEnd = m_oEntities.End();
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Reset, TNULL);
    for (; it != itEnd; ++it)
        it->HandleEntityIO(TNULL, oPacket);
}

void AEntityFactory::AddEnemyCount(TINT a_iKind, TINT a_iCount, TBOOL a_bAdd)
{
    EnemyCounts::Iterator it;
    it = m_oEnemyCounts.Find(a_iKind);
    if (it != m_oEnemyCounts.End()) {
        if (a_bAdd)
            it->m_Second.Add(a_iCount);
        else
            it->m_Second.Need(a_iCount);
        it->m_Second.AddTotal(a_iCount);
    } else {
        AEnemyCount oCount;
        oCount.m_iCount = a_iCount;
        oCount.m_iTotal = a_iCount;
        m_oEnemyCounts.Insert(a_iKind, oCount);
    }
}

void AEntityFactory::CreatePools()
{
    EnemyCounts::Iterator it;
    TINT iCount = 0;
    EnemyCounts::Iterator itEnd = m_oEnemyCounts.End();
    AEnemyManager *pManager = AEnemyManager::ms_pSingleton;
    for (it = m_oEnemyCounts.Begin(); it != itEnd; ++it) {
        TResetMonitor::ms_pSingleton->ExitOnReset(1);
        GetEnemyClass_(it->m_First);
        iCount += it->m_Second.m_iCount;
        pManager->InitEnemyPool(it->m_First, it->m_Second.m_iCount);
        TResetMonitor::ms_pSingleton->ExitOnReset(1);
    }
    m_oEnemyCounts.Clear();
    pManager->InitEnemyUpdatePool(iCount);
    pManager->InitAttackerPool(iCount);
}

void AEntityFactory::UpdateEntitiesLOD()
{
    m_oOctree.Cull();
    TVector4 vCentre = TVector4::VEC_ZERO;
    TINT iPlayer = APlayerManager::ms_pSingleton->m_iMainPlayer;
    if (APlayerManager::ms_pSingleton->GetPlayerAt(iPlayer) && APlayerManager::ms_pSingleton->GetPlayerAt(iPlayer)->m_pPlayer)
        vCentre = ((ABaseEntity *)APlayerManager::ms_pSingleton->GetPlayerAt(iPlayer)->m_pPlayer)->GetPosition();
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCentre, 32.0f, &uiCount, TNULL, TTRUE, 500, 0, TFALSE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (pEntity->IsFlagged(AEntityFlags::FLAG_LODDone))
            continue;
        TVector4 vPosition = pEntity->GetBasePosition();
        if (TVector4::DistanceSq(vCentre, vPosition) > 1024.0f)
            pEntity->SetLOD(AEntityFlags::LOD_Low);
        else if (!pEntity->IsFlagged(AEntityFlags::FLAG_LODDone))
            pEntity->SetLOD(AEntityFlags::LOD_Medium);
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AEntityFactory_Stripped()
{
    return -1.0f;
}
