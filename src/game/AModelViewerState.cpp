// The model viewer.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TKeyframeLibraryManager.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TSkeleton.h"
#include "toshi/TTRB.h"
#include "toshi/TModelSceneObject.h"
#include "game/AInputMap.h"
#include "game/AAssetStreaming.h"
#include "game/AMainThreadJob.h"
#include "game/AModel.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/ATextureLibraryManager.h"
#include "game/ATRBResourceFactory.h"
#include "game/AModelViewerState.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"

AModelViewerState::AModelViewerState()
    : m_iUnused2C(0), m_bLoaded(TFALSE), m_iSequence(-1)
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Menu);
}

AModelViewerState::~AModelViewerState() {}

// How many animations the model has.
static inline TINT16 GetSequenceCount(TModelAnimInterface *a_pAnimations)
{
    if (a_pAnimations->m_pSkeleton == TNULL)
        return 0;
    return a_pAnimations->m_pSkeleton->GetSkeleton()->m_iSequenceCount;
}

TBOOL AModelViewerState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (!m_bLoaded) {
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs()) {
            m_pModel = AModelFactory::ms_pSingleton->CreateInstance("data/WorldModel.trb", TTRUE);
            m_bLoaded = TTRUE;
            m_pKeyframes = m_pKeyframesJob->m_pLibrary;
            m_pTextures = m_pTexturesJob->m_pLibrary;
        }
    } else {
        if (m_pModel->m_pModel->IsLoaded()) {
            m_pModel->m_pSceneObject->SetOpacity(1.0f);
            m_pModel->SetVisible(TTRUE);
        }
        m_pModel->Update(a_fDeltaTime);
        TModelAnimInterface *pAnimations = m_pModel->m_pAnimInterface;
        if (pAnimations && GetSequenceCount(pAnimations) != 0) {
            if (m_iSequence == -1) {
                m_iSequence = 0;
                pAnimations->AddAnim(0, 0.15f, 1.0f, 1.0f);
            } else if (!pAnimations->GetAnimation(m_iSequence)) {
                m_iSequence++;
                if (m_iSequence >= GetSequenceCount(pAnimations))
                    m_iSequence = 0;
                pAnimations->SetInvalidPose();
                pAnimations->AddAnim(m_iSequence, 0.15f, 1.0f, 1.0f);
            }
        }
        if (AInputManager2::ms_pSingleton->GetButtonDown(AInputMap::ACTION_Confirm, AInputManager2::ms_pSingleton->m_aControllers[0]))
            PlayNext();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AModelViewerState::PlayNext()
{
    TModelAnimInterface *pAnimations = m_pModel->m_pAnimInterface;
    if (pAnimations) {
        m_iSequence++;
        if (m_iSequence >= GetSequenceCount(pAnimations))
            m_iSequence = 0;
        pAnimations->SetInvalidPose();
        pAnimations->AddAnim(m_iSequence, 0.15f, 1.0f, 1.0f);
    }
}

void AModelViewerState::OnInsertion()
{
    new ATRBResourceFactory();
    AGameState::OnInsertion();
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->LookAt(TVector4(5.0f, -5.0f, 0.0f, 1.0f), TVector4(0.0f, 0.0f, 0.0f, 1.0f));
    m_pKeyframesJob = (AKeyframeLibLoaderJob *)AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_KeyframeLib);
    m_pTexturesJob = (AMatLibLoaderJob *)AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_MatLib);
    m_pKeyframesJob->InitJob("data/WorldModel.tkl");
    m_pTexturesJob->InitJob("data/WorldModel.ttl", new TTRB());
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pKeyframesJob);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pTexturesJob);
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(ACameraManager::CAMERA_Free);
}

void AModelViewerState::OnRemoval()
{
    AAssetStreaming::ms_pSingleton->FreeJob(m_pKeyframesJob);
    AAssetStreaming::ms_pSingleton->FreeJob(m_pTexturesJob);
    AModelFactory::ms_pSingleton->DestroyInstance(m_pModel);
    delete ATRBResourceFactory::ms_pSingleton;
    TRenderInterface::ms_pSingleton->m_oKeyframeLibraryManager.UnloadLibrary(m_pKeyframes);
    ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_pTextures);
    AGameState::OnRemoval();
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT AModelViewerState_Stripped() { return -1.0f; }
