// The level's terrain (the rest is in ATerrainLODBlock.cpp).
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TModel.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"
#include "toshi/TThread.h"
#include "toshi/TModelSceneObject.h"
#include "game/AApplication.h"
#include "game/AAssetStreaming.h"
#include "game/ACamera.h"
#include "game/AMaterialManager.h"
#include "game/APlayerEntity.h"
#include "game/ATerrainInterface.h"
#include "game/ATerrainLoadingStallState.h"
#include "game/ASkinShader.h"
#include "game/AWorldMeshHAL.h"
#include "game/ACollisionManager2.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/APlayer.h"
#include "game/ACameraManager.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"

extern TINT g_iTerrainPositionSource;
extern const TFLOAT g_fMaxFloat; // the largest number

static inline TBOOL IsCreated(void *a_pObject) { return a_pObject ? TTRUE : TFALSE; }

TDEFINE_CLASS(ATerrainSection, TObject, 0x0, 16);

ATerrainInterface *ATerrainInterface::ms_pSingleton = TNULL;

// Not used.
TINT g_iUnusedTerrain0 = 0;

static inline TBOOL HasModel(const TManagedModel &a_rcModel) { return a_rcModel.GetModel() ? TTRUE : TFALSE; }
static inline TBOOL IsModelCreated(const TModel *a_pModel)
{
    TBOOL bCreated = TFALSE;
    if (a_pModel->m_eFlags & TModel::FLAGS_CREATED)
        bCreated = TTRUE;
    return bCreated;
}

static void RenderNothing(TModelInstance *a_pInstance) {}

static void RenderWorld(TModelInstance *a_pInstance)
{
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    TModel *pModel = a_pInstance->m_pModel;
    if (pSkeleton && pSkeleton->m_iBaseAnimationCount + pSkeleton->m_iOverlayAnimationCount != 0)
        pSkeleton->UpdateState(TFALSE);
    TRenderInterface::GetSingleton()->GetCurrentContext()->m_pCurrentSkeletonInstance = pSkeleton;
    TModelLOD &rLOD = pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    AMaterialManager::ms_pSingleton->UpdateUVs(a_pInstance);
    for (TINT i = 0; i < rLOD.iNumMeshes; i++)
        rLOD.ppMeshes[i]->Render();
}

static void RenderWorldVis(TModelInstance *a_pInstance, void *a_pSection)
{
    ATerrainSection *pSection = (ATerrainSection *)a_pSection;
    TModel *pModel = a_pInstance->m_pModel;
    if (pModel->m_pTRB) {
        if (pModel->m_pTRB->GetSymbolAddress("Database")) {
            AWorldVis &rVis = pSection->m_oWorldVis;
            TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
            TMatrix44 oProjection;
            TRenderContext::ComputePerspectiveProjection(oProjection, pContext->m_oParams, pContext->m_ProjParams);
            TMatrix44 oModelView = pContext->m_oModelViewMatrix;
            rVis.Reset();
            rVis.Build(oModelView, oProjection, 0);
            rVis.Render(oModelView, oProjection);
        }
        TModelLOD &rLOD = pModel->m_LODs[a_pInstance->m_iCurrentLOD];
        AMaterialManager::ms_pSingleton->UpdateUVs(a_pInstance);
        for (TINT i = 0; i < rLOD.iNumMeshes; i++)
            rLOD.ppMeshes[i]->Render();
    }
}

static void RenderCellMesh(CellMeshSphere *a_pMeshSphere, RenderData *a_pRenderData)
{
    a_pMeshSphere->m_pCellMesh->m_pMesh->m_uiFlags |= 8;
}

