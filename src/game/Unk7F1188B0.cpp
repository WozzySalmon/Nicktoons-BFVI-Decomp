// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWanda: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFairy : public TObject {
public:
    AFairy(TFLOAT a_fUnk) __asm__("fn_7F0FCBC0");
    virtual ~AFairy();
    virtual void Unk7F0FD10C(TFLOAT a_fDelta) __asm__("fn_7F0FD10C");
    virtual void Unk7F0CC204();
    virtual void Unk7F0FCCC8();
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C2130();
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C23A4();
    virtual void Unk7F0C27FC();
    virtual void Unk7F0CC2B0();
    virtual void Unk7F0C2838();
    virtual void Unk7F0C2870();
    virtual void Unk7F0C289C();
    virtual void Unk7F0CC3F0();
    virtual void Unk7F0CC3F8();
    virtual void Unk7F0C2928();
    virtual void *Unk7F0CC400();
    static TClass ms_oClass;

    TUINT8 m_aUnk4[0x8];
    TINT16 m_iStateC;
    TUINT8 m_aUnkE[0x5e];
    TFLOAT m_fUnk6C;
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0xac];
    void *m_pUnk120;
    TFLOAT m_fUnk124;
    TUINT8 m_aUnk128[0x38];
};

class AWanda : public AFairy {
    TDECLARE_CLASS();

public:
    virtual ~AWanda();

    AWanda() __asm__("fn_7F118920");

    TFLOAT m_fUnk160;
    TUINT8 m_aUnk164[0xc];

    const TCHAR *Unk7F1189AC();
    TBOOL Unk7F1189B8();
    void Unk7F118DC8(TFLOAT a_fDelta);
};

extern TFLOAT fn_7F162694(void *, TINT) __asm__("fn_7F162694");
extern TINT fn_7F0C21CC(void *) __asm__("fn_7F0C21CC");
extern void fn_7F0C2090(void *, TINT) __asm__("fn_7F0C2090");
extern void fn_7F15E074(void *, TINT, TINT) __asm__("fn_7F15E074");
extern const TFLOAT lbl_80136CAC __asm__("lbl_80136CAC");
extern void *lbl_80135630 __asm__("lbl_80135630");

TClass *AWanda::GetClass() const { return &ms_oClass; }
TObject *AWanda::CreateTObject() { return (TObject *)new AWanda(); }
TObject *AWanda::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWanda(); }
void AWanda::InitialiseClass() {}
void AWanda::DeinitialiseClass() {}
TClass AWanda::ms_oClass("AWanda", &AFairy::ms_oClass, AWanda::CreateTObject, AWanda::CreateTObjectInPlace,
                       AWanda::InitialiseClass, AWanda::DeinitialiseClass, 0x10000,
                       sizeof(AWanda), 16);

AWanda::AWanda() : AFairy(lbl_80136CAC), m_fUnk160(-1.0f)
{
    fn_7F15E074(lbl_80135630, 8, 0xa);
}

AWanda::~AWanda() {}

const TCHAR *AWanda::Unk7F1189AC()
{
    return "wanda.trb";
}

TBOOL AWanda::Unk7F1189B8()
{
    TBOOL bResult = TFALSE;
    if (m_iStateC == 0 || m_iStateC == 1) {
        if (!(m_fUnk160 >= 0.0f)) {
            bResult = TTRUE;
        }
    }
    return bResult;
}

void AWanda::Unk7F118DC8(TFLOAT a_fDelta)
{
    if (m_iStateC == 8) {
        if ((*m_pUnk70 & 0xe00) != 0x800) {
            m_fUnk160 = fn_7F162694(Unk7F0CC400(), 8) - m_fUnk6C;
            fn_7F0C2090(this, 1);
        } else {
            if (fn_7F0C21CC(this) == 1) {
                fn_7F0C2090(this, 1);
            }
        }
    }
    if (!(m_fUnk160 <= 0.0f)) {
        m_fUnk160 -= a_fDelta;
    }
    AFairy::Unk7F0FD10C(a_fDelta);
}
