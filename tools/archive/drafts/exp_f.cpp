// Seeded unit game/Unk7F0AE88C.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "toshi/TStringManager.h"

class TUnk7F18DF4C {
public:
    TUnk7F18DF4C() __asm__("fn_7F18DF4C");
    void Unlink() __asm__("fn_7F18BD10");
    void SetText(const TCHAR *a_szText)
    {
        m_wszText = a_szText;
        m_bDimensionsDirty = TTRUE;
    }
    void RemoveSelf()
    {
        Unlink();
        m_pParent = TNULL;
    }

    TUINT8 m_aUnk00[0xc];
    void *m_pParent;
    TUINT8 m_aUnk10[0x64 - 0x10];
    const TCHAR *m_wszText;
    TUINT8 m_aUnk68[0x74 - 0x68];
    TBOOL m_bDimensionsDirty;
    TUINT8 m_aUnk78[0x7c - 0x78];
};

struct TUnk7F0AE88CItem {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
};

struct TUnk7F0AE88CData {
    TINT m_iCount;
    TINT m_iUnk04;
    TUnk7F0AE88CItem m_aItems[1];
};

class TUnk7F0AE88C {
public:
    void Unk7F0AF398() __asm__("fn_7F0AF398");
    void Unk7F0AEA48(TFLOAT a_fValue) __asm__("fn_7F0AEA48");
    TBOOL Unk7F0AEC4C(TFLOAT a_fDelta) __asm__("fn_7F0AEC4C");
    void Unk7F0AEAAC(TFLOAT a_fValue) __asm__("fn_7F0AEAAC");
    void Unk7F0AE94C() __asm__("fn_7F0AE94C");
    void Unk7F0AEC94() __asm__("fn_7F0AEC94");
    void Unk7F0AE9B8(TUnk7F0AE88CData *a_pData) __asm__("fn_7F0AE9B8");

    TUINT8 m_aUnk00[4];
    TUnk7F0AE88CData *m_pUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TUnk7F18DF4C m_oUnk14;
    TFLOAT m_fUnk90;
};

void TUnk7F0AE88C::Unk7F0AF398() {}

void TUnk7F0AE88C::Unk7F0AE9B8(TUnk7F0AE88CData *a_pData)
{
    Unk7F0AE94C();
    m_pUnk04 = a_pData;
    if (a_pData->m_iCount > 0) {
        if ((TFLOAT)a_pData->m_iUnk04 > m_fUnk0C * 0.001f) {
        } else {
            m_iUnk10 = a_pData->m_aItems[0].m_iUnk04;
        }
    }
    Unk7F0AEC94();
}

class TUnk7F0AED7C {
public:
    void *Unk7F0AF160(const TCHAR *a_szName) __asm__("fn_7F0AF160");
    void *Unk7F0AF360(TUINT32 a_uiSize) __asm__("fn_7F0AF360");
    static void *Unk7F0AF374(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData) __asm__("fn_7F0AF374");

    TUINT8 m_aUnk00[0x14];
    TTRB m_oTRB;
    TUINT8 *m_pUnk154;
    TUINT8 *m_pUnk158;
    void *m_pUnk15C;
};

void *TUnk7F0AED7C::Unk7F0AF160(const TCHAR *a_szName)
{
    return m_oTRB.GetSymbolAddress(a_szName);
}

void *TUnk7F0AED7C::Unk7F0AF360(TUINT32 a_uiSize)
{
    void *pOld = m_pUnk158;
    m_pUnk158 = m_pUnk158 + a_uiSize;
    return pOld;
}

void *TUnk7F0AED7C::Unk7F0AF374(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData)
{
    return static_cast<TUnk7F0AED7C *>(a_pUserData)->Unk7F0AF360(a_uiSize);
}

class ABaseMenuState {
public:
    void Unk7F050CE4(TINT a_iValue) __asm__("Unk7F050CE4__14ABaseMenuStatei");
};

class TUnk7F005200 {
public:
    void Unk7F0063A0(TTRB *a_pTRB, const TCHAR *a_szName) __asm__("fn_7F0063A0");
    TUINT8 m_aUnk00[8];
    TTRB *m_pUnk08;
    TUINT8 m_aUnk0C[0x20 - 0x0c];
    TTRB *m_pUnk20;
};

class TUnk80135080 {
public:
    TUnk7F005200 *Unk7F005464(TINT a_iType) __asm__("fn_7F005464");
    void Unk7F005838(TUnk7F005200 *a_pResource) __asm__("fn_7F005838");
    void Unk7F005490(TUnk7F005200 *a_pResource) __asm__("fn_7F005490");
};

