// Stub written by tools/gen_class_stubs.py: only the registration of
// class AProp: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"

class AVisibleEntity {
public:
    static TClass ms_oClass;
};

class TUnkEntry7F0C9FFC;

class TUnk7F0C9FFC {
public:
    struct TEntry {
        TUINT8 m_aUnk[0x60];
    };

    TINT m_iCount;          // 0x00
    TUINT8 m_aUnk4[0x0c];   // 0x04
    TEntry m_aEntries[5];   // 0x10

    TINT Unk7F0CA6EC();
    TEntry *Unk7F0CA6F4();
};

class TUnk7F0CA7E8 : public TObject {
public:
    virtual TBOOL Unk7F0CA81C() __asm__("fn_7F0CA81C");
    virtual TINT Unk7F07A984() __asm__("fn_7F07A984");
    virtual TINT Unk7F07A98C() __asm__("fn_7F07A98C");
    virtual TINT Unk7F07A994() __asm__("fn_7F07A994");
    virtual TBOOL Unk7F0CA8C4() __asm__("fn_7F0CA8C4");
    virtual void Unk7F0CA89C(const TString8 &a_rName);
    virtual TINT Unk7F086CEC() __asm__("Unk7F086CEC__12TUnk7F086D28");
    virtual void Unk7F07A9A8() __asm__("fn_7F07A9A8");
    virtual ~TUnk7F0CA7E8();

    TCHAR m_szName[0x4c];   // 0x04
};

class AProp : public TObject {
    TDECLARE_CLASS();

public:
    TUINT8 m_aUnk4[0x11c];   // 0x04
    TUINT8 m_aUnk120[0x10];  // 0x120
    TUINT8 *m_pUnk130;       // 0x130
    TINT m_iUnk134;          // 0x134
    TUINT8 *m_pUnk138;       // 0x138
    TINT m_iUnk13c;          // 0x13c

    virtual void *Unk7F0CB45C() { return m_pUnk138; }
    virtual void *Unk7F0CB464() { return m_pUnk130; }
    virtual TINT Unk7F0CB46C() { return 0; }

    virtual void Unk7F0CAA60();
    virtual void Unk7F0CAAF0();
    virtual void Unk7F0CB0C4(TFLOAT a_fDelta);
};

void fn_7F0C211C(void *a_pThis) __asm__("fn_7F0C211C");
void fn_7F0CB8DC(void *a_pThis) __asm__("fn_7F0CB8DC");
void fn_7F0CC0A4(void *a_pThis, TFLOAT a_fDelta) __asm__("fn_7F0CC0A4");
void *fn_80009380(void *a_pDst, const void *a_pSrc) __asm__("fn_80009380");

TDEFINE_CLASS_NORUNTIME(AProp, AVisibleEntity, 0x0, 1);

TINT TUnk7F0C9FFC::Unk7F0CA6EC()
{
    return 5;
}

TUnk7F0C9FFC::TEntry *TUnk7F0C9FFC::Unk7F0CA6F4()
{
    return &m_aEntries[m_iCount++];
}

void TUnk7F0CA7E8::Unk7F0CA89C(const TString8 &a_rName)
{
    fn_80009380(m_szName, a_rName.m_pBuffer);
}

void AProp::Unk7F0CAA60()
{
    fn_7F0C211C(this);
}

void AProp::Unk7F0CAAF0()
{
    fn_7F0CB8DC(m_aUnk120);
}

void AProp::Unk7F0CB0C4(TFLOAT a_fDelta)
{
    fn_7F0CC0A4(this, a_fDelta);
}
