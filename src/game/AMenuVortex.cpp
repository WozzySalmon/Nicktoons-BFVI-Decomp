// Unit 0x7F072E50-0x7F07347C: AMenuVortex (include/game/AMenuVortex.h), the
// vortex behind the menus.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAssetStreaming.h"
#include "game/ACamera.h"
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/ATextureLibraryManager.h"
#include "game/AWorldMaterialHAL.h"
#include "game/AMenuVortex.h"
#include "toshi/TLoadingCallback.h"
#include "game/ACameraManager.h"
#include "toshi/TResetMonitor.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTRB.h"
#include "toshi/TModelSceneObject.h"
#include "toshi/TMathConstants.h"

void VISetBlack(TINT a_iArg) __asm__("VISetBlack");

AMenuVortex *AMenuVortex::ms_pSingleton = TNULL;
// How often it was drawn (only the first time counts).
static TINT s_iRendered = 0;

AMenuVortex::AMenuVortex()
    : m_pTexturesJob(TNULL), m_pKeyframesJob(TNULL), m_pModel(TNULL), m_pInstance(TNULL), m_pTextures(TNULL), m_pKeyframes(TNULL),
      m_bBehindWorld(TTRUE), m_fAlpha(1.0f), m_bShown(TFALSE)
{
    ms_pSingleton = this;
}

AMenuVortex::~AMenuVortex() { ms_pSingleton = TNULL; }

void AMenuVortex::Load()
{
    AAssetStreaming *pStreaming = AAssetStreaming::ms_pSingleton;
    m_pTexturesJob = static_cast<AMatLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_MatLib));
    m_pKeyframesJob = static_cast<AKeyLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_KeyframeLibStream));
    m_pTexturesJob->InitJob("data/gui/gui.ttl", new TTRB());
    m_pKeyframesJob->InitJob("data/gui/gui.tkl", TNULL);
    pStreaming->AddMainThreadJob(m_pTexturesJob);
    pStreaming->AddMainThreadJob(m_pKeyframesJob);
    while (pStreaming->HasActiveJobs()) {
        TLoadingCallback::ms_pInstance->InvokeCallback();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        pStreaming->Update(0.0f);
    }
    m_pTextures = m_pTexturesJob->m_pLibrary;
    m_pKeyframes = m_pKeyframesJob->m_oStreamJob.m_pLibrary;
    pStreaming->FreeJob(m_pTexturesJob);
    pStreaming->FreeJob(m_pKeyframesJob);

    m_pModel = new AModel("data/gui/vortex.trb");
    m_pModel->Load();
    while (!m_pModel->IsLoaded()) {
        TLoadingCallback::ms_pInstance->InvokeCallback();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        pStreaming->Update(0.0f);
        m_pModel->Update();
    }
    m_pInstance = m_pModel->CreateInstance(TFALSE);
}

void AMenuVortex::Unload()
{
    m_pModel->DestroyInstance(m_pInstance);
    delete m_pModel;
    TRenderInterface::ms_pSingleton->m_oKeyframeLibraryManager.UnloadLibrary(m_pKeyframes);
    ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_pTextures);
}

void AMenuVortex::Render(TFLOAT a_fDistance)
{
    if (!m_pModel)
        return;
    if (s_iRendered <= 0) {
        s_iRendered++;
        VISetBlack(1);
    } else {
        VISetBlack(0);
    }
    ACamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    if (g_fDefaultFOV < pCamera->m_oMatrix.m_fFOV)
        a_fDistance -= 2.0f;
    TMatrix44 oMatrix = pCamera->GetMatrix();
    oMatrix.GetTranslation() += oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * a_fDistance;
    oMatrix.RotateX2(g_fHalfPi);
    m_pInstance->SetMatrix(oMatrix);
    SetScale(m_pInstance, 10.0f);
    m_pInstance->m_pSceneObject->SetOpacity(m_fAlpha);
    m_pModel->RenderAllInstances();
}

void AMenuVortex::Update(TFLOAT a_fDeltaTime)
{
    a_fDeltaTime = TMath::Min(1.0f / 60.0f, a_fDeltaTime);
    TModelLOD &rLOD = m_pInstance->m_pSceneObject->m_pModelInstance->GetModel()->m_LODs[0];
    for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
        AWorldMaterialHAL *pMaterial = (AWorldMaterialHAL *)rLOD.ppMeshes[i]->m_pMaterial;
        pMaterial->m_aiStageModes[0] = AWorldMaterialHAL::STAGE_Default;
        pMaterial->m_aiStageModes[1] = AWorldMaterialHAL::STAGE_Additive;
        TFLOAT fU, fV;
        pMaterial->GetTextureOffset(&fU, &fV, 0);
        fU += a_fDeltaTime * 0.25f;
        if (fU > 1.0f)
            fU -= 1.0f;
        fV -= a_fDeltaTime * 0.25f;
        if (fV < 0.0f)
            fV += 1.0f;
        pMaterial->SetTextureOffset(0, fU, fV);
        pMaterial->GetTextureOffset(&fU, &fV, 1);
        fV -= a_fDeltaTime * 0.1f;
        if (fV < 0.0f)
            fV += 1.0f;
        pMaterial->SetTextureOffset(1, 0.0f, fV);
        pMaterial->DisableDepthTest(0);
        pMaterial->DisableDepthTest(1);
    }
}