extern TUnk80135080 *lbl_80135080 __asm__("lbl_80135080");

class TUnk7F0AF39CCount {
public:
    TINT Unk7F0050A8() __asm__("fn_7F0050A8");
};

class TUnk7F0AF39CMgr {
public:
    TUINT8 m_aUnk[4];
    TUnk7F0AF39CCount m_oCount;
};

extern TUnk7F0AF39CMgr *lbl_8013558C __asm__("lbl_8013558C");

struct TUnk7F0AF39CRecord {
    TINT m_aiUnk[4];
};

struct TUnk7F0AF39CMain {
    TINT m_iUnk;
    TUnk7F0AF39CRecord m_aRecords[1];
};

class TUnk7F0AF39C {
public:
    void Unk7F0AF8CC(TFLOAT a_fValue) __asm__("fn_7F0AF8CC");
    TFLOAT Unk7F0B0464(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B0464");
    TBOOL Unk7F0B047C(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B047C");
    void Unk7F0AF748(TINT a_iValue) __asm__("fn_7F0AF748");
    void Unk7F0B0004() __asm__("fn_7F0B0004");
    void Unk7F0B0324(ABaseMenuState *a_pState, TINT a_iValue) __asm__("fn_7F0B0324");
    void Unk7F0B0604() __asm__("fn_7F0B0604");
    void Unk7F0AFF8C() __asm__("fn_7F0AFF8C");
    void Unk7F0AF5E8(const TCHAR *a_szPath) __asm__("fn_7F0AF5E8");
    void Unk7F0AF6E4(TINT a_iIndex) __asm__("fn_7F0AF6E4");
    TBOOL Unk7F0B04AC(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B04AC");
    TINT Unk7F0B0518(TINT a_iCol) __asm__("fn_7F0B0518");
    TBOOL Unk7F0B0590() __asm__("fn_7F0B0590");
    void Unk7F0B036C() __asm__("fn_7F0B036C");

    TUINT8 m_aUnk00[4];
    TUnk7F005200 *m_pUnk04;
    TTRB *m_pUnk08;
    void *m_pMain0C;
    TUnk7F0AF39CRecord *m_pUnk10;
    TUINT8 m_aUnk14[0x24 - 0x14];
    TINT m_iUnk24;
    TINT m_iUnk28;
    TFLOAT m_afUnk2C[2][3];
    TFLOAT m_fUnk44;
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[8];
    TINT m_iUnk54;
    TUINT8 m_aUnk58[0xb40 - 0x58];
};

void TUnk7F0AF39C::Unk7F0AF8CC(TFLOAT a_fValue)
{
    m_fUnk48 = m_fUnk48 + a_fValue;
}

TFLOAT TUnk7F0AF39C::Unk7F0B0464(TINT a_iRow, TINT a_iCol)
{
    return m_afUnk2C[a_iRow][a_iCol];
}

TBOOL TUnk7F0AF39C::Unk7F0B047C(TINT a_iRow, TINT a_iCol)
{
    return m_afUnk2C[a_iRow][a_iCol] != -1.0f;
}

class TUnk800AD588 {
public:
    struct Entry {
        TINT m_aiUnk[3];
    };

    TUINT8 m_aUnk[0xf0];
    Entry m_aEntries[8];
    TUINT8 m_aUnk150[4];
    TUINT8 m_uiUnk154;
};

extern TUnk800AD588 *lbl_800AD588[] __asm__("lbl_800AD588");

class TUnk7F004000Elem {
public:
    TUINT8 m_aUnk00[0x158];
    TUINT8 m_iUnk158;
    TUINT8 m_aUnk159[0x15c - 0x159];
};

class TUnk7F004000Data {
public:
    TUINT8 m_aUnk00[0xc];
    TUnk7F004000Elem m_aElems[0x100];
    TUnk7F004000Elem &At(TINT a_iIndex) { return m_aElems[a_iIndex]; }
};

class TUnk7F004000Array {
public:
    TUINT8 m_aUnk00[0xc];
    TUnk7F004000Data *m_pData;
};

class TUnk7F0A7A5C {
public:
    TUINT8 m_aUnk[0x154];
    TUINT8 m_uiUnk154;
};

class TUnk7F004000 {
public:
    void Unk7F004CA0(TINT a_iValue) __asm__("fn_7F004CA0");

    TUINT8 m_aUnk00[0x28];
    TUnk7F004000Array *m_pArray;
    TUnk7F0A7A5C *m_pUnk2C;
    TINT m_iIndex;
    TUINT8 m_aUnk34[4];
    TINT m_iUnk38;
};

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

class TUnk7F13B6EC {
public:
    TINT Unk7F13BB6C(TINT a_iValue) __asm__("fn_7F13BB6C");
};

class TUnk7F13BD70 {
public:
    TINT Unk7F13C444(TINT a_iValue, TINT a_iMode) __asm__("fn_7F13C444");
};

extern TUnk7F13B6EC *lbl_801355B0 __asm__("lbl_801355B0");
extern TUnk7F13BD70 *lbl_801355B4 __asm__("lbl_801355B4");

class TUnk7F0B070C {
public:
    struct Entry {
        const TCHAR *m_aszUnk[5];
        TINT m_iUnk14;
        TINT m_iUnk18;
    };

    TUnk7F0B070C();
    ~TUnk7F0B070C();
    TBOOL Unk7F0B08A0(TINT a_iIndex) __asm__("fn_7F0B08A0");
    TINT Unk7F0B09C0(TINT a_iIndex) __asm__("fn_7F0B09C0");
    void Unk7F0B0C28() __asm__("fn_7F0B0C28");
    void Unk7F0B08B8(TINT a_iIndex, TBOOL a_bValue) __asm__("fn_7F0B08B8");
    TBOOL Unk7F0B08FC(TINT a_iIndex) __asm__("fn_7F0B08FC");
    TINT Unk7F0B095C(TINT a_iIndex) __asm__("fn_7F0B095C");
    TINT Unk7F0B098C(TINT a_iIndex) __asm__("fn_7F0B098C");
    TINT Unk7F0B09D0(TINT a_iValue) __asm__("fn_7F0B09D0");
    const TCHAR *Unk7F0B0BAC(const TCHAR *a_szPath) __asm__("fn_7F0B0BAC");
    const TCHAR *Unk7F0B0B0C(const TCHAR *a_szPath) __asm__("fn_7F0B0B0C");

    TUINT8 m_aUnk00[4];
    TBOOL m_bUnk04;
    Entry m_aEntries[6];
};

extern TUnk7F0B070C *lbl_80135504 __asm__("lbl_80135504");

TUnk7F0B070C::~TUnk7F0B070C()
{
    lbl_80135504 = TNULL;
}

TBOOL TUnk7F0B070C::Unk7F0B08A0(TINT a_iIndex)
{
    return (lbl_800AD588[0]->m_uiUnk154 >> a_iIndex) & 1;
}

TINT TUnk7F0B070C::Unk7F0B09C0(TINT a_iIndex)
{
    return m_aEntries[a_iIndex].m_iUnk14;
}

void TUnk7F0B070C::Unk7F0B0C28()
{
    lbl_800AD55C.m_pArray->m_pData->At(lbl_800AD55C.m_iIndex).m_iUnk158 = lbl_800AD55C.m_pUnk2C->m_uiUnk154;
}

class TUnk7F086C1C {
public:
    void Unk7F089C1C(TINT a_iValue) __asm__("Unk7F089C1C__12TUnk7F086C1Ci");

    TUINT8 m_aUnk[0x3d8];
    TINT m_iUnk3D8;
};

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

void TUnk7F0AE88C::Unk7F0AEA48(TFLOAT a_fValue)
{
    if (m_pUnk04 == TNULL)
        return;
    TINT iCount = m_pUnk04->m_iCount;
    m_fUnk90 = a_fValue / ((TFLOAT)m_pUnk04->m_aItems[iCount - 1].m_iUnk00 * 0.001f);
}

TBOOL TUnk7F0AE88C::Unk7F0AEC4C(TFLOAT a_fDelta)
{
    Unk7F0AEAAC(m_fUnk0C + a_fDelta);
    return m_iUnk10 != 0;
}

void TUnk7F0AF39C::Unk7F0B0324(ABaseMenuState *a_pState, TINT a_iValue)
{
    lbl_800AD55C.Unk7F004CA0(1);
    a_pState->Unk7F050CE4(a_iValue);
}

void TUnk7F0AF39C::Unk7F0B0604()
{
    lbl_801352C8->Unk7F089C1C(1);
    Unk7F0AF748(1);
    Unk7F0B0004();
}

void TUnk7F0B070C::Unk7F0B08B8(TINT a_iIndex, TBOOL a_bValue)
{
    if (a_bValue == 1) {
        lbl_800AD588[0]->m_uiUnk154 |= (1 << a_iIndex);
    } else {
        lbl_800AD588[0]->m_uiUnk154 &= ~(1 << a_iIndex);
    }
}

TBOOL TUnk7F0B070C::Unk7F0B08FC(TINT a_iIndex)
{
    TBOOL bResult = TFALSE;
    TINT iA = Unk7F0B095C(a_iIndex);
    TINT iB = Unk7F0B098C(a_iIndex);
    if (iA >= iB || m_bUnk04 != 0)
        bResult = TTRUE;
    return bResult;
}

TINT TUnk7F0B070C::Unk7F0B095C(TINT a_iIndex)
{
    return lbl_801355B0->Unk7F13BB6C(m_aEntries[a_iIndex].m_iUnk14);
}

TINT TUnk7F0B070C::Unk7F0B098C(TINT a_iIndex)
{
    return lbl_801355B4->Unk7F13C444(m_aEntries[a_iIndex].m_iUnk14, 3);
}

TINT TUnk7F0B070C::Unk7F0B09D0(TINT a_iValue)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_aEntries[i].m_iUnk14 == a_iValue)
            return i;
    }
    return -1;
}