ATerrainInterface::ATerrainInterface(TINT a_iStartGroup)
    : m_bIsLoaded(TTRUE), m_pVIS(TNULL)
{
    m_pJobs = new JobSlot[NUM_TOTAL_JOBS];
    JobSlot *pSlot = m_pJobs;
    TUINT i;
    for (i = 0; i < MAX_NUM_MODEL_LOADER_JOBS; i++, pSlot++) {
        m_aModelLoaderJobs[i].SetCanBeCancelled(TTRUE);
        pSlot->m_pJob = &m_aModelLoaderJobs[i];
        pSlot->InsertAfter(&m_llFreeModelLoaderJobs.m_oRoot);
    }
    for (i = 0; i < MAX_NUM_KEYLIB_LOADER_JOBS; i++, pSlot++) {
        m_aKeylibLoaderJobs[i].SetCanBeCancelled(TTRUE);
        pSlot->m_pJob = &m_aKeylibLoaderJobs[i];
        pSlot->InsertAfter(&m_llFreeKeylibLoaderJobs.m_oRoot);
    }
    for (i = 0; i < MAX_NUM_MATLIB_LOADER_JOBS; i++, pSlot++) {
        m_aMatlibLoaderJobs[i].SetCanBeCancelled(TTRUE);
        pSlot->m_pJob = &m_aMatlibLoaderJobs[i];
        pSlot->InsertAfter(&m_llFreeMatlibLoaderJobs.m_oRoot);
    }
    for (i = 0; i < MAX_NUM_SECTION_LOADER_JOBS; i++, pSlot++) {
        m_aSectionDoneJobs[i].SetCanBeCancelled(TTRUE);
        pSlot->m_pJob = &m_aSectionDoneJobs[i];
        pSlot->InsertAfter(&m_llFreeSectionLoaderJobs.m_oRoot);
    }
    for (i = 0; i < MAX_NUM_COLLISION_LOADER_JOBS; i++, pSlot++) {
        m_aCollisionDoneJobs[i].SetCanBeCancelled(TTRUE);
        pSlot->m_pJob = &m_aCollisionDoneJobs[i];
        pSlot->InsertAfter(&m_llFreeCollisionLoaderJobs.m_oRoot);
    }
    m_iCurrentGroup = a_iStartGroup;
    m_iPreviousGroup = -1;
    m_iGroupBefore = -1;
    m_fTimeBack = 0.0f;
    m_cbOnCollisionModelLoaded = TNULL;
    m_cbOnModelLoaded = TNULL;
    m_cbOnVISGroupChanged = TNULL;
    m_fnGetCurrentVISGroup = GetGroupPlayerIsIn;
}

ATerrainInterface::~ATerrainInterface()
{
    TRenderGCInterface *pRenderer = TRenderGCInterface::GetSingleton();
    m_bIsLoaded = TFALSE;
    pRenderer->WaitForEndOfRender();
    if (m_pVIS) {
        UpdateUsedBlocks(ATerrainLODType_High);
        UpdateUsedBlocks(ATerrainLODType_Low);
        for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
            UpdateUsedBlocks(ATerrainLODType_High);
            UpdateUsedBlocks(ATerrainLODType_Low);
            ATerrainVISGroup *pGroup = &m_pVIS->m_pGroups[i];
            if (pGroup->IsLODQueued(ATerrainLODType_High))
                pGroup->m_uiFlags &= ~(ATerrainVISGroup::FLAG_Queued << ATerrainLODType_High);
            if (pGroup->IsLODQueued(ATerrainLODType_Low))
                pGroup->m_uiFlags &= ~(ATerrainVISGroup::FLAG_Queued << ATerrainLODType_Low);
        }
        m_fnGetCurrentVISGroup = GetNoOpVISGroup;
        WaitUntilLoaded();
    }
    Destroy();
    pRenderer->FlushDyingResources();
    m_llUsedModelLoaderJobs.Clear();
    m_llFreeModelLoaderJobs.Clear();
    m_llUsedUnknownLoaderJobs.Clear();
    m_llFreeUnknownLoaderJobs.Clear();
    m_llUsedSectionLoaderJobs.Clear();
    m_llFreeSectionLoaderJobs.Clear();
    m_llUsedKeylibLoaderJobs.Clear();
    m_llFreeKeylibLoaderJobs.Clear();
    m_llUsedMatlibLoaderJobs.Clear();
    m_llFreeMatlibLoaderJobs.Clear();
    m_llUsedCollisionLoaderJobs.Clear();
    m_llFreeCollisionLoaderJobs.Clear();
    delete[] m_pJobs;
}

TBOOL ATerrainInterface::IsLoaded()
{
    if (!m_pVIS)
        return TTRUE;
    for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
        if (m_pVIS->m_pGroups[i].IsFlagSet(0x3C))
            return TFALSE;
    }
    return TTRUE;
}

void ATerrainInterface::WaitUntilLoaded()
{
    Update(0.0f);
    while (!IsLoaded()) {
        TRenderInterface::GetSingleton()->Update(0.01f);
        AAssetStreaming::ms_pSingleton->Update(0.0f);
        TThread::Sleep(20);
        Update(0.0f);
    }
}

