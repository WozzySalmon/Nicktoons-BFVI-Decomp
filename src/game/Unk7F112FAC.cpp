// Stub written by tools/gen_class_stubs.py: only the registration of
// class ABob: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity {
public:
    static TClass ms_oClass;
};

class TUnkABobViewData {
public:
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x04];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x5C];
    TFLOAT m_fUnk84;
};

class TUnkABobView {
public:
    TUINT8 m_aUnk00[0x14];
    TUnkABobViewData *m_pUnk14;
};

class ABob {
    TDECLARE_CLASS();

public:
    ABob() __asm__("fn_7F11301C");

    TBOOL Unk7F113B48(TINT a_iValue);
    TBOOL Unk7F113B64(TINT a_iValue);
    TBOOL Unk7F113B80(TINT a_iValue);
    TBOOL Unk7F113B9C(TINT a_iValue);
    TFLOAT Unk7F114374();
    TBOOL Unk7F11441C(TINT a_iValue);
    TINT *Unk7F114660();
    TINT *Unk7F11466C();
    TINT Unk7F114678();
    TFLOAT Unk7F1146C8();
    TFLOAT Unk7F1146D8();
    TFLOAT Unk7F1146E8();
    TFLOAT Unk7F1146F8();
    TFLOAT Unk7F114708();
    TFLOAT Unk7F114718();
    TINT Unk7F114728();
    TINT Unk7F114738();
    TBOOL Unk7F114794(TINT a_iValue);
    TBOOL Unk7F114A08();
    TBOOL Unk7F114A10();

    TUINT8 m_aUnk04[0x78];
    TUnkABobView *m_pUnk78;
    TUINT8 m_aUnk7C[0x480];
};

TClass *ABob::GetClass() const { return &ms_oClass; }
TObject *ABob::CreateTObject() { return (TObject *)new ABob(); }
TObject *ABob::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABob(); }
void ABob::InitialiseClass() {}
void ABob::DeinitialiseClass() {}
TClass ABob::ms_oClass("ABob", &APlayerEntity::ms_oClass, ABob::CreateTObject, ABob::CreateTObjectInPlace,
                       ABob::InitialiseClass, ABob::DeinitialiseClass, 0x0,
                       sizeof(ABob), 16);

extern TINT lbl_800634CC[];
extern TINT lbl_800635B0[];

TBOOL ABob::Unk7F113B48(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ABob::Unk7F113B64(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ABob::Unk7F113B80(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ABob::Unk7F113B9C(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x2f:
    case 0x30:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TFLOAT ABob::Unk7F114374() { return m_pUnk78->m_pUnk14->m_fUnk84; }
TBOOL ABob::Unk7F11441C(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2c:
    case 0x2d:
    case 0x2e:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TINT *ABob::Unk7F114660() { return lbl_800634CC; }
TINT *ABob::Unk7F11466C() { return lbl_800635B0; }
TINT ABob::Unk7F114678() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ABob::Unk7F1146C8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TFLOAT ABob::Unk7F1146D8() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ABob::Unk7F1146E8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ABob::Unk7F1146F8() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ABob::Unk7F114708() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ABob::Unk7F114718() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TINT ABob::Unk7F114728() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ABob::Unk7F114738() { return 4; }
TBOOL ABob::Unk7F114794(TINT a_iValue) { return a_iValue >= 0x53 && a_iValue <= 0x56; }
TBOOL ABob::Unk7F114A08() { return TFALSE; }
TBOOL ABob::Unk7F114A10() { return TTRUE; }