const TCHAR *TUnk7F0B070C::Unk7F0B0BAC(const TCHAR *a_szPath)
{
    TINT i = TStringManager::String8Length(a_szPath);
    i--;
    TBOOL bFound = TFALSE;
    while (i >= 0) {
        if (a_szPath[i] == '/' || a_szPath[i] == '\\') {
            bFound = TTRUE;
            break;
        }
        i--;
    }
    if (bFound)
        return a_szPath + (i + 1);
    return a_szPath;
}

void TUnk7F0AE88C::Unk7F0AE94C()
{
    m_fUnk0C = 0.0f;
    m_fUnk90 = 1.0f;
    m_pUnk04 = TNULL;
    m_iUnk08 = 0;
    m_iUnk10 = 0;
    m_oUnk14.SetText(TNULL);
    m_oUnk14.RemoveSelf();
}

void TUnk7F0AF39C::Unk7F0AFF8C()
{
    if (lbl_8013558C->m_oCount.Unk7F0050A8() > 1) {
        TINT iValue = 1;
        if (m_iUnk28 == 1)
            iValue = 0;
        m_iUnk28 = iValue;
        Unk7F0B036C();
    }
    m_iUnk54 = 6;
    m_fUnk44 = 0.0f;
    Unk7F0B0004();
}