TTRB *ATerrainInterface::LoadFromFile(const TCHAR *a_szPath, TBOOL a_bOneCollisionFile)
{
    TBOOL bLoaded;
    m_iPreviousGroup = -1;
    m_iCurrentGroup = g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_oGame.m_iTerrainGroup;
    TTRB *pCollisionTRB = TNULL;
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    if (pGame->IsInBaseCamp() == TTRUE) {
        if (!pGame->IsLevelDone(TString8("A2L2")) && pGame->IsLevelDone(TString8("A2L1")) == TTRUE)
            m_iCurrentGroup = 1;
    }

    m_bIsLoaded = TFALSE;
    ATerrainLODBlock::TRBContext oContext; // not used
    // DEADCODE: nothing reads bLoaded (the name is a guess). The original's stores
    // above and the first test of the high blocks' loop use its 0.
    bLoaded = TFALSE;
    m_oVISTRB.Close();
    m_oVISTRB.Load(a_szPath, 0);
    m_pVIS = (ATerrainVIS *)m_oVISTRB.GetSymbolAddress("terrainvis");
    m_pOrderDVIS = (ATerrainOrderDVIS *)m_oVISTRB.GetSymbolAddress("orderdvis");
    m_oVISTRB.DeleteSymbolTable();

    if (m_pVIS->m_iPersistantBlockSize > 0)
        m_pVIS->m_pPersistantBlock = new ATerrainLODBlock(m_pVIS->m_iPersistantBlockSize, "Terrain_Persistant");

    if (m_pVIS->m_iNumHighBlocks > 0) {
        m_pVIS->m_ppHighBlocks = new ATerrainLODBlock *[m_pVIS->m_iNumHighBlocks];
        for (TINT i = 0; i < m_pVIS->m_iNumHighBlocks; i++) {
            TCHAR szName[64];
            TStringManager::String8Format(szName, sizeof(szName), "Terrain_HighLOD_Block%d", i);
            m_pVIS->m_ppHighBlocks[i] = new ATerrainLODBlock(m_pVIS->m_uiHighBlockSize, szName);
        }
    }

    if (m_pVIS->m_iNumLowBlocks > 0) {
        m_pVIS->m_ppLowBlocks = new ATerrainLODBlock *[m_pVIS->m_iNumLowBlocks];
        for (TINT i = 0; i < m_pVIS->m_iNumLowBlocks; i++) {
            TCHAR szName[64];
            TStringManager::String8Format(szName, sizeof(szName), "Terrain_LowLOD_Block%d", i);
            m_pVIS->m_ppLowBlocks[i] = new ATerrainLODBlock(m_pVIS->m_uiLowBlockSize, szName);
        }
    }

    AKeyLibLoaderJob *pKeylibJob = GetFreeKeylibLoaderJob();
    pKeylibJob->InitJob(m_pVIS->m_szKeyLib, &m_pVIS->m_pKeyLib);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(pKeylibJob);

    if (*m_pVIS->m_szMatLib != '\0') {
        AMatLibBlockLoaderJob *pMatlibJob = GetFreeMatlibLoaderJob();
        ATerrainLODBlock *pBlock = m_pVIS->m_pPersistantBlock;
        m_pVIS->m_pMatLibTRB = new (pBlock->GetMemBlock()) TTRB();
        pBlock->SetupTRB(m_pVIS->m_pMatLibTRB, &pBlock->m_oContext);
        pMatlibJob->InitJob(m_pVIS->m_szMatLib, m_pVIS->m_pMatLibTRB, &m_pVIS->m_pMatLib, pBlock->GetMemBlock());
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(pMatlibJob);
    }

    if (a_bOneCollisionFile) {
        ATerrainLODBlock *pBlock = m_pVIS->m_pPersistantBlock;
        pCollisionTRB = new (pBlock->GetMemBlock()) TTRB();
        pBlock->SetupTRB(pCollisionTRB, &pBlock->m_oContext);
    }
    m_pCollisionTRB = pCollisionTRB;
    if (!pCollisionTRB) {
        for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++)
            m_pVIS->m_pGroups[i].LoadCollision(m_pCollisionTRB);
    }
    m_bIsLoaded = TTRUE;
    bLoaded = TTRUE;
    return pCollisionTRB;
}

