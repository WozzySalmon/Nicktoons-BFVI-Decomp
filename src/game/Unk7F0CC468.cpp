// Unit 0x7F0CC468-0x7F0CC5C4: the paths of a level (TUnk80135554).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAssetStreaming.h"
#include "game/TUnk80135554.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"




TUnk80135554::TUnk80135554(const TCHAR *a_szFileName)
{
    lbl_80135554 = this;
    m_pJob = TNULL;
    m_pUnk08 = TNULL;
    m_pTRB = TNULL;
    m_pJob = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));
    m_pJob->InitJob(new TTRB(), a_szFileName);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
}

TUnk80135554::~TUnk80135554()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    lbl_80135554 = TNULL;
}

TBOOL TUnk80135554::Update()
{
    if (m_pJob->IsFinished()) {
        m_pTRB = m_pJob->GetTRB();
        m_pUnk08 = (TUnk80135554Data *)m_pTRB->GetSymbolAddress("Main");
        AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
        m_pJob = TNULL;
        return TTRUE;
    }
    return TFALSE;
}
