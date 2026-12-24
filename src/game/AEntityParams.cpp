// Unit 0x7F0C8D90-0x7F0C91E0: looks up an entity's properties by name
// (include/game/AEntityParams.h).
#include <new>
#include "game/AEntityParams.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector4.h"

TBOOL AEntityParams::GetValue(TINT *a_pOut, const TCHAR *a_szName)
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

TBOOL AEntityParams::GetValue(TFLOAT *a_pOut, const TCHAR *a_szName)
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

TBOOL AEntityParams::GetBoolValue(TBOOL *a_pOut, const TCHAR *a_szName)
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

TBOOL AEntityParams::GetValue(TVector4 *a_pOut, const TCHAR *a_szName)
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

TBOOL AEntityParams::GetInt(TINT *a_pOut, const TCHAR *a_szName)
{
    return GetValue(a_pOut, a_szName);
}

TBOOL AEntityParams::GetFloat(TFLOAT *a_pOut, const TCHAR *a_szName)
{
    return GetValue(a_pOut, a_szName);
}

TBOOL AEntityParams::GetBool(TBOOL *a_pOut, const TCHAR *a_szName)
{
    return GetBoolValue(a_pOut, a_szName);
}

TBOOL AEntityParams::GetVector(TVector4 *a_pOut, const TCHAR *a_szName)
{
    return GetValue(a_pOut, a_szName);
}

TBOOL AEntityParams::GetValue(const TCHAR **a_ppOut, const TCHAR *a_szName)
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

TBOOL AEntityParams::GetString(const TCHAR **a_ppOut, const TCHAR *a_szName)
{
    return GetValue(a_ppOut, a_szName);
}
