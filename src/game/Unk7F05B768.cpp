// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACheatsEntryMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"

class ABaseMenuState {
public:
    static TClass ms_oClass;
};

class ACheatsEntryMenuState {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xb270];
};

TDEFINE_CLASS_EXTERN(ACheatsEntryMenuState, ABaseMenuState, 0x10000, 4);

class TUnk7F05ECD4;

class TUnk7F18BD34 {
public:
    TUnk7F18BD34() __asm__("fn_7F18BD34");
    void Unk7F18BE50(TUnk7F18BD34 *a_pNode) __asm__("fn_7F18BE50");
    void Unk7F18BD10() __asm__("fn_7F18BD10");
    void ClearUnk0C() { Unk7F18BD10(); m_iUnk0C = 0; }
    void Unk7F18BED0(TFLOAT a_fUnk) __asm__("fn_7F18BED0");

    TINT m_iUnk00;
    TUINT8 m_aUnk04[8];
    TINT m_iUnk0C;
    TUINT8 m_aUnk10[0x2c];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[8];
    TUINT32 m_uiUnk48;
    TUINT8 m_aUnk4C[4];
    TINT m_iUnk50;
};

class TUnk7F0703CC {
public:
    TUnk7F0703CC() __asm__("fn_7F0703CC");
    void Unk7F0704A0(TINT a_iArg) __asm__("fn_7F0704A0");

    TUINT8 m_aUnk[0x16c];
};

class TUnk7F05CBA8 : public TUnk7F0703CC {
public:
    TUnk7F18BD34 m_oUnk16C;
    TFLOAT m_fUnk1C0;
    TFLOAT m_fUnk1C4;
    TINT m_iUnk1C8;
};

class TUnk7F05CF2C {
public:
    void fn_7F05CF2C() __asm__("fn_7F05CF2C");

    TUINT8 m_aUnk00[0x54];
    TUnk7F05CBA8 m_aUnk54[3];
};

class TUnk7F05CF7C {
public:
    TUnk7F05CF7C() __asm__("fn_7F05CF7C");
    void Unk7F071F94(TINT a_iArg) __asm__("fn_7F071F94");
    void Unk7F071FB8() __asm__("fn_7F071FB8");

    TUINT8 m_aUnk[0x188];
};

class TUnk7F05CFEC {
public:
    void fn_7F05D2B0(TINT a_iArg) __asm__("fn_7F05D2B0");
    void fn_7F05D1E8(TINT *a_p1, TINT *a_p2, TINT *a_p3, TFLOAT a_fValue) __asm__("fn_7F05D1E8");
    void fn_7F05D0C4(TFLOAT a_fValue) __asm__("fn_7F05D0C4");

    TUINT8 m_aUnk00[0x54];
    TUnk7F05CF7C m_aUnk54[2];
};

class TUnk7F05D300 : public TUnk7F18BD34 {
public:
    void fn_7F05D47C(TINT a_iState) __asm__("fn_7F05D47C");
    void fn_7F05D540(TBOOL a_bFlag) __asm__("fn_7F05D540");
    void fn_7F05D678(TBOOL a_bFlag) __asm__("fn_7F05D678");
    void fn_7F05D79C(TBOOL a_bFlag) __asm__("fn_7F05D79C");

    TUnk7F0703CC m_oUnk54;
    TUnk7F0703CC m_oUnk1C0;
    TINT m_iUnk32C;
    TINT m_iUnk330;
    TINT m_iUnk334;
    TINT m_iUnk338;
    TINT m_iUnk33C;
    TFLOAT m_fUnk340;
    TFLOAT m_fUnk344;
};

void TUnk7F05CFEC::fn_7F05D2B0(TINT a_iArg)
{
    for (TINT i = 0; i < 2; i++) {
        m_aUnk54[i].Unk7F071F94(a_iArg);
        m_aUnk54[i].Unk7F071FB8();
    }
}

class TUnk7F071C4C : public TUnk7F18BD34 {
public:
    void Unk7F071E48(void *a_pStr, TINT a_iFlag) __asm__("fn_7F071E48");

    TUINT8 m_aUnk54[0x10];
    void *m_pUnk64;
    TUINT8 m_aUnk68[0xC];
    TINT m_iUnk74;
    TUINT8 m_aUnk78[0x174 - 0x78];
};

