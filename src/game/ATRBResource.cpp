// Unit 0x7F0CB4CC-0x7F0CB7D4: the data files that several things share
// (include/game/ATRBResourceFactory.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/ATRBResourceFactory.h"

ATRBResourceFactory *ATRBResourceFactory::ms_pSingleton = TNULL;

// The compiler wrote these out at the end of the unit instead of inlining them.
template <>
TINT ATRBResourceFactory::Files::Count() const;
template <>
ATRBResource *&ATRBResourceFactory::Files::AtUnsafe(TINT a_iIndex);
template <>
void ATRBResourceFactory::Files::Reset();

ATRBResourceFactory::ATRBResourceFactory()
    : m_oFiles(-1)
{
}

ATRBResourceFactory::~ATRBResourceFactory()
{
    for (TINT i = 0; i < m_oFiles.Count(); i++)
        delete m_oFiles.AtUnsafe(i);
    m_oFiles.Reset();
}

ATRBResource *ATRBResourceFactory::Imp_GetResource(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_oFiles.Count(); i++) {
        if (m_oFiles.AtUnsafe(i)->m_strName.CompareNoCase(a_szName, -1) == 0) {
            if (!m_oFiles.AtUnsafe(i)->m_bLoaded)
                m_oFiles.AtUnsafe(i)->Reload();
            return m_oFiles.AtUnsafe(i);
        }
    }
    return TNULL;
}

void ATRBResourceFactory::DestroyResource(ATRBResource *a_pResource)
{
    a_pResource->m_iUsers--;
    if (a_pResource->m_iUsers == 0) {
        a_pResource->m_oTRB.Close();
        a_pResource->m_bLoaded = TFALSE;
        a_pResource->m_pMain = TNULL;
    }
}

void ATRBResource::Reload()
{
    if (m_bLoaded)
        m_oTRB.Close();
    TString8 strFile(m_strPath);
    strFile += "/";
    strFile += GetExtension();
    m_oTRB.Load(strFile.GetBuffer(), 0);
    m_bLoaded = TTRUE;
    m_pMain = m_oTRB.GetSymbolAddress("Main");
}

void *ATRBResource::GetTRBData(const TCHAR *a_szSymbol)
{
    if (m_bLoaded) {
        void *pData = m_oTRB.GetSymbolAddress(a_szSymbol);
        if (!pData)
            pData = m_pMain;
        return pData;
    }
    return TNULL;
}

template <>
TINT ATRBResourceFactory::Files::Count() const
{
    return m_iTop + 1;
}

template <>
ATRBResource *&ATRBResourceFactory::Files::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
void ATRBResourceFactory::Files::Reset()
{
    m_iTop = -1;
}
