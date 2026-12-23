// Unit 0x7F0C4BA0-0x7F0C50AC: the level's table of entity types
// (include/game/TUnk7F0C4BA0.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F0C4BA0.h"
#include "toshi/TStringManager.h"

extern "C" TINT strcmp(const TCHAR *a_szA, const TCHAR *a_szB);
extern "C" TINT fn_80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...); // sprintf

TUnk7F0C4BA0::TUnk7F0C4BA0()
{
    m_pTable = TNULL;
    m_pTRB = TNULL;
    ms_pSingleton = this;
}

TUnk7F0C4BA0::~TUnk7F0C4BA0()
{
    ms_pSingleton = TNULL;
}

TTRB *TUnk7F0C4BA0::LoadFile(const TCHAR *a_szName)
{
    TCHAR szPath[128];
    fn_80007FF0(szPath, "data/entities/%s", a_szName);
    TTRB *pTRB = new TTRB();
    pTRB->Load(szPath, 0);
    return pTRB;
}

void TUnk7F0C4BA0::Load(const TCHAR *a_szPath)
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = new TTRB();
    m_pTRB->Load(a_szPath, 0);
    m_pTable = (Table *)m_pTRB->GetSymbolAddress("Main");
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szUnk04)
            pEntry->m_pUnk18 = LoadFile(pEntry->m_szUnk04);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szUnk08)
            pEntry->m_pUnk1C = LoadFile(pEntry->m_szUnk08);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szUnk0C)
            pEntry->m_pUnk20 = LoadFile(pEntry->m_szUnk0C);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szUnk10)
            pEntry->m_pUnk24 = LoadFile(pEntry->m_szUnk10);
    }
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_szUnk14)
            pEntry->m_pUnk28 = LoadFile(pEntry->m_szUnk14);
    }
}

void TUnk7F0C4BA0::Unload()
{
    for (TINT i = 0; i < m_pTable->m_iCount; i++) {
        Entry *pEntry = &m_pTable->m_pEntries[i];
        if (pEntry->m_pUnk18)
            delete pEntry->m_pUnk18;
        if (pEntry->m_pUnk1C)
            delete pEntry->m_pUnk1C;
        if (pEntry->m_pUnk20)
            delete pEntry->m_pUnk20;
        if (pEntry->m_pUnk24)
            delete pEntry->m_pUnk24;
        if (pEntry->m_pUnk28)
            delete pEntry->m_pUnk28;
    }
    m_pTable = TNULL;
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
}

TUnk7F0C4BA0::Entry *TUnk7F0C4BA0::Find(const TCHAR *a_szName)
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

TTRB *TUnk7F0C4BA0::Unk7F0C4FF8(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk18;
}

TTRB *TUnk7F0C4BA0::Unk7F0C501C(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk28;
}

TTRB *TUnk7F0C4BA0::Unk7F0C5040(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk1C;
}

TTRB *TUnk7F0C4BA0::Unk7F0C5064(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk20;
}

TTRB *TUnk7F0C4BA0::Unk7F0C5088(const TCHAR *a_szName)
{
    return Find(a_szName)->m_pUnk24;
}