TBOOL TUnk7F0AF39C::Unk7F0B04AC(TINT a_iRow, TINT a_iCol)
{
    for (TINT i = 0; i < 2; i++) {
        if (a_iRow != i && !Unk7F0B047C(i, a_iCol))
            return TFALSE;
    }
    return TTRUE;
}

TINT TUnk7F0AF39C::Unk7F0B0518(TINT a_iCol)
{
    TINT iRow;
    if (m_afUnk2C[0][a_iCol] == -1.0f)
        iRow = 1;
    else if (m_afUnk2C[1][a_iCol] == -1.0f)
        iRow = 0;
    else
        iRow = m_afUnk2C[0][a_iCol] > m_afUnk2C[1][a_iCol];

    if (m_afUnk2C[iRow][a_iCol] == -1.0f)
        return -1;
    return iRow;
}

TBOOL TUnk7F0AF39C::Unk7F0B0590()
{
    TINT iCount0 = 0;
    TINT iCount1 = 0;
    for (TINT i = 0; i < 3; i++) {
        TINT iResult = Unk7F0B0518(i);
        if (iResult != -1) {
            if (iResult == 0)
                iCount0++;
            else
                iCount1++;
        }
    }
    return iCount0 < iCount1;
}


extern const TCHAR lbl_8005657C[] __asm__("lbl_8005657C");
extern const TCHAR lbl_80056588[] __asm__("lbl_80056588");
extern const TCHAR lbl_8005658C[] __asm__("lbl_8005658C");
extern const TCHAR lbl_8005659C[] __asm__("lbl_8005659C");
extern const TCHAR lbl_800565A4[] __asm__("lbl_800565A4");
extern const TCHAR lbl_800565B4[] __asm__("lbl_800565B4");
extern const TCHAR lbl_800565C8[] __asm__("lbl_800565C8");
extern const TCHAR lbl_800565D8[] __asm__("lbl_800565D8");
extern const TCHAR lbl_800565E4[] __asm__("lbl_800565E4");
extern const TCHAR lbl_800565F8[] __asm__("lbl_800565F8");
extern const TCHAR lbl_80056604[] __asm__("lbl_80056604");
extern const TCHAR lbl_80056618[] __asm__("lbl_80056618");
extern const TCHAR lbl_80056628[] __asm__("lbl_80056628");
extern const TCHAR lbl_80056634[] __asm__("lbl_80056634");
extern const TCHAR lbl_80056644[] __asm__("lbl_80056644");
extern const TCHAR lbl_80056654[] __asm__("lbl_80056654");