class TUnk7F06F588 : public TUnk7F18BD34 {
public:
    void fn_7F06F738(TUnk7F071C4C *a_pObj) __asm__("fn_7F06F738");
    TUINT8 m_aUnk54[0x74 - 0x54];
};

class TUnk7F07347C : public TUnk7F18BD34 {
public:
    TUINT8 m_aUnk54[0xd8 - 0x54];
};

class TUnk7F16FE6C {
public:
    void Unk7F16FE6C(const TWCHAR *a_pStr, TINT a_iFlag) __asm__("fn_7F16FE6C");

    TUINT8 m_aUnk[4];
};

struct TUnk7F05ECD4Item {
    TINT m_iUnk00;
    TUnk7F071C4C m_oUnk04;
    TUnk7F16FE6C m_oUnk178;
};

struct TUnk7F05ECD4Elem {
    TUnk7F071C4C m_oUnk00;
    TUINT8 m_aUnk174[4];
};

class TUnk7F05ECD4 : public TUnk7F18BD34 {
public:
    void fn_7F05ECD4(TINT a_iIndex, const TWCHAR *a_pStr) __asm__("fn_7F05ECD4");
    void fn_7F05EF58() __asm__("fn_7F05EF58");
    void fn_7F05EFB0() __asm__("fn_7F05EFB0");
    void fn_7F05F0A8() __asm__("fn_7F05F0A8");
    void fn_7F05F0F4(TINT a_iIndex) __asm__("fn_7F05F0F4");
    void fn_7F05E3C0(TINT a_iIndex, TINT a_iFlag) __asm__("fn_7F05E3C0");
    void fn_7F05E824(TINT a_iFlag) __asm__("fn_7F05E824");
    void fn_7F05EA9C() __asm__("fn_7F05EA9C");

    TUnk7F05ECD4Item m_aUnk54[5];
    TUnk7F05ECD4Elem m_aUnk7C0[5];
    TUnk7F06F588 m_oUnkF18;
    TUnk7F06F588 m_oUnkF8C;
    TUnk7F07347C m_oUnk1000;
    TUnk7F071C4C m_oUnk10D8;
    TINT m_iUnk124C;
    TINT m_iUnk1250;
    TINT m_iUnk1254;
};

class TUnk7F05DADC : public TUnk7F18BD34 {
public:
    void fn_7F05DC3C() __asm__("fn_7F05DC3C");
    TUnk7F0703CC m_oUnk54;
    TUnk7F071C4C m_oUnk1C0;
    TUnk7F071C4C m_oUnk334;
    TUnk7F071C4C m_oUnk4A8;
    TUnk7F071C4C m_oUnk61C;
    TUnk7F18BD34 m_oUnk790;
};

class TUnk7F05C2E8 : public TUnk7F18BD34 {
public:
    void fn_7F05C744(TINT a_iIndex, TINT a_iFlag) __asm__("fn_7F05C744");
    void fn_7F05CB0C(TINT a_iFlag) __asm__("fn_7F05CB0C");
    void fn_7F05C498(TFLOAT a_fDelta) __asm__("fn_7F05C498");
    void fn_7F05C878(TFLOAT a_fDelta) __asm__("fn_7F05C878");
    TINT m_iUnk54;
    TINT m_iUnk58;
    TUINT8 m_aUnk5C[0x1a9c - 0x5c];
    TUINT8 m_aUnk1A9C[0x1abc - 0x1a9c];
    TUINT8 m_aUnk1ABC[0x1e60 - 0x1abc];
    TUINT8 m_aUnk1E60[0x274c - 0x1e60];
    TINT m_iUnk274C;
};

class TUnk7F021D00 {
public:
    TINT Unk7F021D80(TINT a_iIndex) __asm__("fn_7F021D80");
    TINT Unk7F021D90(TINT a_iIndex) __asm__("fn_7F021D90");
};

class TUnk7F18EC00 {
public:
    void *Unk7F18ECE0(TINT a_iIndex) __asm__("fn_7F18ECE0");
};