void ATerrainInterface::LoadCollision()
{
    for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++)
        m_pVIS->m_pGroups[i].LoadCollision(m_pCollisionTRB);
}

void ATerrainInterface::Destroy()
{
    if (m_pVIS) {
        m_pVIS->Destroy();
        m_oVISTRB.Close();
        m_pVIS = TNULL;
        if (m_pCollisionTRB) {
            m_pCollisionTRB->Close();
            delete m_pCollisionTRB;
            m_pCollisionTRB = TNULL;
        }
    }
}

ATerrainVISGroup *ATerrainInterface::FindGroup(const TCHAR *a_szName)
{
    if (m_pVIS) {
        for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
            if (TStringManager::String8CompareNoCase(a_szName, m_pVIS->m_pGroups[i].m_szName) == 0)
                return &m_pVIS->m_pGroups[i];
        }
    }
    return TNULL;
}

ATerrainSection *ATerrainInterface::CreateModelInstance(ATerrainSection *a_pModel, const TCHAR *a_szFileName, const TCHAR *a_szType)
{
    if (!HasModel(a_pModel->m_oModel) || !IsModelCreated(a_pModel->m_oModel.GetModel()))
        a_pModel->m_oModel.Create(a_szFileName);

    TModelSceneObject *pSceneObject = a_pModel->m_oModel.CreateSceneObject("terrain");
    TVector3 vUnused1(1.0f, 0.0f, 0.0f);
    TVector3 vUnused2(256.0f, -20.0f, 256.0f);
    a_pModel->m_pSceneObject = pSceneObject;
    pSceneObject->m_TransformObject.SetTranslate(TVector3::VEC_ZERO);
    pSceneObject->SetOpacity(1.0f);
    pSceneObject->SetFadeDistances(10000000.0f, 10000001.0f);
    pSceneObject->m_eFlags |= TModelSceneObject::FLAGS_SKELETON_UPDATE;

    TModel *pModel = pSceneObject->m_pModelInstance->m_pModel;
    if (pModel->m_iNumCollisionMeshes > 0) {
        a_pModel->m_pCollisionMeshes = new ACollisionModelSet();
        a_pModel->m_pCollisionMeshes->Create(pModel);
        a_pModel->m_oCollisionInstance.Create(a_pModel->m_pCollisionMeshes, pSceneObject);
        a_pModel->m_oCollisionObject.SetModelInstance(&a_pModel->m_oCollisionInstance);

        // The middle of all vertices.
        TVector4 vCenter(0.0f, 0.0f, 0.0f, 1.0f);
        TINT iNumVertices = 0;
        TINT iNumCollisionMeshes = pSceneObject->m_pModelInstance->m_pModel->m_iNumCollisionMeshes;
        for (TINT i = 0; i < iNumCollisionMeshes; i++) {
            TModelCollisionData &rMesh = pSceneObject->m_pModelInstance->m_pModel->m_pCollisionMeshes[i];
            TINT iCount = rMesh.m_uiNumVertices;
            const TVector4 *pVertices = rMesh.m_pVertices;
            for (TINT k = 0; k < iCount; k++)
                vCenter += pVertices[k];
            iNumVertices += iCount;
        }
        vCenter /= iNumVertices;
        a_pModel->m_oCollisionObject.SetCenter(vCenter);

        TINT iNumMeshes = pSceneObject->m_pModelInstance->m_pModel->m_iNumCollisionMeshes;
        TVector4 vVertex(0.0f, 0.0f, 0.0f, 1.0f);
        TVector4 vMin(g_fMaxFloat, g_fMaxFloat, g_fMaxFloat, 1.0f);
        TVector4 vMax(-g_fMaxFloat, -g_fMaxFloat, -g_fMaxFloat, 1.0f);
        TFLOAT fMaxDistance = 0.0f;
        for (TINT i = 0; i < iNumMeshes; i++) {
            TModelCollisionData &rMesh = pSceneObject->m_pModelInstance->m_pModel->m_pCollisionMeshes[i];
            TINT iCount = rMesh.m_uiNumVertices;
            const TVector4 *pVertices = rMesh.m_pVertices;
            for (TINT k = 0; k < iCount; k++) {
                vVertex = pVertices[k];
                for (TINT j = 0; j < 3; j++) {
                    TFLOAT fMin = TMath::Min((&vVertex.x)[j], (&vMin.x)[j]);
                    vMin[j] = fMin;
                    TFLOAT fMax = TMath::Max((&vVertex.x)[j], (&vMax.x)[j]);
                    vMax[j] = fMax;
                }
                vVertex -= vCenter;
                TFLOAT fDistance = vVertex.Magnitude();
                if (fDistance > fMaxDistance)
                    fMaxDistance = fDistance;
            }
        }
        a_pModel->m_oCollisionObject.SetRadius(fMaxDistance + 3.0f);
        a_pModel->m_oCollisionObject.SetWorldBounds(vMin, vMax);
        ACollisionManager2::ms_pSingleton->AddObject(&a_pModel->m_oCollisionObject);
    }

    WorldDatabase *pDatabase = (WorldDatabase *)pModel->m_pTRB->GetSymbolAddress("Database");
    TModelInstance *pInstance = pSceneObject->m_pModelInstance;
    if (pDatabase) {
        TModelLOD &rLOD = pModel->m_LODs[0];
        if (rLOD.iNumMeshes > 0) {
            pInstance->m_fnCustomRenderCb = RenderWorldVis;
            pInstance->m_pCustomRenderCbUserData = a_pModel;
            AWorldVis &rVis = a_pModel->m_oWorldVis;
            rVis.Create(pDatabase->m_ppWorlds[0]);
            if (rLOD.ppMeshes[0]->IsA(&AWorldMesh::ms_oClass))
                rVis.m_fnRender = RenderCellMesh;
        } else {
            pInstance->m_fnPreRenderCb = RenderNothing;
        }
    } else {
        pInstance->m_fnPreRenderCb = RenderWorld;
    }
    m_llModels.PushBack(a_pModel->GetListNode());
    a_pModel->SetCreated(TTRUE);
    return a_pModel;
}