TUnk7F0B070C::TUnk7F0B070C()
{
    lbl_80135504 = this;
    m_bUnk04 = TFALSE;
    m_aEntries[1].m_aszUnk[1] = lbl_80056588;
    m_aEntries[1].m_aszUnk[0] = lbl_8005657C;
    m_aEntries[1].m_aszUnk[2] = lbl_8005658C;
    m_aEntries[1].m_iUnk14 = 10;
    m_aEntries[0].m_aszUnk[0] = lbl_8005659C;
    m_aEntries[0].m_aszUnk[3] = lbl_800565A4;
    m_aEntries[0].m_aszUnk[4] = lbl_800565B4;
    m_aEntries[0].m_aszUnk[2] = lbl_800565C8;
    m_aEntries[0].m_iUnk14 = 12;
    m_aEntries[2].m_aszUnk[0] = lbl_800565D8;
    m_aEntries[2].m_aszUnk[2] = lbl_800565E4;
    m_aEntries[3].m_aszUnk[0] = lbl_800565F8;
    m_aEntries[3].m_aszUnk[1] = lbl_80056604;
    m_aEntries[3].m_aszUnk[2] = lbl_80056618;
    m_aEntries[3].m_iUnk14 = 2;
    m_aEntries[5].m_aszUnk[0] = lbl_80056628;
    m_aEntries[1].m_aszUnk[3] = lbl_80056588;
    m_aEntries[1].m_aszUnk[4] = lbl_80056588;
    m_aEntries[1].m_iUnk18 = 0;
    m_aEntries[0].m_aszUnk[1] = lbl_80056588;
    m_aEntries[0].m_iUnk18 = 0;
    m_aEntries[2].m_aszUnk[1] = lbl_80056588;
    m_aEntries[2].m_aszUnk[3] = lbl_80056588;
    m_aEntries[2].m_aszUnk[4] = lbl_80056588;
    m_aEntries[2].m_iUnk14 = 0;
    m_aEntries[2].m_iUnk18 = 0;
    m_aEntries[3].m_aszUnk[3] = lbl_80056588;
    m_aEntries[3].m_aszUnk[4] = lbl_80056588;
    m_aEntries[3].m_iUnk18 = 0;
    m_aEntries[5].m_aszUnk[1] = lbl_80056588;
    m_aEntries[5].m_aszUnk[3] = lbl_80056588;
    m_aEntries[5].m_aszUnk[4] = lbl_80056588;
    m_aEntries[5].m_aszUnk[2] = lbl_80056634;
    m_aEntries[5].m_iUnk14 = 4;
    m_aEntries[4].m_aszUnk[0] = lbl_80056644;
    m_aEntries[4].m_aszUnk[2] = lbl_80056654;
    m_aEntries[5].m_iUnk18 = 0;
    m_aEntries[4].m_aszUnk[1] = lbl_80056588;
    m_aEntries[4].m_iUnk14 = 6;
    m_aEntries[4].m_aszUnk[3] = lbl_80056588;
    m_aEntries[4].m_aszUnk[4] = lbl_80056588;
    m_aEntries[4].m_iUnk18 = 0;
}

const TCHAR *TUnk7F0B070C::Unk7F0B0B0C(const TCHAR *a_szPath)
{
    const TCHAR *szName = Unk7F0B0BAC(a_szPath);
    Entry *pEntry = &m_aEntries[0];
    for (TINT i = 0; i < 6; i++, pEntry++) {
        if (TStringManager::String8CompareNoCase(szName, pEntry->m_aszUnk[2], -1) == 0)
            return pEntry->m_iUnk18 != 0 ? pEntry->m_aszUnk[1] : pEntry->m_aszUnk[0];
        if (TStringManager::String8CompareNoCase(szName, pEntry->m_aszUnk[4], -1) == 0)
            return pEntry->m_aszUnk[3];
    }
    return szName;
}