class TUnk7F06Res {
public:
    TUINT8 m_aUnk00[0x720];
    TFLOAT m_fUnk720;
    TUINT8 m_aUnk724[0x54];
    TFLOAT m_fUnk778;
    TFLOAT m_fUnk77C;
    TFLOAT m_fUnk780;
    TFLOAT m_aUnk784[0x60 / 4];
    TFLOAT m_aUnk7E4[0x2c * 3];
    TFLOAT m_aUnk994[0x20 / 4];
};

class TUnk7F06ResGlobal {
public:
    TUINT8 m_aUnk00[0x58];
    TUnk7F06Res *m_pUnk58;
};

extern TUnk7F021D00 *lbl_801350EC __asm__("lbl_801350EC");
extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk7F06ResGlobal *lbl_80135224 __asm__("lbl_80135224");

extern const TWCHAR lbl_8004EC04[] __asm__("lbl_8004EC04");
extern const TFLOAT lbl_8004EC30[] __asm__("lbl_8004EC30");
extern TFLOAT powf(TFLOAT a_fBase, TFLOAT a_fExponent) __asm__("fn_7F1E8288");
TINT fn_7F169F40(TFLOAT a_fValue) __asm__("fn_7F169F40");

class TUnk7F05B768 : public TUnk7F18BD34 {
public:
    void fn_7F05BAF0(TFLOAT a_fDelta) __asm__("fn_7F05BAF0");
    TINT fn_7F05C6D0(TINT a_iIndex) __asm__("fn_7F05C6D0");
    void fn_7F05CAA4() __asm__("fn_7F05CAA4");
    void fn_7F05E7BC() __asm__("fn_7F05E7BC");

    TUnk7F05CFEC m_aUnk54[2];
};

