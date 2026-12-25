// The groups of the terrain and the jobs that load them (the rest of the
// terrain is in ATerrainSection.cpp and ATerrainLODBlock.cpp).
#define AMAINTHREADJOB_SECOND_COPY
#pragma implementation "AMainThreadJobBase.h"
#include <new>
#include <string.h>
#include "toshi/TTextureNames.h"
#include "toshi/TModel.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "game/AAssetStreaming.h"
#include "game/AModelLoader.h"
#include "game/ATerrainInterface.h"
#include "game/ATextureLibraryManager.h"

typedef ACollisionRayHits::Iterator HitIterator;

TString8 GetFileName(const TCHAR *a_szPath, TBOOL a_bExtension) __asm__("GetFileName__FPCci");

extern const TCHAR *g_szLoadingAsset;

TINT ATerrainInterface::ms_iForcedGroup = -1;
ATerrainInterface::t_GetCurrentVISGroup ATerrainInterface::ms_fnUnforcedGetCurrentVISGroup = TNULL;

// What the current group is found by.
TINT g_iTerrainPositionSource = ATerrainInterface::POSITION_Player;

// Not used.
TINT g_iUnusedTerrain1 = 0;

TBOOL ATerrainVISGroup::IsPointInside(const TVector4 &a_rcPoint, TFLOAT a_fMaxDistance)
{
    if (!m_pCollision || !m_pCollision->m_pCollisionMeshes)
        return TFALSE;
    return m_pCollision->m_oCollisionInstance.CollideRay(a_rcPoint, TVector4::VEC_POSY, a_fMaxDistance, 0x27);
}

ATerrainVISGroup *ATerrainVISGroup::FindUnloadedGroupBelow(const TVector4 &a_rcPosition)
{
    TFLOAT fDistance = 400.0f;
    if (m_pCollision && m_pCollision->m_pCollisionMeshes) {
        TVector4 vStart = a_rcPosition;
        vStart.y -= 200.0f;
        ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
        ACollisionRayHits oHits;
        if (!m_pCollision->m_oCollisionInstance.CollideRay(vStart, TVector4::VEC_POSY, fDistance, &oHits, 0x27))
            return TNULL;
        HitIterator it = oHits.Begin();
        HitIterator end = oHits.End();
        for (; it != end; ++it) {
            TModelCollisionData *pMesh = it.Get()->m_pList->GetCollisionData(it.Get()->m_iMesh);
            TINT iGroup = pMesh->GetGroup(it.Get()->m_iTriangle);
            TModelCollisionData::CollGroup *pCollGroup = &pMesh->m_vecCollGroups.Data()[iGroup];
            const TCHAR *szGroup = pCollGroup->strName.m_pBuffer;
            if (TStringManager::String8Length(szGroup) >= 10 && TStringManager::String8Compare(szGroup, "coll_load_", 10) == 0) {
                ATerrainVISGroup *pGroup = pTerrain->FindGroup(szGroup + 10);
                if (pGroup && !pGroup->IsLODLoaded(ATerrainLODType_High))
                    return pGroup;
            }
        }
    }
    return TNULL;
}

void ATerrainVIS::Destroy()
{
    for (TINT i = 0; i < m_iNumGroups; i++)
        m_pGroups[i].Destroy();
    if (m_pKeyLib)
        TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager.UnloadLibrary(m_pKeyLib);
    if (m_pMatLib)
        ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_pMatLib);
    m_pMatLib = TNULL;
    m_pKeyLib = TNULL;
    m_pMatLibTRB = TNULL;
    for (TINT i = 0; i < m_iNumHighBlocks; i++)
        delete m_ppHighBlocks[i];
    delete[] m_ppHighBlocks;
    for (TINT i = 0; i < m_iNumLowBlocks; i++)
        delete m_ppLowBlocks[i];
    delete[] m_ppLowBlocks;
    m_ppHighBlocks = TNULL;
    m_ppLowBlocks = TNULL;
    delete m_pPersistantBlock;
    m_pPersistantBlock = TNULL;
}