// A removed function; only its numbers are left.
static TSTRIPPED TFLOAT ATerrainInterface_Stripped1(TFLOAT a_fValue) { return a_fValue > 0.0f ? 1.0f : 0.25f; }

TBOOL ATerrainInterface::HasAnyLODsQueued()
{
    for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
        if (m_pVIS->m_pGroups[i].IsFlagSet(0x30))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ATerrainInterface::HasAnyLODsLoading()
{
    for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
        if (m_pVIS->m_pGroups[i].IsFlagSet(0xC))
            return TTRUE;
    }
    return TFALSE;
}

static TBOOL GetPlayerPosition(TVector4 &a_rvPosition, TFLOAT &a_rfDistance);

TINT ATerrainInterface::GetGroupPlayerIsIn()
{
    TVector4 vPosition;
    TFLOAT fDistance;
    if (GetPlayerPosition(vPosition, fDistance) == TTRUE) {
        TINT iCurrent = ms_pSingleton->m_iCurrentGroup;
        ATerrainVIS *pVIS = ms_pSingleton->m_pVIS;
        if (iCurrent >= 0 && iCurrent < pVIS->m_iNumGroups) {
            if (pVIS->m_pGroups[iCurrent].IsPointInside(vPosition, fDistance))
                return iCurrent;
        }
        for (TINT i = 0; i < pVIS->m_iNumGroups; i++) {
            if (i != iCurrent && pVIS->m_pGroups[i].IsPointInside(vPosition, fDistance))
                return i;
        }
    }
    return -1;
}

TINT ATerrainInterface::GetNoOpVISGroup() { return -1; }

TINT ATerrainInterface::GetForcedVISGroup() { return ms_iForcedGroup; }

