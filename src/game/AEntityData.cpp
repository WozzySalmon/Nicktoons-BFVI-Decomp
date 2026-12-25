// Unit 0x7F0C4BA0-0x7F0C50AC: the level's table of entity types
// (include/game/AEntityData.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/AEntityData.h"
#include "toshi/TStringManager.h"

AEntityData *AEntityData::ms_pSingleton = TNULL;

extern "C" TINT strcmp(const TCHAR *a_szA, const TCHAR *a_szB);
extern "C" TINT sprintf(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...) __asm__("fn_80007FF0");

AEntityData::AEntityData()
{
    m_pTable = TNULL;
    m_pTRB = TNULL;
    ms_pSingleton = this;
}

AEntityData::~AEntityData()
{
    ms_pSingleton = TNULL;
}

TTRB *AEntityData::LoadFile(const TCHAR *a_szName)
{
    TCHAR szPath[128];
    sprintf(szPath, "data/entities/%s", a_szName);
    TTRB *pTRB = new TTRB();
    pTRB->Load(szPath, 0);
    return pTRB;
}

void AEntityData::Load(const TCHAR *a_szPath)
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = new TTRB();
    m_pTRB->Load(a_szPath, 0);
    m_pTable = (Table *)m_pTRB->GetSymbolAddress("Main");
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szEntityFile)
            pEntry->m_pEntityTRB = LoadFile(pEntry->m_szEntityFile);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szPoseMapFile)
            pEntry->m_pPoseMapTRB = LoadFile(pEntry->m_szPoseMapFile);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szPoseFile)
            pEntry->m_pPoseTRB = LoadFile(pEntry->m_szPoseFile);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szStateFile)
            pEntry->m_pStateTRB = LoadFile(pEntry->m_szStateFile);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szFXBreakpointFile)
            pEntry->m_pFXBreakpointTRB = LoadFile(pEntry->m_szFXBreakpointFile);
    }
}

void AEntityData::Unload()
{
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_pEntityTRB)
            delete pEntry->m_pEntityTRB;
        if (pEntry->m_pPoseMapTRB)
            delete pEntry->m_pPoseMapTRB;
        if (pEntry->m_pPoseTRB)
            delete pEntry->m_pPoseTRB;
        if (pEntry->m_pStateTRB)
            delete pEntry->m_pStateTRB;
        if (pEntry->m_pFXBreakpointTRB)
            delete pEntry->m_pFXBreakpointTRB;
    }
    m_pTable = TNULL;
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
}

AEntityData::Entry *AEntityData::Find(const TCHAR *a_szName)
{
    TINT iStart;
    for (iStart = TStringManager::String8Length(a_szName) - 1; iStart >= 0; iStart--) {
        if (a_szName[iStart] == '/' || a_szName[iStart] == '\\') {
            iStart++;
            break;
        }
    }
    const TCHAR *szName = a_szName + iStart;
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (strcmp(pEntry->m_szName, szName) == 0)
            return pEntry;
    }
    return TNULL;
}

TTRB *AEntityData::GetEntityData(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pEntityTRB;
}

TTRB *AEntityData::GetFXBreakpointData(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pFXBreakpointTRB;
}

TTRB *AEntityData::GetPoseMapData(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pPoseMapTRB;
}

TTRB *AEntityData::GetPoseData(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pPoseTRB;
}

TTRB *AEntityData::GetStateData(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pStateTRB;
}