// Removed functions; only their strings are left.
static TSTRIPPED const TCHAR *ATerrainVISGroup_Stripped1() { return "Data\\Models\\"; }
static TSTRIPPED const TCHAR *ATerrainVISGroup_Stripped2() { return "test"; }

void ATerrainVISGroup::SetLODReady(TINT a_eLODType, TBOOL a_bReady)
{
    if (a_bReady)
        m_uiFlags |= FLAG_Ready << a_eLODType;
    else
        m_uiFlags &= ~(FLAG_Ready << a_eLODType);
}

void ATerrainVISGroup::LoadModels(TINT a_eLODType)
{
    if (IsLODLoading(a_eLODType) == TTRUE || IsLODLoaded(a_eLODType) == TTRUE)
        return;
    ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
    TINT iNumModels;
    const TCHAR **aszModels;
    if (a_eLODType == ATerrainLODType_High) {
        iNumModels = m_iNumHighModels;
        aszModels = m_aszHighModels;
    } else {
        iNumModels = m_iNumLowModels;
        aszModels = m_aszLowModels;
    }
    if (iNumModels == 0) {
        m_uiFlags &= ~(FLAG_Queued << a_eLODType);
        m_uiFlags |= FLAG_Loaded << a_eLODType;
        return;
    }

    TINT iNumBlocks;
    ATerrainLODBlock **ppBlocks;
    TUINT8 *puiModelBlocks;
    if (a_eLODType == ATerrainLODType_High) {
        iNumBlocks = m_uiNumHighBlocks;
        ppBlocks = m_ppHighBlocks;
        puiModelBlocks = m_puiHighModelBlocks;
    } else {
        iNumBlocks = m_uiNumLowBlocks;
        ppBlocks = m_ppLowBlocks;
        puiModelBlocks = m_puiLowModelBlocks;
    }
    for (TINT i = 0; i < iNumBlocks; i++) {
        if (!ppBlocks[i]) {
            ATerrainLODBlock *pBlock = pTerrain->AllocateLODBlock(a_eLODType, this);
            ppBlocks[i] = pBlock;
            if (!pBlock)
                return;
            pBlock->m_bUnused = TFALSE;
        }
    }

    LoadMatlib(a_eLODType);
    for (TINT i = 0; i < iNumModels; i++) {
        if (!m_appModels[a_eLODType][i]) {
            ATerrainLODBlock *pBlock = ppBlocks[puiModelBlocks[i]];
            ATerrainSection *pModel = new (pBlock->GetMemBlock()) ATerrainSection();
            TTRB *pTRB = new (pBlock->GetMemBlock()) TTRB();
            pBlock->SetupTRB(pTRB, &pBlock->m_oContext);
            m_appModels[a_eLODType][i] = pModel;
            AModelLoaderJob *pJob = pTerrain->GetFreeModelLoaderJob();
            pJob->InitJob(&pModel->m_oModel, pTRB, aszModels[i]);
            AAssetStreaming::ms_pSingleton->AddMainThreadJob(pJob);
        }
    }
    ASectionDoneJob *pDoneJob = pTerrain->GetFreeSectionLoaderJob();
    pDoneJob->InitJob(this, a_eLODType);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(pDoneJob);
    m_uiFlags &= ~(FLAG_Queued << a_eLODType);
    m_uiFlags |= FLAG_Loaded << (a_eLODType + ATerrainLODType_NUMOF);
}

void ATerrainVISGroup::RemoveFromStreamingQueue()
{
    for (TINT i = 0; i < ATerrainLODType_NUMOF; i++) {
        if (IsLODQueued(i)) {
            ATerrainLODBlock **ppBlocks;
            TINT iNumBlocks;
            GetLODBlocks(i, ppBlocks, iNumBlocks);
            for (TINT k = 0; k < iNumBlocks; k++) {
                if (ppBlocks[k])
                    ppBlocks[k]->Assign(TNULL, ATerrainLODType_None);
            }
            m_uiFlags &= ~(FLAG_Queued << i);
        }
    }
}