extern void fn_7F015A34(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F015A34");

class TUnk7F086C1C {
public:
    TINT Unk7F08B6C0(TINT a_iValue) __asm__("Unk7F08B6C0__12TUnk7F086C1Ci");
};

extern TINT fn_7F08B5B0(TUnk7F086C1C *a_pThis, TINT a_iArg) __asm__("fn_7F08B5B0");

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

struct TUnk801354FC {
    TUINT8 m_aUnk00[0x44];
    TFLOAT m_fUnk44;
};

extern TUnk801354FC *lbl_801354FC __asm__("lbl_801354FC");

void TUnk7F05B768::fn_7F05BAF0(TFLOAT a_fDelta)
{
    m_aUnk54->fn_7F05D0C4(lbl_801354FC->m_fUnk44);
    Unk7F18BED0(a_fDelta);
}

void TUnk7F05B768::fn_7F05CAA4()
{
    fn_7F015A34(2, -1);
}

void TUnk7F05B768::fn_7F05E7BC()
{
    fn_7F015A34(2, -1);
}

TINT TUnk7F05B768::fn_7F05C6D0(TINT a_iIndex)
{
    TUnk7F086C1C *pObj = lbl_801352C8;
    TINT iValue = pObj->Unk7F08B6C0(a_iIndex);
    return fn_7F08B5B0(pObj, iValue);
}


void TUnk7F05ECD4::fn_7F05EF58()
{
    if (m_iUnk124C != 0) {
        fn_7F05ECD4(m_iUnk124C - 1, lbl_8004EC04);
        m_iUnk124C--;
        fn_7F05EFB0();
    }
}

void TUnk7F05ECD4::fn_7F05EFB0()
{
    if (m_iUnk124C <= 4) {
        m_iUnk1250 = 0;
        fn_7F05F0A8();
        return;
    }
    TINT iTotal = 0;
    for (TINT i = 4; i >= 0; i--) {
        iTotal += m_aUnk54[i].m_iUnk00 * fn_7F169F40(powf(lbl_8004EC30[0], (TFLOAT)(4 - i)));
    }
    TUnk7F021D00 *pMgr = lbl_801350EC;
    TINT iFound = 0;
    for (TINT j = 0; j <= 4; j++) {
        if (pMgr->Unk7F021D80(j) == iTotal) {
            fn_7F05F0F4(j);
            iFound = 1;
            m_iUnk1254 = j;
        }
    }
    m_iUnk1250 = iFound;
    fn_7F05F0A8();
}

void TUnk7F05ECD4::fn_7F05F0F4(TINT a_iIndex)
{
    TUnk7F071C4C *pObj = &m_oUnk10D8;
    TUnk7F06Res *pRes = lbl_80135224->m_pUnk58;
    TINT iTextId = lbl_801350EC->Unk7F021D90(a_iIndex);
    void *pText = lbl_80135774->Unk7F18ECE0(iTextId);
    pObj->Unk7F071E48(pText, 1);
    m_oUnk1000.Unk7F18BE50(pObj);
    pObj->m_fUnk3C = pRes->m_fUnk720;
    pObj->m_iUnk74 = 1;
}

void TUnk7F05DADC::fn_7F05DC3C()
{
    void *p1 = lbl_80135774->Unk7F18ECE0(0x16d);
    void *p2 = lbl_80135774->Unk7F18ECE0(0x16e);
    void *p3 = lbl_80135774->Unk7F18ECE0(0x16f);
    m_oUnk1C0.Unk7F071E48(p1, 1);
    m_oUnk4A8.Unk7F071E48(p2, 1);
    m_oUnk61C.Unk7F071E48(p3, 1);
}

void TUnk7F05ECD4::fn_7F05EA9C()
{
    for (TINT i = 0; i < 5; i++) {
        m_oUnkF18.fn_7F06F738(&m_aUnk54[i].m_oUnk04);
        m_oUnkF8C.fn_7F06F738(&m_aUnk7C0[i].m_oUnk00);
    }
    m_oUnkF18.ClearUnk0C();
    m_oUnkF8C.ClearUnk0C();
    m_oUnk10D8.ClearUnk0C();
    m_oUnk1000.ClearUnk0C();
}

void TUnk7F05ECD4::fn_7F05E824(TINT a_iFlag)
{
    if (a_iFlag == 1) {
        for (TINT i = 0; i <= 5; i++) {
            fn_7F05E3C0(i, 0);
        }
        fn_7F05E3C0(0, 1);
        m_aUnk54[0].m_oUnk04.m_iUnk00 = 0;
        m_aUnk54[0].m_iUnk00 = 0;
    }
    if (a_iFlag == 1) {
        m_uiUnk48 = (m_uiUnk48 & ~1u) | 1u;
    } else {
        m_uiUnk48 &= ~1u;
    }
}

void TUnk7F05C2E8::fn_7F05CB0C(TINT a_iFlag)
{
    if (a_iFlag == 1) {
        for (TINT i = 0; i <= 7; i++) {
            fn_7F05C744(i, 0);
        }
        fn_7F05C744(0, 1);
        m_iUnk58 = 0;
        m_iUnk54 = 0;
    }
    if (a_iFlag == 1) {
        m_uiUnk48 = (m_uiUnk48 & ~1u) | 1u;
    } else {
        m_uiUnk48 &= ~1u;
    }
}

extern const TFLOAT lbl_8004F084[] __asm__("lbl_8004F084");
extern TINT lbl_80135764 __asm__("lbl_80135764");

void fn_7F169C74(TFLOAT *a_pValue) __asm__("fn_7F169C74");

class TUnk7F0602A0 : public TUnk7F18BD34 {
public:
    void fn_7F06034C(TFLOAT a_fDelta) __asm__("fn_7F06034C");
    void fn_7F060D68(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F060D68");
    void fn_7F060BD0(TFLOAT a_fDelta) __asm__("fn_7F060BD0");

    TINT m_iUnk54;
    TINT m_iUnk58;
    TINT m_iUnk5C;
    TFLOAT m_fUnk60;
};

void TUnk7F0602A0::fn_7F06034C(TFLOAT a_fDelta)
{
    TBOOL bFlag = TFALSE;
    if (m_uiUnk48 & 1) {
        TINT iMask = m_iUnk50 & lbl_80135764;
        if (iMask != 0) {
            bFlag = TTRUE;
        }
    }
    if (bFlag != TFALSE) {
        m_fUnk60 = a_fDelta * lbl_8004F084[0] + m_fUnk60;
        fn_7F169C74(&m_fUnk60);
        fn_7F060D68(m_iUnk58, m_iUnk5C);
        fn_7F060BD0(a_fDelta);
        Unk7F18BED0(a_fDelta);
    }
}

class TUnk7F062698 {
public:
    TUnk7F062698(TINT a_iArg1, TINT a_iArg2, TINT a_iArg3) __asm__("fn_7F062698");
    TUINT8 m_aUnk[0x68];
};

class TUnk7F062D74 : public T2GenericDynamicVector {
public:
    TUnk7F062D74() : T2GenericDynamicVector() {}
    virtual ~TUnk7F062D74() {}
    void fn_7F062DFC(TUnk7F062698 **a_pItem) __asm__("fn_7F062DFC");
    TINT fn_7F062DF4() __asm__("fn_7F062DF4");
};

extern TMemory::MemBlock *lbl_801361A0 __asm__("lbl_801361A0");

class TUnk7F062D2C : public TUnk7F18BD34 {
public:
    void fn_7F062D2C(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F062D2C");
    void fn_7F06F6F0(TUnk7F062698 *a_pItem, TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F06F6F0");

    TUINT8 m_aUnk54[8];
    TINT m_iUnk5C;
    TUINT8 m_aUnk60[0x14];
    TUnk7F062D74 m_oUnk74;
    TINT m_iUnk8C;
};

void TUnk7F062D2C::fn_7F062D2C(TINT a_iArg1, TINT a_iArg2)
{
    TUnk7F062698 *pItem = new (lbl_801361A0) TUnk7F062698(a_iArg1, a_iArg2, m_iUnk8C);
    TUnk7F062698 *pArg = pItem;
    m_oUnk74.fn_7F062DFC(&pArg);
    TINT iCount = (m_oUnk74.fn_7F062DF4() - 1) / m_iUnk5C;
    TINT iTotal = m_oUnk74.fn_7F062DF4();
    TINT iOffset = iCount * m_iUnk5C + 1;
    fn_7F06F6F0(pItem, iCount, iTotal - iOffset);
}


extern const TFLOAT lbl_8004E8BC[] __asm__("lbl_8004E8BC");
extern const TFLOAT lbl_8004E8C8[] __asm__("lbl_8004E8C8");
extern const TFLOAT lbl_8004E8CC[] __asm__("lbl_8004E8CC");
extern const TFLOAT lbl_8004E984[] __asm__("lbl_8004E984");

TINT fn_7F169F80(TFLOAT a_fValue) __asm__("fn_7F169F80");

void TUnk7F05CFEC::fn_7F05D1E8(TINT *a_p1, TINT *a_p2, TINT *a_p3, TFLOAT a_fValue)
{
    TINT i1 = fn_7F169F80(a_fValue * lbl_8004E8BC[0]);
    *a_p1 = i1;
    TFLOAT fRem = a_fValue - (TFLOAT)i1 * lbl_8004E8C8[0];
    TINT i2 = fn_7F169F80(fRem);
    *a_p2 = i2;
    *a_p3 = fn_7F169F80((fRem - (TFLOAT)i2) * lbl_8004E8CC[0]);
}

void TUnk7F05D300::fn_7F05D47C(TINT a_iState)
{
    m_iUnk32C = a_iState;
    TBOOL b1 = TFALSE;
    TBOOL b2 = TFALSE;
    TBOOL b3 = TFALSE;
    switch (a_iState) {
    case 1:
        b1 = TTRUE;
        break;
    case 2:
        b1 = TTRUE;
        b2 = TTRUE;
        break;
    case 3:
        b3 = TTRUE;
        break;
    case 4:
        b1 = TTRUE;
        b3 = TTRUE;
        break;
    case 5:
        b1 = TTRUE;
        b2 = TTRUE;
        b3 = TTRUE;
        break;
    }
    fn_7F05D540(b1);
    fn_7F05D678(b2);
    fn_7F05D79C(b3);
    m_fUnk344 = lbl_8004E984[0];
}

void TUnk7F05C2E8::fn_7F05C498(TFLOAT a_fDelta)
{
    TBOOL bFlag = TFALSE;
    if (m_uiUnk48 & 1) {
        TINT iMask = m_iUnk50 & lbl_80135764;
        if (iMask != 0) {
            bFlag = TTRUE;
        }
    }
    if (bFlag != TFALSE) {
        fn_7F05C878(a_fDelta);
        Unk7F18BED0(a_fDelta);
    }
}
