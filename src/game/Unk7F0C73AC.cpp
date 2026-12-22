// Registers class AInvisibleEntity.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"
#include "game/TUnk7F005200.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80135080.h"
#include "toshi/TTRB.h"

class AInvisibleEntity {
    TDECLARE_CLASS();

public:
    void *Unk7F0C9A40();

private:
    TUINT8 m_aUnk90[0x90];
    void *m_pUnk90;
    TUINT8 m_aUnk94[0x8];
};

TDEFINE_CLASS_NORUNTIME(AInvisibleEntity, ABaseEntity, 0x0, 1);

extern TUnk80135080 *lbl_80135080;

class TUnk7F0C73AC {
public:
    TUnk7F0C73AC(const TCHAR *a_szPath);

    TUnk7F005200 *m_pUnk00;
    TTRB *m_pTRB04;
    TINT m_iUnk08;
    void *m_pUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
};

TUnk7F0C73AC::TUnk7F0C73AC(const TCHAR *a_szPath)
    : m_pUnk00(TNULL), m_pTRB04(TNULL), m_iUnk08(0), m_pUnk0C(TNULL), m_iUnk10(0), m_iUnk14(0)
{
    m_pTRB04 = new TTRB();
    m_pUnk00 = lbl_80135080->Unk7F005464(3);

    TString8 strPath(a_szPath);
    strPath += "LevelData.trb";

    TString8 *pPath = &strPath;
    m_pUnk00->Unk7F0063A0(m_pTRB04, pPath->m_pBuffer);
    lbl_80135080->Unk7F005838(m_pUnk00);
}

class TUnk7F0C73AC0;
class TUnk7F0C73AC1;

template <>
void T2DList<TUnk7F0C73AC0>::Unk7F05EC1C()
{
    T2GenericDList::Clear();
}

template <>
void T2DList<TUnk7F0C73AC1>::Unk7F05EC1C()
{
    T2GenericDList::Clear();
}

template <>
TBOOL T2DList<TUnk7F0C73AC0>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<TUnk7F0C73AC0>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

template <>
TBOOL T2DList<TUnk7F0C73AC1>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <>
T2DList<TUnk7F0C73AC1>::Iterator::Iterator(const T2DList *a_pList)
    : m_pNode(a_pList->m_oRoot.m_pNext)
{
}

void *AInvisibleEntity::Unk7F0C9A40()
{
    return m_pUnk90;
}

TBOOL TUnk7F069E78::Unk7F0C8D90(TINT *a_pOut, const TCHAR *a_szName)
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

TBOOL TUnk7F069E78::Unk7F0C8E44(TFLOAT *a_pOut, const TCHAR *a_szName)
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

TBOOL TUnk7F069E78::Unk7F0C8EF8(TBOOL *a_pOut, const TCHAR *a_szName)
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

TBOOL TUnk7F069E78::Unk7F0C8FBC(TVector4 *a_pOut, const TCHAR *a_szName)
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

TBOOL TUnk7F069E78::Unk7F0C910C(const TCHAR **a_ppOut, const TCHAR *a_szName)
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