TBOOL ATerrainVISGroup::IsMatLibLoaded(TINT a_eLODType)
{
    if (a_eLODType == ATerrainLODType_High)
        return m_pHighMatLib ? TTRUE : TFALSE;
    return m_pLowMatLib ? TTRUE : TFALSE;
}

void ATerrainVISGroup::LoadCollision(TTRB *a_pTRB)
{
    if (*m_szCollision != '\0') {
        ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
        ATerrainLODBlock *pBlock = pTerrain->m_pVIS->m_pPersistantBlock;
        m_pCollision = new (pBlock->GetMemBlock()) ATerrainSection();
        TTRB *pTRB;
        if (!a_pTRB) {
            pTRB = new (pBlock->GetMemBlock()) TTRB();
            pBlock->SetupTRB(pTRB, &pBlock->m_oContext);
        } else {
            pTRB = a_pTRB;
        }
        AModelLoaderJob *pModelJob = pTerrain->GetFreeModelLoaderJob();
        TString8 strName = GetFileName(m_szCollision, TFALSE);
        strName.MakeLower();
        if (!a_pTRB)
            pModelJob->InitJob(&m_pCollision->m_oModel, pTRB, m_szCollision);
        else
            pModelJob->InitJob(&m_pCollision->m_oModel, pTRB, m_szCollision, strName.m_pBuffer);
        ACollisionDoneJob *pDoneJob = pTerrain->GetFreeCollisionLoaderJob();
        pDoneJob->InitJob(this, a_pTRB ? strName.m_pBuffer : TNULL);
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(pModelJob);
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(pDoneJob);
    }
}

void ATerrainVISGroup::LoadMatlib(TINT a_eLODType)
{
    ATerrainLODBlock *pBlock;
    if (a_eLODType == ATerrainLODType_High)
        pBlock = m_ppHighBlocks[m_uiHighMatLibBlock];
    else
        pBlock = m_ppLowBlocks[m_uiLowMatLibBlock];
    AMatLibBlockLoaderJob *pJob = ATerrainInterface::ms_pSingleton->GetFreeMatlibLoaderJob();
    if (a_eLODType == ATerrainLODType_High) {
        m_pHighMatLibTRB = new (pBlock->GetMemBlock()) TTRB();
        pBlock->SetupTRB(m_pHighMatLibTRB, &pBlock->m_oContext);
        pJob->InitJob(m_szHighMatLib, m_pHighMatLibTRB, &m_pHighMatLib, pBlock->GetMemBlock());
    } else {
        m_pLowMatLibTRB = new (pBlock->GetMemBlock()) TTRB();
        pBlock->SetupTRB(m_pLowMatLibTRB, &pBlock->m_oContext);
        pJob->InitJob(m_szLowMatLib, m_pLowMatLibTRB, &m_pLowMatLib, pBlock->GetMemBlock());
    }
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(pJob);
}

void ATerrainVISGroup::Destroy()
{
    if (IsLODLoaded(ATerrainLODType_High))
        DestroyLOD(ATerrainLODType_High);
    if (IsLODLoaded(ATerrainLODType_Low))
        DestroyLOD(ATerrainLODType_Low);
    ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
    if (m_pCollision) {
        pTerrain->DestroyModelData(m_pCollision);
        m_pCollision = TNULL;
    }
}

