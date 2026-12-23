// Unit 0x7F0C8D90-0x7F0C91E0: looks up an entity's properties by name
// (include/game/AEntityParams.h).
#include <new>
#include "game/AEntityParams.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector4.h"

TBOOL AEntityParams::Unk7F0C8D90(TINT *a_pOut, const TCHAR *a_szName)
{
    TINT iLength = TStringManager::String8Length(a_szName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_szName != TNULL && iLength == m_pEntries[i].m_iNameLength &&
            TStringManager::String8CompareNoCase(m_pEntries[i].m_szName, a_szName, iLength) == 0) {
            *a_pOut = m_pEntries[i].m_uValue.m_iValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F0C8E44(TFLOAT *a_pOut, const TCHAR *a_szName)
{
    TINT iLength = TStringManager::String8Length(a_szName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_szName != TNULL && iLength == m_pEntries[i].m_iNameLength &&
            TStringManager::String8CompareNoCase(m_pEntries[i].m_szName, a_szName, iLength) == 0) {
            *a_pOut = m_pEntries[i].m_uValue.m_fValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F0C8EF8(TBOOL *a_pOut, const TCHAR *a_szName)
{
    TINT iLength = TStringManager::String8Length(a_szName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_szName != TNULL && iLength == m_pEntries[i].m_iNameLength &&
            TStringManager::String8CompareNoCase(m_pEntries[i].m_szName, a_szName, iLength) == 0) {
            *a_pOut = m_pEntries[i].m_uValue.m_bValue != 0;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F0C8FBC(TVector4 *a_pOut, const TCHAR *a_szName)
{
    TINT iLength = TStringManager::String8Length(a_szName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_szName != TNULL && iLength == m_pEntries[i].m_iNameLength &&
            TStringManager::String8CompareNoCase(m_pEntries[i].m_szName, a_szName, iLength) == 0) {
            *a_pOut = *(TVector4 *)m_pEntries[i].m_uValue.m_pValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F0C908C(TINT *a_pOut, const TCHAR *a_szName)
{
    return Unk7F0C8D90(a_pOut, a_szName);
}

TBOOL AEntityParams::Unk7F0C90AC(TFLOAT *a_pOut, const TCHAR *a_szName)
{
    return Unk7F0C8E44(a_pOut, a_szName);
}

TBOOL AEntityParams::Unk7F0C90CC(TBOOL *a_pOut, const TCHAR *a_szName)
{
    return Unk7F0C8EF8(a_pOut, a_szName);
}

TBOOL AEntityParams::Unk7F0C90EC(TVector4 *a_pOut, const TCHAR *a_szName)
{
    return Unk7F0C8FBC(a_pOut, a_szName);
}

TBOOL AEntityParams::Unk7F0C910C(const TCHAR **a_ppOut, const TCHAR *a_szName)
{
    TINT iLength = TStringManager::String8Length(a_szName);
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_szName != TNULL && iLength == m_pEntries[i].m_iNameLength &&
            TStringManager::String8CompareNoCase(m_pEntries[i].m_szName, a_szName, iLength) == 0) {
            *a_ppOut = m_pEntries[i].m_uValue.m_szValue;
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AEntityParams::Unk7F0C91C0(const TCHAR **a_ppOut, const TCHAR *a_szName)
{
    return Unk7F0C910C(a_ppOut, a_szName);
}
