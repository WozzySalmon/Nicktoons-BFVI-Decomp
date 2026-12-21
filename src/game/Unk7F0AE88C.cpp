// Seeded unit game/Unk7F0AE88C.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"

class TUnk7F0AE88C {
public:
    void Unk7F0AF398() __asm__("fn_7F0AF398");
};

void TUnk7F0AE88C::Unk7F0AF398() {}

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

class TUnk7F0AF39C {
public:
    void Unk7F0AF8CC(TFLOAT a_fValue) __asm__("fn_7F0AF8CC");
    TFLOAT Unk7F0B0464(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B0464");
    TBOOL Unk7F0B047C(TINT a_iRow, TINT a_iCol) __asm__("fn_7F0B047C");

    TUINT8 m_aUnk00[0x2c];
    TFLOAT m_afUnk2C[2][3];
    TFLOAT m_fUnk44;
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0xb40 - 0x4c];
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
    TUINT8 m_aUnk[0x154];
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
    TUINT8 m_aUnk00[0x28];
    TUnk7F004000Array *m_pArray;
    TUnk7F0A7A5C *m_pUnk2C;
    TINT m_iIndex;
};

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

class TUnk7F0B070C {
public:
    struct Entry {
        TINT m_aiUnk00[5];
        TINT m_iUnk14;
        TINT m_iUnk18;
    };

    ~TUnk7F0B070C();
    TBOOL Unk7F0B08A0(TINT a_iIndex) __asm__("fn_7F0B08A0");
    TINT Unk7F0B09C0(TINT a_iIndex) __asm__("fn_7F0B09C0");
    void Unk7F0B0C28() __asm__("fn_7F0B0C28");

    TUINT8 m_aUnk00[8];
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