void ATerrainInterface::Update(TFLOAT a_fDeltaTime)
{
    if (!m_pVIS)
        return;
    TINT iGroup = m_fnGetCurrentVISGroup();
    if (iGroup != -1)
        m_iCurrentGroup = iGroup;

    if (m_iCurrentGroup >= 0 && m_iPreviousGroup != m_iCurrentGroup) {
        // Going back and forth between two groups doesn't load them each time.
        if (m_iGroupBefore == m_iCurrentGroup && m_fTimeBack < 0.5f && IsCreated(AGameEventManager::ms_pSingleton) &&
            !AGameEventManager::ms_pSingleton->IsInSpecialLevel()) {
            m_fTimeBack += a_fDeltaTime;
        } else {
            m_fTimeBack = 0.0f;
            m_iGroupBefore = m_iPreviousGroup;
            UpdateUsedBlocks(ATerrainLODType_High);
            UpdateUsedBlocks(ATerrainLODType_Low);
            for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++)
                m_pVIS->m_pGroups[i].RemoveFromStreamingQueue();
            CancelUnrequiredJobs();
            if (m_cbOnVISGroupChanged) {
                ATerrainVISGroup *pPrevious = TNULL;
                ATerrainVISGroup *pCurrent = TNULL;
                if (m_iPreviousGroup >= 0)
                    pPrevious = &m_pVIS->m_pGroups[m_iPreviousGroup];
                if (m_iCurrentGroup >= 0)
                    pCurrent = &m_pVIS->m_pGroups[m_iCurrentGroup];
                m_cbOnVISGroupChanged(pCurrent, pPrevious);
            }
            m_iPreviousGroup = m_iCurrentGroup;

            ATerrainVISGroup *pCurrent = &m_pVIS->m_pGroups[m_iCurrentGroup];
            for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
                TINT eLODType = pCurrent->m_peVisibility[i];
                if (eLODType >= 0) {
                    ATerrainVISGroup *pGroup = &m_pVIS->m_pGroups[i];
                    if (!pGroup->IsFlagSet((ATerrainVISGroup::FLAG_Loaded << eLODType) | (ATerrainVISGroup::FLAG_Loading << eLODType) |
                                           (ATerrainVISGroup::FLAG_Queued << eLODType)))
                        pGroup->m_uiFlags |= ATerrainVISGroup::FLAG_Queued << eLODType;
                }
            }
            if (!pCurrent->IsFlagSet(ATerrainVISGroup::FLAG_Loaded | ATerrainVISGroup::FLAG_Loading))
                pCurrent->m_uiFlags |= ATerrainVISGroup::FLAG_Queued;
        }
    }

    if (m_bIsLoaded == TTRUE &&
        !AGameStateController::ms_pSingleton->GetCurrentState()->IsExactly(&ATerrainLoadingStallState::ms_oClass) && !IsLoaded()) {
        TVector4 vPosition;
        TFLOAT fDistance;
        if (GetPlayerPosition(vPosition, fDistance) == TTRUE) {
            if (m_pVIS->m_pGroups[m_iCurrentGroup].FindUnloadedGroupBelow(vPosition)) {
                AGameStateController::ms_pSingleton->PushState(new ATerrainLoadingStallState());
                return;
            }
        }
    }

    if (!HasAnyLODsLoading() && HasAnyLODsQueued() == TTRUE) {
        if (!m_pOrderDVIS) {
            ATerrainVISGroup &rCurrent = m_pVIS->m_pGroups[m_iCurrentGroup];
            if (rCurrent.IsLODQueued(ATerrainLODType_High)) {
                rCurrent.LoadModels(ATerrainLODType_High);
            } else {
                for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
                    // The original adds the pointer to the offset.
                    ATerrainVISGroup *pGroup = (ATerrainVISGroup *)(i * sizeof(ATerrainVISGroup) + (TUINT)m_pVIS->m_pGroups);
                    if (pGroup->IsLODQueued(ATerrainLODType_High)) {
                        pGroup->LoadModels(ATerrainLODType_High);
                        break;
                    } else if (pGroup->IsLODQueued(ATerrainLODType_Low)) {
                        pGroup->LoadModels(ATerrainLODType_Low);
                        break;
                    }
                }
            }
        } else {
            ATerrainOrderDVIS &rOrder = m_pOrderDVIS[m_iCurrentGroup];
            for (TINT i = 0; i < rOrder.m_iCount; i++) {
                TINT eLODType = rOrder.m_pInfos[i].m_eLODType;
                TINT iGroup = rOrder.m_pInfos[i].m_uiGroup;
                if (m_pVIS->m_pGroups[iGroup].IsLODQueued(eLODType)) {
                    m_pVIS->m_pGroups[iGroup].LoadModels(eLODType);
                    break;
                }
            }
        }
    }

    if (m_fnGetCurrentVISGroup == GetForcedVISGroup && IsLoaded() == TTRUE) {
        m_fnGetCurrentVISGroup = ms_fnUnforcedGetCurrentVISGroup;
        ms_iForcedGroup = -1;
        ms_fnUnforcedGetCurrentVISGroup = TNULL;
    }

    MoveAllFinishedJobs(m_llFreeModelLoaderJobs, m_llUsedModelLoaderJobs);
    MoveAllFinishedJobs(m_llFreeUnknownLoaderJobs, m_llUsedUnknownLoaderJobs);
    MoveAllFinishedJobs(m_llFreeSectionLoaderJobs, m_llUsedSectionLoaderJobs);
    MoveAllFinishedJobs(m_llFreeKeylibLoaderJobs, m_llUsedKeylibLoaderJobs);
    MoveAllFinishedJobs(m_llFreeMatlibLoaderJobs, m_llUsedMatlibLoaderJobs);
    MoveAllFinishedJobs(m_llFreeCollisionLoaderJobs, m_llUsedCollisionLoaderJobs);
}

