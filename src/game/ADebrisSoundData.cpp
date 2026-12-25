// Unit 0x7F013714-0x7F013A94: ADebrisSoundData, the sounds of the debris.
#include <new>
#include "game/ADebrisSoundData.h"
#include "game/AGameEventManager.h"
#include "game/AAssetStreaming.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"

ADebrisSoundData *ADebrisSoundData::ms_pSingleton = TNULL;


ADebrisSoundData::ADebrisSoundData()
    : m_pLoadJob(TNULL), m_pTRB(TNULL), m_pData(TNULL)
{
}

ADebrisSoundData::~ADebrisSoundData()
{
    Unload();
    m_oNames.Destroy();
}

void ADebrisSoundData::Load()
{
    TString8 strPath("data/sound/DebrisSoundData.trb");
    ATRBLoaderJob *pJob = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));
    m_pLoadJob = pJob;
    pJob->InitJob(new TTRB(), strPath);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pLoadJob);
}

TBOOL ADebrisSoundData::IsLoaded()
{
    if (m_pLoadJob && m_pLoadJob->IsFinished()) {
        m_pTRB = m_pLoadJob->GetTRB();
        m_pData = static_cast<Data *>(m_pTRB->GetSymbolAddress("DebrisNamesData"));
        if (!m_pData)
            return TFALSE;
        AAssetStreaming::ms_pSingleton->FreeJob(m_pLoadJob);
        m_pLoadJob = TNULL;
        CreateTable();
        return TTRUE;
    }
    return TFALSE;
}

void ADebrisSoundData::Unload()
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

const TCHAR *ADebrisSoundData::GetSound(const TCHAR *a_szName)
{
    TINT iLevel = AGameEventManager::ms_pSingleton->m_iLevel;
    THashTable::HashNode *pNode;
    if (iLevel != -1) {
        TCHAR szName[0x80];
        TStringManager::String8Copy(szName, a_szName, sizeof(szName));
        pNode = m_oNames.Find(szName);
        if (!pNode)
            return "";
    } else {
        return "";
    }
    return m_pData->m_pEntries[pNode->iItemIndex].m_pszSounds[iLevel];
}

void ADebrisSoundData::CreateTable()
{
    TINT iCount = m_pData->m_iCount;
    m_oNames.Create(iCount, 0x80, iCount, iCount);
    m_oNames.SetItemCompareFunction(CompareNames);
    for (TINT i = 0; i < iCount; i++) {
        TCHAR szName[0x80];
        TStringManager::String8Copy(szName, m_pData->m_pEntries[i].m_szName, sizeof(szName));
        m_oNames.Insert(szName);
    }
}

TBOOL ADebrisSoundData::CompareNames(void *a_pName1, void *a_pName2, TINT a_iSize)
{
    return TStringManager::String8Compare((const TCHAR *)a_pName1, (const TCHAR *)a_pName2, -1) == 0;
}
