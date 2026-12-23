// The names of the texts (Unite's game/Unk7F245558.cpp).
#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F087668.h"
#include "string.h"

TUnk7F087668 *TUnk7F087668::ms_pSingleton = TNULL;

TUnk7F087668::TUnk7F087668(const TCHAR *a_szPath)
{
    ms_pSingleton = this;
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_szPath, 0) != 0)
        delete m_pTRB;
    m_pNames = (Names *)m_pTRB->GetSymbolAddress("LocaleStrings");
}

TUnk7F087668::~TUnk7F087668()
{
    m_pTRB->Close();
    delete m_pTRB;
    ms_pSingleton = TNULL;
}

TINT TUnk7F087668::GetStringID(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        return -1;
    for (TINT i = 0; i < m_pNames->m_iCount; i++) {
        if (strcmp(m_pNames->m_ppNames[i], a_szName) == 0)
            return i;
    }
    return -1;
}
