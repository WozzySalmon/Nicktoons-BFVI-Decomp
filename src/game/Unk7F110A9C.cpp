// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADanny: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity : public TObject {
public:
    virtual ~APlayerEntity();
    static TClass ms_oClass;

    void Unk7F0FF3DC() __asm__("fn_7F0FF3DC");
    void Unk7F101138() __asm__("fn_7F101138");
    void Unk7F0FFA80() __asm__("fn_7F0FFA80");
    void Unk7F101590() __asm__("fn_7F101590");
};

struct TUnk7F111884Inner {
    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fUnk04;
    TFLOAT m_fUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TUINT8 m_aUnk1C[0x70 - 0x1c];
    TFLOAT m_fUnk70;
    TUINT8 m_aUnk74[0x4];
    TINT m_iUnk78;
    TINT m_iUnk7C;
    TINT m_iUnk80;
    TINT m_iUnk84;
};

struct TUnk7F111884Outer {
    TUINT8 m_aUnk00[0x14];
    TUnk7F111884Inner *m_pUnk14;
};

extern const TINT lbl_80062770[] __asm__("lbl_80062770");
extern const TINT lbl_80062854[] __asm__("lbl_80062854");

class ADanny : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~ADanny();

    ADanny() __asm__("fn_7F110F1C");

    TFLOAT Unk7F111884();
    TBOOL Unk7F1118B4(TINT a_iUnk);
    TBOOL Unk7F1118C4(TINT a_iUnk);
    const TINT *Unk7F11190C();
    const TINT *Unk7F111918();
    TINT Unk7F111924();
    TFLOAT Unk7F111974();
    TFLOAT Unk7F111984();
    TFLOAT Unk7F111994();
    TFLOAT Unk7F1119A4();
    TFLOAT Unk7F1119B4();
    TFLOAT Unk7F1119C4();
    TINT Unk7F1119D4();
    TBOOL Unk7F1117C0(TINT a_iUnk);
    TBOOL Unk7F1117DC(TINT a_iUnk);
    TBOOL Unk7F111A70(TINT a_iUnk);
    TINT Unk7F111A34();
    TINT Unk7F111A3C();
    TINT Unk7F111B74();
    TINT Unk7F111B7C();

    void Unk7F11108C();
    void Unk7F111498();
    void Unk7F1114B8();
    void Unk7F1114D8();
    TBOOL Unk7F111894();
    TBOOL Unk7F1118D4(TINT a_iUnk);
    TBOOL Unk7F111934();
    TBOOL Unk7F111954();
    TINT Unk7F111A44(TINT a_iUnk);

    TUINT8 m_aUnk04[0x8];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x78 - 0x0e];
    TUnk7F111884Outer *m_pUnk78;
    TUINT8 m_aUnk7C[0x4f0 - 0x7c];
};

TClass *ADanny::GetClass() const { return &ms_oClass; }
TObject *ADanny::CreateTObject() { return (TObject *)new ADanny(); }
TObject *ADanny::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADanny(); }
void ADanny::InitialiseClass() {}
void ADanny::DeinitialiseClass() {}
TClass ADanny::ms_oClass("ADanny", &APlayerEntity::ms_oClass, ADanny::CreateTObject, ADanny::CreateTObjectInPlace,
                       ADanny::InitialiseClass, ADanny::DeinitialiseClass, 0x0,
                       sizeof(ADanny), 16);

ADanny::~ADanny() {}

TFLOAT ADanny::Unk7F111884() { return m_pUnk78->m_pUnk14->m_fUnk70; }
TBOOL ADanny::Unk7F1118B4(TINT a_iUnk) { return a_iUnk == 0x1f; }
TBOOL ADanny::Unk7F1118C4(TINT a_iUnk) { return a_iUnk == 0x1f; }
const TINT *ADanny::Unk7F11190C() { return lbl_80062770; }
const TINT *ADanny::Unk7F111918() { return lbl_80062854; }
TINT ADanny::Unk7F111924() { return m_pUnk78->m_pUnk14->m_iUnk7C; }
TFLOAT ADanny::Unk7F111974() { return m_pUnk78->m_pUnk14->m_fUnk04; }
TFLOAT ADanny::Unk7F111984() { return m_pUnk78->m_pUnk14->m_fUnk08; }
TFLOAT ADanny::Unk7F111994() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TFLOAT ADanny::Unk7F1119A4() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ADanny::Unk7F1119B4() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ADanny::Unk7F1119C4() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TINT ADanny::Unk7F1119D4() { return m_pUnk78->m_pUnk14->m_iUnk78; }
TBOOL ADanny::Unk7F1117C0(TINT a_iUnk) { return a_iUnk == 0x19 || a_iUnk == 0x1c; }
TBOOL ADanny::Unk7F1117DC(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
        return 1;
    }
    return 0;
}
TBOOL ADanny::Unk7F111A70(TINT a_iUnk) { return a_iUnk == 0x42 || a_iUnk == 0x43; }
TINT ADanny::Unk7F111A34() { return 0; }
TINT ADanny::Unk7F111A3C() { return 2; }
TINT ADanny::Unk7F111B74() { return 1; }
TINT ADanny::Unk7F111B7C() { return 1; }

void ADanny::Unk7F11108C() { APlayerEntity::Unk7F0FF3DC(); }
void ADanny::Unk7F111498() { APlayerEntity::Unk7F101138(); }
void ADanny::Unk7F1114B8() { APlayerEntity::Unk7F0FFA80(); }
void ADanny::Unk7F1114D8() { APlayerEntity::Unk7F101590(); }
TBOOL ADanny::Unk7F111894()
{
    switch (m_iUnk0C) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        return TTRUE;
    default:
        return TFALSE;
    }
}
TBOOL ADanny::Unk7F1118D4(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1f:
    case 0x22:
    case 0x25:
    case 0x28:
        return 1;
    }
    return 0;
}
TBOOL ADanny::Unk7F111934() { return m_pUnk78->m_pUnk14->m_iUnk80 != 0; }
TBOOL ADanny::Unk7F111954() { return m_pUnk78->m_pUnk14->m_iUnk84 != 0; }
TINT ADanny::Unk7F111A44(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
        return 0x42;
    case 1:
        return 0x43;
    default:
        return -1;
    }
}