void ATerrainVISGroup::DestroyLOD(TINT a_eLODType)
{
    ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
    TINT iNumModels = GetLODCount(a_eLODType);
    for (TINT i = 0; i < iNumModels; i++) {
        if (m_appModels[a_eLODType][i]) {
            pTerrain->DestroyModelData(m_appModels[a_eLODType][i]);
            m_appModels[a_eLODType][i] = TNULL;
        }
    }
    UnloadMatlib(a_eLODType);
    if (a_eLODType == ATerrainLODType_High) {
        for (TINT i = 0; i < m_uiNumHighBlocks; i++) {
            ATerrainLODBlock *pBlock = m_ppHighBlocks[i];
            if (pBlock) {
                m_ppHighBlocks[i] = TNULL;
                pBlock->Assign(TNULL, ATerrainLODType_None);
            }
        }
        m_uiFlags &= ~(FLAG_Loaded | FLAG_Loading | FLAG_Queued);
    } else {
        for (TINT i = 0; i < m_uiNumLowBlocks; i++) {
            ATerrainLODBlock *pBlock = m_ppLowBlocks[i];
            if (pBlock) {
                m_ppLowBlocks[i] = TNULL;
                pBlock->Assign(TNULL, ATerrainLODType_None);
            }
        }
        m_uiFlags &= ~((FLAG_Loaded | FLAG_Loading | FLAG_Queued) << 1);
    }
    SetLODReady(a_eLODType, TFALSE);
}

void ATerrainVISGroup::UnloadMatlib(TINT a_eLODType)
{
    if (a_eLODType == ATerrainLODType_High) {
        if (m_pHighMatLib) {
            ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_pHighMatLib);
            m_pHighMatLib = TNULL;
        }
        m_pHighMatLibTRB = TNULL;
    } else {
        if (m_pLowMatLib) {
            ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_pLowMatLib);
            m_pLowMatLib = TNULL;
        }
        m_pLowMatLibTRB = TNULL;
    }
    AModelLoader::UpdateTextures();
}

void ASectionDoneJob::InitJob(ATerrainVISGroup *a_pGroup, TINT a_eLODType)
{
    m_eLODType = a_eLODType;
    m_pGroup = a_pGroup;
    m_bCancelled = TFALSE;
}

void ASectionDoneJob::BeginJob() {}

TBOOL ASectionDoneJob::RunJob()
{
    TINT iNumModels;
    if (m_eLODType == ATerrainLODType_High)
        iNumModels = m_pGroup->m_iNumHighModels;
    else
        iNumModels = m_pGroup->m_iNumLowModels;
    ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
    TMemory *pMemory = TMemory::GetSingleton();
    // The last block.
    ATerrainLODBlock *pBlock;
    if (m_eLODType == ATerrainLODType_High)
        pBlock = m_pGroup->m_ppHighBlocks[m_pGroup->m_uiNumHighBlocks - 1];
    else
        pBlock = m_pGroup->m_ppLowBlocks[m_pGroup->m_uiNumLowBlocks - 1];
    if (m_bCancelled) {
        m_pGroup->m_uiFlags &= ~(ATerrainVISGroup::FLAG_Loading << m_eLODType);
        m_pGroup->m_uiFlags &= ~(ATerrainVISGroup::FLAG_Queued << m_eLODType);
        m_pGroup->SetLODReady(m_eLODType, TFALSE);
        m_pGroup->DestroyLOD(m_eLODType);
        return TTRUE;
    }
    TMemory::MemBlock *pOldBlock = pMemory->GetGlobalBlock();
    pMemory->SetGlobalBlock(pBlock->GetMemBlock());
    for (TINT i = 0; i < iNumModels; i++)
        pTerrain->CreateModelInstance(m_pGroup->m_appModels[m_eLODType][i], "", TNULL);
    m_pGroup->m_uiFlags |= ATerrainVISGroup::FLAG_Loaded << m_eLODType;
    m_pGroup->m_uiFlags &= ~(ATerrainVISGroup::FLAG_Loading << m_eLODType);
    m_pGroup->SetLODReady(m_eLODType, TTRUE);
    pMemory->SetGlobalBlock(pOldBlock);
    if (pTerrain->m_cbOnModelLoaded) {
        for (TINT i = 0; i < iNumModels; i++)
            pTerrain->m_cbOnModelLoaded(m_pGroup->m_appModels[m_eLODType][i]);
    }
    return TTRUE;
}

