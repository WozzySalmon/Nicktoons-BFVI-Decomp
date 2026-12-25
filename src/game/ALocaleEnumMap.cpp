// The names of the texts (Unite's game/ALocaleEnumMap.cpp).
#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "game/ALocaleEnumMap.h"
#include "string.h"

ALocaleEnumMap *ALocaleEnumMap::ms_pSingleton = TNULL;

ALocaleEnumMap::ALocaleEnumMap(const TCHAR *a_szPath)
{
    ms_pSingleton = this;
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_szPath, 0) != 0)
        delete m_pTRB;
    m_pNames = (Names *)m_pTRB->GetSymbolAddress("LocaleStrings");
}

ALocaleEnumMap::~ALocaleEnumMap()
{
    m_pTRB->Close();
    delete m_pTRB;
    ms_pSingleton = TNULL;
}

TINT ALocaleEnumMap::GetStringID(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        return -1;
    for (TINT i = 0; i < m_pNames->m_iCount; i++) {
        if (strcmp(m_pNames->m_ppNames[i], a_szName) == 0)
            return i;
    }
    return -1;
}