void ATerrainInterface::CancelUnrequiredJobs()
{
    if (m_iPreviousGroup != m_iCurrentGroup && m_iPreviousGroup >= 0) {
        TINT iLoading = -1;
        TINT eLODType = -1;
        for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
            if (m_pVIS->m_pGroups[i].IsFlagSet(0xC)) {
                eLODType = m_pVIS->m_pGroups[i].IsLODLoading(ATerrainLODType_High) ^ 1;
                iLoading = i;
                break;
            }
        }
        if (iLoading >= 0) {
            ATerrainVISGroup *pCurrent = &m_pVIS->m_pGroups[m_iCurrentGroup];
            if (pCurrent->m_peVisibility[iLoading] != eLODType && iLoading != m_iCurrentGroup)
                AAssetStreaming::ms_pSingleton->CancelAllJobs();
        }
    }
}

void ATerrainInterface::UpdateUsedBlocks(TINT a_eLODType)
{
    TINT iNumBlocks;
    ATerrainLODBlock **ppBlocks;
    ATerrainVISGroup *pCurrent = &m_pVIS->m_pGroups[m_iCurrentGroup];
    if (a_eLODType == ATerrainLODType_High) {
        ppBlocks = m_pVIS->m_ppHighBlocks;
        iNumBlocks = m_pVIS->m_iNumHighBlocks;
    } else {
        ppBlocks = m_pVIS->m_ppLowBlocks;
        iNumBlocks = m_pVIS->m_iNumLowBlocks;
    }
    for (TINT i = 0; i < iNumBlocks; i++) {
        ppBlocks[i]->m_bUnused = TTRUE;
        if (a_eLODType == ATerrainLODType_High && ppBlocks[i]->m_pGroup == pCurrent) {
            ppBlocks[i]->UpdateLastAccessTime();
            ppBlocks[i]->m_bUnused = TFALSE;
        } else {
            for (TINT k = 0; k < m_pVIS->m_iNumGroups; k++) {
                if (pCurrent->m_peVisibility[k] == a_eLODType && ppBlocks[i]->m_pGroup == &m_pVIS->m_pGroups[k]) {
                    ppBlocks[i]->UpdateLastAccessTime();
                    ppBlocks[i]->m_bUnused = TFALSE;
                }
            }
        }
    }
}

void ATerrainInterface::Render()
{
    if (!m_pVIS)
        return;
    m_pVIS->m_pPersistantBlock->UpdateLastAccessTime();
    if (!TRenderInterface::GetSingleton()->GetCurrentContext()->m_pCamera)
        return;
    if (m_iCurrentGroup >= m_pVIS->m_iNumGroups || m_iCurrentGroup < 0)
        m_iCurrentGroup = 0;

    ATerrainVISGroup *pCurrent = &m_pVIS->m_pGroups[m_iCurrentGroup];
    if (!m_pOrderDVIS) {
        if (pCurrent->IsLODLoaded(ATerrainLODType_High)) {
            for (TINT i = 0; i < pCurrent->m_iNumHighModels; i++)
                pCurrent->m_appModels[ATerrainLODType_High][i]->Render();
        } else if (pCurrent->IsLODLoaded(ATerrainLODType_Low) == TTRUE) {
            for (TINT i = 0; i < pCurrent->m_iNumLowModels; i++)
                pCurrent->m_appModels[ATerrainLODType_Low][i]->Render();
        }
    }
    for (TINT i = 0; i < m_pVIS->m_iNumGroups; i++) {
        TINT eLODType = pCurrent->m_peVisibility[i];
        if (eLODType >= 0) {
            ATerrainVISGroup *pGroup = &m_pVIS->m_pGroups[i];
            TINT iNumModels = pGroup->GetLODCount(eLODType);
            if (pGroup->IsLODLoaded(eLODType) == TTRUE && pGroup->IsLODReady(eLODType) == TTRUE && iNumModels > 0) {
                for (TINT k = 0; k < iNumModels; k++) {
                    if (!pGroup->m_appModels[eLODType][k]->IsFlagSet(ATerrainSection::FLAG_Glow))
                        pGroup->m_appModels[eLODType][k]->Render();
                }
            } else if (pGroup->IsLODLoaded(ATerrainLODType_Low) == TTRUE && pGroup->IsLODReady(ATerrainLODType_Low) == TTRUE) {
                for (TINT k = 0; k < pGroup->m_iNumLowModels; k++) {
                    if (!pGroup->m_appModels[ATerrainLODType_Low][k]->IsFlagSet(ATerrainSection::FLAG_Glow))
                        pGroup->m_appModels[ATerrainLODType_Low][k]->Render();
                }
            }
        }
    }
}