TBOOL ASectionDoneJob::CancelJob()
{
    m_bCancelled = TTRUE;
    return TFALSE;
}

void ACollisionDoneJob::InitJob(ATerrainVISGroup *a_pGroup, const TCHAR *a_szAssetName)
{
    m_pGroup = a_pGroup;
    m_bCancelled = TFALSE;
    m_bHasAssetName = a_szAssetName ? TTRUE : TFALSE;
    if (m_bHasAssetName)
        strcpy(m_szAssetName, a_szAssetName);
}

void ACollisionDoneJob::BeginJob() {}

TBOOL ACollisionDoneJob::RunJob()
{
    if (m_bHasAssetName)
        g_szLoadingAsset = m_szAssetName;
    TMemory *pMemory = TMemory::GetSingleton();
    ATerrainInterface *pTerrain = ATerrainInterface::ms_pSingleton;
    ATerrainLODBlock *pBlock = pTerrain->m_pVIS->m_pPersistantBlock;
    if (m_bCancelled) {
        g_szLoadingAsset = TNULL;
        return TTRUE;
    }
    TMemory::MemBlock *pOldBlock = pMemory->GetGlobalBlock();
    pMemory->SetGlobalBlock(pBlock->GetMemBlock());
    pTerrain->CreateModelInstance(m_pGroup->m_pCollision, "", "collision");
    pMemory->SetGlobalBlock(pOldBlock);
    if (pTerrain->m_cbOnCollisionModelLoaded)
        pTerrain->m_cbOnCollisionModelLoaded(m_pGroup->m_pCollision);
    g_szLoadingAsset = TNULL;
    return TTRUE;
}

TBOOL ACollisionDoneJob::CancelJob()
{
    m_bCancelled = TTRUE;
    return TFALSE;
}

AMainThreadJob *ATerrainInterface::GetFreeJob(JobList &a_rFreeJobs, JobList &a_rUsedJobs)
{
    if (a_rFreeJobs.Size() == 0)
        return TNULL;
    JobSlot *pSlot = static_cast<JobSlot *>(a_rFreeJobs.PopFront());
    pSlot->InsertAfter(&a_rUsedJobs.m_oRoot);
    return pSlot->m_pJob;
}

AModelLoaderJob *ATerrainInterface::GetFreeModelLoaderJob()
{
    return static_cast<AModelLoaderJob *>(GetFreeJob(m_llFreeModelLoaderJobs, m_llUsedModelLoaderJobs));
}

ASectionDoneJob *ATerrainInterface::GetFreeSectionLoaderJob()
{
    return static_cast<ASectionDoneJob *>(GetFreeJob(m_llFreeSectionLoaderJobs, m_llUsedSectionLoaderJobs));
}

AKeyLibLoaderJob *ATerrainInterface::GetFreeKeylibLoaderJob()
{
    return static_cast<AKeyLibLoaderJob *>(GetFreeJob(m_llFreeKeylibLoaderJobs, m_llUsedKeylibLoaderJobs));
}

AMatLibBlockLoaderJob *ATerrainInterface::GetFreeMatlibLoaderJob()
{
    return static_cast<AMatLibBlockLoaderJob *>(GetFreeJob(m_llFreeMatlibLoaderJobs, m_llUsedMatlibLoaderJobs));
}

ACollisionDoneJob *ATerrainInterface::GetFreeCollisionLoaderJob()
{
    return static_cast<ACollisionDoneJob *>(GetFreeJob(m_llFreeCollisionLoaderJobs, m_llUsedCollisionLoaderJobs));
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT ATerrainVISGroup_Stripped() { return -1.0f; }
