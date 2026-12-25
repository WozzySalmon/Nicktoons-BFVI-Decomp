// A model file and its instances (OpenToshi's AModel2).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ASkinShader.h"
#include "game/AModel.h"
#include "game/AAssetStreaming.h"
#include "game/AModelInstance.h"
#include "game/ACollisionModelSet.h"
#include "toshi/TManagedModel.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TTRB.h"
#include "toshi/TModelSceneObject.h"

// The name of the model that is loaded now, in front of its symbols.
extern const TCHAR *g_szLoadingAsset;

typedef T2DList<AModelInstance> Instances;

static inline TModelSceneObject *CreateSceneObject(TManagedModel *a_pModel)
{
    TModelSceneObject *pObject = a_pModel->CreateSceneObject("res");
    // Not SetFadeDistances: that one stores the end first.
    TFLOAT fStart = 200.0f;
    TFLOAT fEnd = 210.0f;
    pObject->m_fFadeStart = fStart;
    pObject->m_fFadeEnd = fEnd;
    pObject->m_fFadeRangeInv = 1.0f / (fEnd - fStart);
    pObject->EnableDistanceCulling();
    return pObject;
}

AModel::AModel(const TCHAR *a_szFileName) : m_pModel(TNULL), m_strFileName(a_szFileName), m_pCollision(TNULL), m_pJob(TNULL), m_uiFlags(FLAG_Render)
{
}

AModel::~AModel()
{
    Unload();
}

void AModel::Update()
{
    if (m_pJob != TNULL && m_pJob->IsFinished()) {
        if (m_pModel->GetModel()->m_iNumCollisionMeshes != 0) {
            m_pCollision = new ACollisionModelSet();
            m_pCollision->Create(m_pModel->GetModel());
        }
        Instances::Iterator it, itEnd;
        it = m_lInstances.Begin();
        itEnd = m_lInstances.End();
        for (; it != itEnd; ++it) {
            TModelSceneObject *pObject = CreateSceneObject(m_pModel);
            it->SetSceneObject(pObject);
        }
        AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
        m_pJob = TNULL;
        m_uiFlags |= FLAG_Loaded;
    }
}

void AModel::Load()
{
    if (m_pJob == TNULL) {
        m_pModel = new TManagedModel();
        m_pJob = static_cast<AModelLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_Model));
        m_pJob->InitJob(m_pModel, new TTRB(), m_strFileName.GetBuffer());
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
    }
}

void AModel::LoadFromTRB(const TCHAR *a_szName, TTRB *a_pTRB)
{
    m_pModel = new TManagedModel();
    g_szLoadingAsset = a_szName;
    TModel *pModel = TRenderInterface::ms_pSingleton->CreateModel(a_szName, 0);
    pModel->LoadTRB(a_pTRB, TFALSE);
    m_pModel->SetModel(pModel);
    if (m_pModel->GetModel()->m_iNumCollisionMeshes != 0) {
        m_pCollision = new ACollisionModelSet();
        m_pCollision->Create(m_pModel->GetModel());
    }
    g_szLoadingAsset = TNULL;
    Instances::Iterator it, itEnd;
    it = m_lInstances.Begin();
    itEnd = m_lInstances.End();
    for (; it != itEnd; ++it) {
        TModelSceneObject *pObject = CreateSceneObject(m_pModel);
        it->SetSceneObject(pObject);
    }
    m_uiFlags |= FLAG_Loaded;
    m_uiFlags |= FLAG_Keep;
}

void AModel::Unload()
{
    if (m_pModel != TNULL) {
        static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->WaitForEndOfRender();
        Instances::Iterator it, itEnd;
        it = m_lInstances.Begin();
        itEnd = m_lInstances.End();
        for (; it != itEnd; ++it)
            it->ReleaseSceneObject();
        delete m_pCollision;
        m_pCollision = TNULL;
        delete m_pModel;
        m_pModel = TNULL;
        m_uiFlags &= ~FLAG_Loaded;
    }
}

AModelInstance *AModel::CreateInstance(TBOOL a_bSounds)
{
    AModelInstance *pInstance = new AModelInstance(this, a_bSounds);
    if (IsFlagged(FLAG_Loaded))
        pInstance->SetSceneObject(CreateSceneObject(m_pModel));
    m_lInstances.PushBack(pInstance);
    return pInstance;
}

void AModel::DestroyInstance(AModelInstance *a_pInstance)
{
    a_pInstance->Remove();
    delete a_pInstance;
}

void AModel::RenderAllInstances()
{
    Instances::Iterator it, itEnd;
    it = m_lInstances.Begin();
    itEnd = m_lInstances.End();
    for (; it != itEnd; ++it) {
        if (it->IsRenderable())
            it->Render();
    }
}

void AModel::RenderLoadingScreenInstances()
{
    Instances::Iterator it, itEnd;
    it = m_lInstances.Begin();
    itEnd = m_lInstances.End();
    for (; it != itEnd; ++it) {
        if (it->IsFlagged(AModelInstance::FLAG_RenderOnLoadingScreen))
            it->Render();
    }
}

TFLOAT AModel::UnkStripped() { return -1.0f; }
