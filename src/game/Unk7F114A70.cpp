// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATimmy: the TClass object, GetClass, the functions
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

struct TUnk7F114A70Data {
    TUINT8 m_aUnk00[4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TUINT8 m_aUnk2C[0x54];
    TFLOAT m_fUnk80;
    TUINT8 m_aUnk84[0x40];
    TINT m_iUnkC4;
    TINT m_iUnkC8;
};

struct TUnk7F114A70Holder {
    TUINT8 m_aUnk00[0x14];
    TUnk7F114A70Data *m_pUnk14;
};

extern TINT lbl_80063B78[] __asm__("lbl_80063B78");
extern TINT lbl_80063C5C[] __asm__("lbl_80063C5C");

class ATimmy {
    TDECLARE_CLASS();

public:
    ATimmy() __asm__("fn_7F114AE0");
    TBOOL Unk7F114D44();
    TBOOL Unk7F114D64();
    TINT UnkD84() __asm__("fn_7F114D84");
    TFLOAT UnkD94() __asm__("fn_7F114D94");
    TFLOAT Unk7F114DA4();
    TFLOAT Unk7F114DB4();
    TFLOAT Unk7F114DC4();
    TFLOAT Unk7F114DD4();
    TFLOAT Unk7F114DE4();
    TFLOAT Unk7F114DF4();
    TINT *UnkE04() __asm__("fn_7F114E04");
    TINT *UnkE10() __asm__("fn_7F114E10");
    TINT Unk7F114E1C();
    TINT Unk533C() __asm__("fn_7F11533C");
    TFLOAT Unk7F115344();
    void Unk7F101590(TFLOAT a_fDeltaTime) __asm__("fn_7F101590");
    void Unk7F115208(TFLOAT a_fDeltaTime);
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    TBOOL Unk7F115678(TINT a_iState);
    TBOOL Unk7F115694(TINT a_iState);
    TBOOL Unk7F1156B0(TINT a_iState);
    TBOOL Unk7F1156CC(TINT a_iState);
    TBOOL Unk7F1156E8(TINT a_iState);
    TBOOL Unk7F115704(TINT a_iState);
    TBOOL Unk7F115720(TINT a_iState);
    TBOOL Unk7F11573C(TINT a_iState);
    TBOOL Unk7F11581C();
    TINT Unk58D4() __asm__("fn_7F1158D4");
    TINT Unk58DC() __asm__("fn_7F1158DC");
    TINT Unk58E4() __asm__("fn_7F1158E4");
    TINT Unk58EC() __asm__("fn_7F1158EC");
    TINT Unk58F4() __asm__("fn_7F1158F4");

    TUINT8 m_aUnk04[0x78];
    TUnk7F114A70Holder *m_pUnk78;
    TUINT8 m_aUnk7C[0x480];
};

TClass *ATimmy::GetClass() const { return &ms_oClass; }
TObject *ATimmy::CreateTObject() { return (TObject *)new ATimmy(); }
TObject *ATimmy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATimmy(); }
void ATimmy::InitialiseClass() {}
void ATimmy::DeinitialiseClass() {}
TClass ATimmy::ms_oClass("ATimmy", &APlayerEntity::ms_oClass, ATimmy::CreateTObject, ATimmy::CreateTObjectInPlace,
                       ATimmy::InitialiseClass, ATimmy::DeinitialiseClass, 0x10000,
                       sizeof(ATimmy), 16);

TBOOL ATimmy::Unk7F114D44() { return m_pUnk78->m_pUnk14->m_iUnkC8 != TFALSE; }
TBOOL ATimmy::Unk7F114D64() { return m_pUnk78->m_pUnk14->m_iUnkC4 != TFALSE; }
TINT ATimmy::UnkD84() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TFLOAT ATimmy::UnkD94() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TFLOAT ATimmy::Unk7F114DA4() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ATimmy::Unk7F114DB4() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ATimmy::Unk7F114DC4() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ATimmy::Unk7F114DD4() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ATimmy::Unk7F114DE4() { return m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT ATimmy::Unk7F114DF4() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TINT *ATimmy::UnkE04() { return lbl_80063B78; }
TINT *ATimmy::UnkE10() { return lbl_80063C5C; }
TINT ATimmy::Unk7F114E1C() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TINT ATimmy::Unk533C() { return 0x17; }
TFLOAT ATimmy::Unk7F115344() { return m_pUnk78->m_pUnk14->m_fUnk80; }
void ATimmy::Unk7F115208(TFLOAT a_fDeltaTime) { Unk7F101590(a_fDeltaTime); }
TBOOL ATimmy::Unk7F115678(TINT a_iState) { return a_iState == 0x1a || a_iState == 0x1d; }
TBOOL ATimmy::Unk7F115694(TINT a_iState)
{
    switch (a_iState)
    {
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F1156B0(TINT a_iState)
{
    switch (a_iState) {
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F1156CC(TINT a_iState)
{
    switch (a_iState) {
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F1156E8(TINT a_iState)
{
    switch (a_iState) {
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F115704(TINT a_iState)
{
    switch (a_iState) {
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F115720(TINT a_iState)
{
    switch (a_iState) {
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F11573C(TINT a_iState)
{
    switch (a_iState) {
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ATimmy::Unk7F11581C() { return Unk7F0C471C(); }
TINT ATimmy::Unk58D4() { return 5; }
TINT ATimmy::Unk58DC() { return 1; }
TINT ATimmy::Unk58E4() { return 0; }
TINT ATimmy::Unk58EC() { return -1; }
TINT ATimmy::Unk58F4() { return 0; }