void ATerrainInterface::MoveAllFinishedJobs(JobList &a_rFreeJobs, JobList &a_rUsedJobs)
{
    JobList::Iterator it;
    JobList::Iterator end = a_rUsedJobs.End();
    JobList::Iterator next = a_rUsedJobs.Begin();
    it = next;
    while (it != end) {
        next++;
        if (it->m_pJob->IsFinished()) {
            JobSlot *pSlot = it;
            a_rUsedJobs.Erase(it);
            pSlot->InsertAfter(a_rFreeJobs.End());
        }
        it = next;
    }
}

static TBOOL GetPlayerPosition(TVector4 &a_rvPosition, TFLOAT &a_rfDistance)
{
    switch (g_iTerrainPositionSource) {
    case ATerrainInterface::POSITION_Camera: {
        a_rfDistance = 100.0f;
        ACamera *pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
        if (pCamera) {
            a_rvPosition = pCamera->m_oMatrix.m_mMatrix.GetTranslation();
            return TTRUE;
        }
        break;
    }
    case ATerrainInterface::POSITION_Player: {
        a_rfDistance = 12.0f;
        TINT iPlayer = APlayerManager::ms_pSingleton->m_iMainPlayer;
        if (APlayerManager::ms_pSingleton->GetPlayerAt(iPlayer) && APlayerManager::ms_pSingleton->GetPlayerAt(iPlayer)->m_pPlayer) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(iPlayer)->m_pPlayer;
            if (pPlayer->m_bInDeathZone) {
                a_rvPosition = pPlayer->m_vRespawnPoint;
                a_rvPosition.y -= 0.2f;
            } else {
                a_rvPosition = pPlayer->GetPosition();
                a_rvPosition.y -= 0.2f;
            }
            return TTRUE;
        }
        break;
    }
    case ATerrainInterface::POSITION_Start: {
        a_rfDistance = 20.0f;
        const TVector4 &rcStart = AGameEventManager::ms_pSingleton->GetStartPosition();
        a_rvPosition = rcStart + TVector4::VEC_NEGY * 2.0f;
        return TTRUE;
    }
    }
    return TFALSE;
}

void ATerrainInterface::DestroyModelData(ATerrainSection *a_pModel)
{
    if (a_pModel->T2SList<ATerrainSection>::Node::IsLinked()) {
        ACollisionObject &rCollision = a_pModel->m_oCollisionObject;
        if (rCollision.IsLinked()) {
            rCollision.Remove();
            rCollision.m_pModelInstance = TNULL;
        }
        T2SList<ATerrainSection>::Iterator it(a_pModel);
        m_llModels.Erase(it);
    }
    delete a_pModel;
}

void ATerrainSection::Render()
{
    if (m_bCreated) {
        m_pSceneObject->m_eFlags |= TModelSceneObject::FLAGS_SKELETON_UPDATE;
        m_pSceneObject->RenderIfVisible();
    }
}

ATerrainSection::~ATerrainSection()
{
    delete m_pCollisionMeshes;
    m_pCollisionMeshes = TNULL;
    if (m_pSceneObject) {
        m_pSceneObject->Delete();
        m_pSceneObject = TNULL;
    }
}

void ATerrainSection::SetCreated(TBOOL a_bCreated) { m_bCreated = a_bCreated; }

// A removed function; only its number is left.
static TSTRIPPED TFLOAT ATerrainInterface_Stripped2() { return -1.0f; }
