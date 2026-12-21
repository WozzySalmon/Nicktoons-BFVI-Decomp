// Stub written by tools/gen_class_stubs.py: only the registration of
// class ACheatsEntryMenuState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ABaseMenuState {
public:
    static TClass ms_oClass;
};

class ACheatsEntryMenuState {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xb270];
};

TDEFINE_CLASS_EXTERN(ACheatsEntryMenuState, ABaseMenuState, 0x10000, 4);

class TUnk7F18BD34 {
public:
    TUnk7F18BD34() __asm__("fn_7F18BD34");

    TUINT8 m_aUnk[0x54];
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

    TUINT8 m_aUnk00[0x54];
    TUnk7F05CF7C m_aUnk54[2];
};

void TUnk7F05CFEC::fn_7F05D2B0(TINT a_iArg)
{
    for (TINT i = 0; i < 2; i++) {
        m_aUnk54[i].Unk7F071F94(a_iArg);
        m_aUnk54[i].Unk7F071FB8();
    }
}

class TUnk7F071C4C {
public:
    void Unk7F071E48(void *a_pStr, TINT a_iFlag) __asm__("fn_7F071E48");

    TUINT8 m_aUnk[0x174];
};

class TUnk7F16FE6C {
public:
    void Unk7F16FE6C(const wchar_t *a_pStr, TINT a_iFlag) __asm__("fn_7F16FE6C");

    TUINT8 m_aUnk[4];
};

struct TUnk7F05ECD4Item {
    TUINT8 m_aUnk00[4];
    TUnk7F071C4C m_oUnk04;
    TUnk7F16FE6C m_oUnk178;
};

class TUnk7F05ECD4 {
public:
    void fn_7F05ECD4(TINT a_iIndex, const wchar_t *a_pStr) __asm__("fn_7F05ECD4");
    void fn_7F05EF58() __asm__("fn_7F05EF58");
    void fn_7F05EFB0() __asm__("fn_7F05EFB0");

    TUINT8 m_aUnk00[0x54];
    TUnk7F05ECD4Item m_aUnk54[12];
    TUINT8 m_aUnk1224[0x28];
    TINT m_iUnk124C;
    TINT m_iUnk1250;
    TINT m_iUnk1254;
};

extern const wchar_t lbl_8004EC04[] __asm__("lbl_8004EC04");

void TUnk7F05ECD4::fn_7F05EF58()
{
    if (m_iUnk124C != 0) {
        fn_7F05ECD4(m_iUnk124C - 1, lbl_8004EC04);
        m_iUnk124C--;
        fn_7F05EFB0();
    }
}
