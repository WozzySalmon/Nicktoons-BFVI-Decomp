// Unit 0x7F0CB4CC-0x7F0CB7D4: the data files that several things share
// (include/game/TUnk80135550.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80135550.h"

// The compiler wrote these out at the end of the unit instead of inlining them.
template <>
TINT TUnk80135550::Files::Count() const;
template <>
TUnk7F0CB69C *&TUnk80135550::Files::AtUnsafe(TINT a_iIndex);
template <>
void TUnk80135550::Files::Reset();

TUnk80135550::TUnk80135550()
    : m_oFiles(-1)
{
}

TUnk80135550::~TUnk80135550()
{
    for (TINT i = 0; i < m_oFiles.Count(); i++)
        delete m_oFiles.AtUnsafe(i);
    m_oFiles.Reset();
}

TUnk7F0CB69C *TUnk80135550::Find(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_oFiles.Count(); i++) {
        if (m_oFiles.AtUnsafe(i)->m_strName.CompareNoCase(a_szName, -1) == 0) {
            if (!m_oFiles.AtUnsafe(i)->m_bLoaded)
                m_oFiles.AtUnsafe(i)->Load();
            return m_oFiles.AtUnsafe(i);
        }
    }
    return TNULL;
}

void TUnk80135550::Release(TUnk7F0CB69C *a_pFile)
{
    a_pFile->m_iUsers--;
    if (a_pFile->m_iUsers == 0) {
        a_pFile->m_oTRB.Close();
        a_pFile->m_bLoaded = TFALSE;
        a_pFile->m_pMain = TNULL;
    }
}

void TUnk7F0CB69C::Load()
{
    if (m_bLoaded)
        m_oTRB.Close();
    TString8 strFile(m_strPath);
    strFile += "/";
    strFile += GetFileName();
    m_oTRB.Load(strFile.GetBuffer(), 0);
    m_bLoaded = TTRUE;
    m_pMain = m_oTRB.GetSymbolAddress("Main");
}

void *TUnk7F0CB69C::GetData(const TCHAR *a_szName)
{
    if (m_bLoaded) {
        void *pData = m_oTRB.GetSymbolAddress(a_szName);
        if (!pData)
            pData = m_pMain;
        return pData;
    }
    return TNULL;
}

template <>
TINT TUnk80135550::Files::Count() const
{
    return m_iTop + 1;
}

template <>
TUnk7F0CB69C *&TUnk80135550::Files::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <>
void TUnk80135550::Files::Reset()
{
    m_iTop = -1;
}
