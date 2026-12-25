// Unit 0x7F0940CC-0x7F09427C: AFXCompositionManager, as in OpenToshi (de Blob).
#include <new>
#include "toshi/TMemory.h"
#include "game/AFXCompositionManager.h"
#include "game/AAssetStreaming.h"
#include "toshi/TTRB.h"

AFXCompositionManager *TSingleton<AFXCompositionManager>::ms_pSingleton = TNULL;


AFXCompositionManager::AFXCompositionManager()
{
    m_pLoadJob = TNULL;
    m_pTRB = TNULL;
    m_pFXDataList = TNULL;
}

AFXCompositionManager::~AFXCompositionManager()
{
    UnLoad();
}

TBOOL AFXCompositionManager::Load(const TCHAR *a_szFileName)
{
    m_pLoadJob = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));
    m_pLoadJob->InitJob(new TTRB(), a_szFileName);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pLoadJob);
    return TTRUE;
}

TBOOL AFXCompositionManager::IsDoneLoading()
{
    if (m_pLoadJob && m_pLoadJob->IsFinished()) {
        m_pTRB = m_pLoadJob->GetTRB();
        m_pFXDataList = m_pTRB->GetSymbolAddress("FXData");
        if (m_pFXDataList == TNULL)
            return TFALSE;
        AAssetStreaming::ms_pSingleton->FreeJob(m_pLoadJob);
        m_pLoadJob = TNULL;
        return TTRUE;
    }
    return TFALSE;
}

void AFXCompositionManager::UnLoad()
{
    m_pFXDataList = TNULL;
    delete m_pTRB;
    m_pTRB = TNULL;
}

void AFXCompositionManager::Update(TFLOAT a_fDeltaTime)
{
}
