// Unit 0x7F0CC468-0x7F0CC5C4: the paths of a level (AWaypointData).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAssetStreaming.h"
#include "game/AWaypointData.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"

AWaypointData *g_pWaypointData = TNULL;




AWaypointData::AWaypointData(const TCHAR *a_szFileName)
{
    g_pWaypointData = this;
    m_pJob = TNULL;
    m_pFile = TNULL;
    m_pTRB = TNULL;
    m_pJob = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));
    m_pJob->InitJob(new TTRB(), a_szFileName);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
}

AWaypointData::~AWaypointData()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    g_pWaypointData = TNULL;
}

TBOOL AWaypointData::Update()
{
    if (m_pJob->IsFinished()) {
        m_pTRB = m_pJob->GetTRB();
        m_pFile = (AWaypointDataFile *)m_pTRB->GetSymbolAddress("Main");
        AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
        m_pJob = TNULL;
        return TTRUE;
    }
    return TFALSE;
}
